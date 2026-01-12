// Fill out your copyright notice in the Description page of Project Settings.

#include "GA_Fireball.h"

#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"

#include "FireballProjectile.h"
#include "GE_FireballCost.h"

UGA_Fireball::UGA_Fireball()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

	// 태그들
	AbilityTags.AddTag(FGameplayTag::RequestGameplayTag(FName("Ability.Fireball")));

	CooldownTag = FGameplayTag::RequestGameplayTag(FName("Cooldown.Fireball"));
	ActivationBlockedTags.AddTag(CooldownTag);

	// 비용 GE (마나 -10)
	CostGEClass = UGE_FireballCost::StaticClass();

	// 쿨다운 시간
	CooldownSeconds = 2.0f;
}

bool UGA_Fireball::ApplyGEToOwner(TSubclassOf<UGameplayEffect> GEClass,
	const FGameplayAbilityActorInfo* ActorInfo) const
{
	if (!GEClass || !ActorInfo || !ActorInfo->AbilitySystemComponent.IsValid())
		return false;

	UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get();
	if (!ASC) return false;

	FGameplayEffectContextHandle Ctx = ASC->MakeEffectContext();
	Ctx.AddSourceObject(GetAvatarActorFromActorInfo());

	FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(GEClass, 1.f, Ctx);
	if (!SpecHandle.IsValid())
		return false;

	ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	return true;
}

void UGA_Fireball::ApplyCooldownLooseTag(const FGameplayAbilityActorInfo* ActorInfo) const
{
	if (!ActorInfo || !ActorInfo->AbilitySystemComponent.IsValid())
		return;

	UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get();
	AActor* Avatar = ActorInfo->AvatarActor.Get();
	if (!ASC || !Avatar || !CooldownTag.IsValid())
		return;

	// 이미 쿨다운이면 추가로 안 붙임
	if (ASC->HasMatchingGameplayTag(CooldownTag))
		return;

	ASC->AddLooseGameplayTag(CooldownTag);

	// 2초 뒤 태그 제거
	FTimerHandle TH;
	Avatar->GetWorldTimerManager().SetTimer(
		TH,
		FTimerDelegate::CreateWeakLambda(ASC, [ASC, Tag = CooldownTag]()
			{
				if (ASC)
				{
					ASC->RemoveLooseGameplayTag(Tag);
				}
			}),
		CooldownSeconds,
		false
	);
}

void UGA_Fireball::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	UE_LOG(LogTemp, Warning, TEXT("[GA_Fireball] ActivateAbility CALLED"));

	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		UE_LOG(LogTemp, Error, TEXT("[GA_Fireball] CommitAbility FAILED (Cost/Cooldown/Blocked)"));
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	// ==== 여기서부터 스폰 ====
	AActor* Avatar = ActorInfo->AvatarActor.Get();
	UWorld* World = Avatar ? Avatar->GetWorld() : nullptr;
	UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get();

	if (!Avatar || !World || !ASC || !ProjectileClass)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	const FVector SpawnLoc = Avatar->GetActorLocation() + Avatar->GetActorForwardVector() * 150.f + FVector(0, 0, 80.f);
	const FRotator SpawnRot = Avatar->GetActorRotation();
	FTransform TM(SpawnRot, SpawnLoc);

	FActorSpawnParameters Params;
	Params.Owner = Avatar;
	Params.Instigator = Cast<APawn>(Avatar);
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AFireballProjectile* P = World->SpawnActor<AFireballProjectile>(ProjectileClass, TM, Params);
	if (P)
	{
		P->SetSourceASC(ASC);
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
}
