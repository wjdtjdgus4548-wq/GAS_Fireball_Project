#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FireballProjectile.generated.h"

class USphereComponent;
class UProjectileMovementComponent;
class UAbilitySystemComponent;
class UGameplayEffect;

UCLASS()
class FIREBALL_API AFireballProjectile : public AActor
{
	GENERATED_BODY()

public:
	AFireballProjectile();

	// 스폰한 쪽(플레이어 GA)에서 SourceASC 넣어줘야 함
	void SetSourceASC(UAbilitySystemComponent* InASC) { SourceASC = InASC; }

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere)
	USphereComponent* Sphere;

	UPROPERTY(VisibleAnywhere)
	UProjectileMovementComponent* MoveComp;

	UPROPERTY(EditDefaultsOnly, Category = "GAS")
	TSubclassOf<UGameplayEffect> GE_DamageInstantClass;

	UPROPERTY(EditDefaultsOnly, Category = "GAS")
	TSubclassOf<UGameplayEffect> GE_BurnDotClass;

	UPROPERTY()
	UAbilitySystemComponent* SourceASC;
	UFUNCTION()
	void OnSphereOverlap(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	void ApplyInstantDamage(UAbilitySystemComponent* TargetASC, float Damage, const FHitResult& Hit);
	void ApplyBurn(UAbilitySystemComponent* TargetASC, const FHitResult& Hit);
};