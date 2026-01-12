// Fill out your copyright notice in the Description page of Project Settings.


#include "GE_BurnDot.h"
#include "EnemyAttributeSet.h"
#include "GameplayTagsManager.h"

UGE_BurnDot::UGE_BurnDot()
{
	// 5초 동안 유지
	DurationPolicy = EGameplayEffectDurationType::HasDuration;
	DurationMagnitude = FScalableFloat(5.f);

	// 1초마다 한 번씩 실행
	Period = 1.f;

	// Burn 태그 부여
	FGameplayTag BurnTag = FGameplayTag::RequestGameplayTag(FName("GameplayCue.State.Burn"));
	InheritableOwnedTagsContainer.AddTag(BurnTag);

	// Health -1 (매 Tick)
	FGameplayModifierInfo Dot;
	Dot.Attribute = UEnemyAttributeSet::GetHealthAttribute();
	Dot.ModifierOp = EGameplayModOp::Additive;
	Dot.ModifierMagnitude = FScalableFloat(-1.f);

	Modifiers.Add(Dot);
}