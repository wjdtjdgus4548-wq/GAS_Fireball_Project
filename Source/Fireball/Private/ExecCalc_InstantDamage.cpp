#include "ExecCalc_InstantDamage.h"

#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "GameplayEffectExtension.h"
#include "EnemyAttributeSet.h"
#include "GameplayTagContainer.h" 


UExecCalc_InstantDamage::UExecCalc_InstantDamage()
{
	// 캡처할 거 없음
}

void UExecCalc_InstantDamage::Execute_Implementation(
	const FGameplayEffectCustomExecutionParameters& ExecutionParams,
	FGameplayEffectCustomExecutionOutput& OutExecutionOutput
) const
{
	UAbilitySystemComponent* TargetASC = ExecutionParams.GetTargetAbilitySystemComponent();
	if (!TargetASC) return;

	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();


	FGameplayTag DamageTag = FGameplayTag::RequestGameplayTag(FName("Data.Damage"));

	
	const float Damage = Spec.GetSetByCallerMagnitude(DamageTag, false, 0.f);
	

	if (Damage > 0.f)
	{
		OutExecutionOutput.AddOutputModifier(
			FGameplayModifierEvaluatedData(
				UEnemyAttributeSet::GetHealthAttribute(),
				EGameplayModOp::Additive,
				-Damage
			)
		);
	}

	UE_LOG(LogTemp, Warning, TEXT("[ExecCalc_InstantDamage] Apply Damage = %f"), Damage);
}