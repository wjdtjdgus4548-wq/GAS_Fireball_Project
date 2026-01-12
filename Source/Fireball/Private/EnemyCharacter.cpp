#include "EnemyCharacter.h"

#include "AbilitySystemComponent.h"
#include "EnemyAttributeSet.h"
#include "EnemyHPWidget.h"
#include "Blueprint/UserWidget.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"

AEnemyCharacter::AEnemyCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = true;

	AbilitySystem = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystem"));
	AbilitySystem->SetIsReplicated(true);
	AbilitySystem->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	AttributeSet = CreateDefaultSubobject<UEnemyAttributeSet>(TEXT("EnemyAttributeSet"));

	HPWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("HPWidget"));
	HPWidget->SetupAttachment(RootComponent);
	HPWidget->SetWidgetSpace(EWidgetSpace::World);
	HPWidget->SetDrawSize(FVector2D(200.f, 30.f));
	HPWidget->SetRelativeLocation(FVector(0.f, 0.f, 180.f));
	HPWidget->SetBlendMode(EWidgetBlendMode::Transparent);
	HPWidget->SetTwoSided(true);
	HPWidget->SetDrawAtDesiredSize(true);
}

UAbilitySystemComponent* AEnemyCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystem;
}

void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (!AbilitySystem)
	{
		UE_LOG(LogTemp, Error, TEXT("[Enemy] AbilitySystem is NULL"));
		return;
	}

	AbilitySystem->InitAbilityActorInfo(this, this);
	UE_LOG(LogTemp, Warning, TEXT("[Enemy] ASC InitAbilityActorInfo DONE"));

	if (HPWidget)
	{
		if (UUserWidget* UW = HPWidget->GetUserWidgetObject())
		{
			if (UEnemyHPWidget* HPUI = Cast<UEnemyHPWidget>(UW))
			{
				HPUI->BindASC(AbilitySystem);
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("[Enemy] HPWidget is not UEnemyHPWidget (ParentClass 확인)"));
			}
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("[Enemy] HPWidget UserWidgetObject is NULL (WidgetClass 지정했는지 확인)"));
		}
	}
}

void AEnemyCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!HPWidget) return;

	APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
	if (!PC) return;

	APlayerCameraManager* Cam = PC->PlayerCameraManager;
	if (!Cam) return;

	const FVector CamLoc = Cam->GetCameraLocation();
	const FVector WidgetLoc = HPWidget->GetComponentLocation();

	FRotator LookRot = (CamLoc - WidgetLoc).Rotation();
	LookRot.Pitch = 0.f;
	LookRot.Roll = 0.f;

	HPWidget->SetWorldRotation(LookRot);
}
