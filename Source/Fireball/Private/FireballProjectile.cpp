#include "FireballProjectile.h"

#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "EnemyAttributeSet.h"
#include "GameplayEffect.h"
#include "GameplayEffectTypes.h"
#include "FireballGameplayTags.h"


static const FGameplayTag TAG_State_Burn =
FGameplayTag::RequestGameplayTag(FName("GameplayCue.State.Burn"));

AFireballProjectile::AFireballProjectile()
{
	PrimaryActorTick.bCanEverTick = false;

	Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));
	check(Sphere);
	SetRootComponent(Sphere);

	Sphere->InitSphereRadius(12.f);

	// 밀림 방지 + 명중 판정은 Overlap로만
	Sphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Sphere->SetCollisionObjectType(ECC_WorldDynamic);
	Sphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	Sphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap); // EnemyCharacter가 Character면 Pawn 채널
	Sphere->SetGenerateOverlapEvents(true);

	Sphere->SetSimulatePhysics(false);
	Sphere->SetEnableGravity(false);
	Sphere->SetNotifyRigidBodyCollision(false);

	MoveComp = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("MoveComp"));
	check(MoveComp);

	MoveComp->UpdatedComponent = Sphere; //중요
	MoveComp->InitialSpeed = 2000.f;
	MoveComp->MaxSpeed = 2000.f;
	MoveComp->bRotationFollowsVelocity = true;
	MoveComp->ProjectileGravityScale = 0.f;
}

void AFireballProjectile::BeginPlay()
{
	Super::BeginPlay();

	check(Sphere);
	Sphere->OnComponentBeginOverlap.AddDynamic(this, &AFireballProjectile::OnSphereOverlap);
}

void AFireballProjectile::OnSphereOverlap(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{

	UAbilitySystemComponent* TargetASC =
		UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OtherActor);

	if (!TargetASC || !SourceASC)
		return;
	UE_LOG(LogTemp, Warning, TEXT("[Fireball] Overlap OtherActor=%s TargetASC=%s TagValid=%d"),
		*GetNameSafe(OtherActor),
		*GetNameSafe(TargetASC),
		TAG_State_Burn.IsValid() ? 1 : 0);
	

	const float Before =
		TargetASC->GetNumericAttribute(UEnemyAttributeSet::GetHealthAttribute());
	
	FGameplayTagContainer Owned;
	TargetASC->GetOwnedGameplayTags(Owned);
	UE_LOG(LogTemp, Warning, TEXT("[Fireball] OwnedTags=%s"),
		*Owned.ToString());
	const bool bAlreadyBurn =
		TargetASC->HasMatchingGameplayTag(TAG_State_Burn);

	const float InstantDamage = bAlreadyBurn ? 20.f : 10.f;
	UE_LOG(LogTemp, Warning,
		TEXT("[Fireball] BEFORE=%.1f AlreadyBurn=%d InstantDamage=%.1f"),
		Before, bAlreadyBurn, InstantDamage);

	ApplyInstantDamage(TargetASC, InstantDamage, SweepResult);
	ApplyBurn(TargetASC, SweepResult);

	const float After =
		TargetASC->GetNumericAttribute(UEnemyAttributeSet::GetHealthAttribute());

	UE_LOG(LogTemp, Warning,
		TEXT("[Fireball] AFTER=%.1f (Delta=%.1f)"),
		After, After - Before);

	Destroy();
	
}

void AFireballProjectile::ApplyInstantDamage(UAbilitySystemComponent* TargetASC, float Damage, const FHitResult& Hit)
{
	if (!GE_DamageInstantClass || !SourceASC) return;

	FGameplayEffectContextHandle Ctx = SourceASC->MakeEffectContext();
	// ... 기존 Ctx 설정 코드

	FGameplayEffectSpecHandle Spec = SourceASC->MakeOutgoingSpec(GE_DamageInstantClass, 1.f, Ctx);
	if (Spec.IsValid())
	{
		// static 변수 대신 직접 FName으로 태그를 생성해서 넣습니다.
		FGameplayTag DamageTag = FGameplayTag::RequestGameplayTag(FName("Data.Damage"));
		Spec.Data->SetSetByCallerMagnitude(DamageTag, Damage);

		TargetASC->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
	}
}

void AFireballProjectile::ApplyBurn(UAbilitySystemComponent* TargetASC, const FHitResult& Hit)
{
	if (!GE_BurnDotClass || !SourceASC || !TargetASC) return;
	FGameplayTag DataDamageTag = FGameplayTag::RequestGameplayTag(FName("Data.Damage"));
	FGameplayTag StateBurnTag = FGameplayTag::RequestGameplayTag(FName("GameplayCue.State.Burn"));

	FGameplayEffectContextHandle Ctx = SourceASC->MakeEffectContext();
	Ctx.AddSourceObject(this);
	Ctx.AddHitResult(Hit);

	UE_LOG(LogTemp, Warning, TEXT("[Fireball] After AddLooseTag HasBurn=%d"),
		TargetASC->HasMatchingGameplayTag(StateBurnTag) ? 1 : 0);

	FGameplayEffectSpecHandle Spec = SourceASC->MakeOutgoingSpec(GE_BurnDotClass, 1.f, Ctx);
	if (!Spec.IsValid()) return;

	Spec.Data->SetSetByCallerMagnitude(DataDamageTag, 1.f);
	TargetASC->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());


	TargetASC->AddLooseGameplayTag(StateBurnTag);

	FTimerHandle Handle;
	FTimerDelegate Del;
	Del.BindLambda([TargetASC, StateBurnTag]() // 람다 캡처에 태그 추가
		{
			if (IsValid(TargetASC))
			{
				TargetASC->RemoveLooseGameplayTag(StateBurnTag);
			}
		});
	GetWorld()->GetTimerManager().SetTimer(Handle, Del, 5.0f, false);
}