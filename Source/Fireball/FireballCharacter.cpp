// FireballCharacter.cpp

#include "FireballCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"

#include "AbilitySystemComponent.h"
#include "GameplayAbilitySpec.h"
#include "PlayerAttributeSet.h"   

DEFINE_LOG_CATEGORY(LogTemplateCharacter);

AFireballCharacter::AFireballCharacter()
{
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	
	AbilitySystem = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystem"));
	AbilitySystem->SetIsReplicated(true);
	AbilitySystem->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	PlayerAttributes = CreateDefaultSubobject<UPlayerAttributeSet>(TEXT("PlayerAttributeSet"));
}

UAbilitySystemComponent* AFireballCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystem;
}

void AFireballCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (PlayerManaWidgetClass)
	{
		if (UUserWidget* UW = CreateWidget<UUserWidget>(GetWorld(), PlayerManaWidgetClass))
		{
			PlayerManaWidgetInstance = Cast<UPlayerManaWidget>(UW);
			if (PlayerManaWidgetInstance)
			{
				PlayerManaWidgetInstance->AddToViewport();
				PlayerManaWidgetInstance->BindASC(GetAbilitySystemComponent());
			}
		}
	}
	if (AbilitySystem)
	{
		AbilitySystem->InitAbilityActorInfo(this, this);

		//여기서 null이면 진짜로 AttributeSet 생성이 안 된거
		const UPlayerAttributeSet* Attr = AbilitySystem->GetSet<UPlayerAttributeSet>();
		UE_LOG(LogTemp, Warning, TEXT("[Player] BeginPlay GetSet<UPlayerAttributeSet>()=%s"), *GetNameSafe(Attr));

		if (FireballAbilityClass)
		{
			AbilitySystem->GiveAbility(FGameplayAbilitySpec(FireballAbilityClass, 1, 0));
		}

	}
}

void AFireballCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void AFireballCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AFireballCharacter::Move);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AFireballCharacter::Look);

		if (FireballAction)
		{
			EnhancedInputComponent->BindAction(FireballAction, ETriggerEvent::Started, this, &AFireballCharacter::Input_FireballPressed);
		}
	}
}

void AFireballCharacter::Input_FireballPressed()
{
	if (!AbilitySystem)
	{
		UE_LOG(LogTemp, Error, TEXT("[Player] AbilitySystem null"));
		return;
	}

	const UPlayerAttributeSet* Attr = AbilitySystem->GetSet<UPlayerAttributeSet>();
	if (!Attr)
	{
		UE_LOG(LogTemp, Error, TEXT("[Player] PlayerAttributeSet is NOT found on ASC (GetSet returned null)."));
		return;
	}

	if (!FireballAbilityClass)
	{
		UE_LOG(LogTemp, Error, TEXT("[Player] FireballAbilityClass is null (set in BP)."));
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("[Player] Fireball Pressed!"));
	UE_LOG(LogTemp, Warning, TEXT("[Player] FireballAbilityClass=%s"), *GetNameSafe(FireballAbilityClass));

	AbilitySystem->TryActivateAbilityByClass(FireballAbilityClass);
}

void AFireballCharacter::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AFireballCharacter::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}