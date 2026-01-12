// Fill out your copyright notice in the Description page of Project Settings.

#include "GE_FireballCost.h"
#include "PlayerAttributeSet.h"

UGE_FireballCost::UGE_FireballCost()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;

	FGameplayModifierInfo ManaCost;
	ManaCost.Attribute = UPlayerAttributeSet::GetManaAttribute();
	ManaCost.ModifierOp = EGameplayModOp::Additive;
	ManaCost.ModifierMagnitude = FScalableFloat(-10.f);

	Modifiers.Add(ManaCost);
}