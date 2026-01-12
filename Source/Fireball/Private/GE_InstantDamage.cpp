// Fill out your copyright notice in the Description page of Project Settings.


#include "GE_InstantDamage.h"
#include "ExecCalc_InstantDamage.h"

UGE_InstantDamage::UGE_InstantDamage()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;

	FGameplayEffectExecutionDefinition ExecDef;
	ExecDef.CalculationClass = UExecCalc_InstantDamage::StaticClass();

	Executions.Add(ExecDef);
}