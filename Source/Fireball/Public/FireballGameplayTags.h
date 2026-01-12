// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "GameplayTagContainer.h"

struct FFireballGameplayTags
{
	static FGameplayTag State_Burn;
	static FGameplayTag GC_Burn;

	static void InitTags()
	{
		State_Burn = FGameplayTag::RequestGameplayTag(FName("GameplayCue.State.Burn"));
		GC_Burn = FGameplayTag::RequestGameplayTag(FName("GameplayCue.State.Burn"));
	}
};