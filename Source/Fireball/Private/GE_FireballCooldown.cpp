// Fill out your copyright notice in the Description page of Project Settings.


#include "GE_FireballCooldown.h"
#include "GameplayTagsManager.h"

UGE_FireballCooldown::UGE_FireballCooldown()
{
	DurationPolicy = EGameplayEffectDurationType::HasDuration;
	DurationMagnitude = FScalableFloat(2.0f);
	Period = 0.0f;

	const FGameplayTag CooldownTag = FGameplayTag::RequestGameplayTag(FName("Cooldown.Fireball"));
	InheritableOwnedTagsContainer.AddTag(CooldownTag);
}