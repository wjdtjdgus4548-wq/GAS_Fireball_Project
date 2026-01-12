// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GameplayTagContainer.h"
#include "GA_Fireball.generated.h"

class AFireballProjectile;
class UGameplayEffect;

UCLASS()
class FIREBALL_API UGA_Fireball : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UGA_Fireball();

	// === Ability Activate ===
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

protected:
	// 발사체 클래스 (BP_GA_Fireball에서 지정해도 되고, C++에서 지정해도 됨)
	UPROPERTY(EditAnywhere, Category = "Fireball")
	TSubclassOf<AFireballProjectile> ProjectileClass;

	// 마나 -10 GE (C++로 기본값 지정해둠)
	UPROPERTY(EditDefaultsOnly, Category = "Fireball|Cost")
	TSubclassOf<UGameplayEffect> CostGEClass;

	// ====== 쿨다운(확정 동작) : Loose Tag + 타이머 ======
	UPROPERTY(EditDefaultsOnly, Category = "Fireball|Cooldown")
	float CooldownSeconds = 2.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Fireball|Cooldown")
	FGameplayTag CooldownTag;

	// GE를 ASC에 직접 적용하는 유틸
	bool ApplyGEToOwner(TSubclassOf<UGameplayEffect> GEClass,
		const FGameplayAbilityActorInfo* ActorInfo) const;

	// LooseTag 방식 쿨다운 적용
	void ApplyCooldownLooseTag(const FGameplayAbilityActorInfo* ActorInfo) const;
};
