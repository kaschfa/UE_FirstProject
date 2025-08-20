// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/TimeAbilitySystemGlobals.h"

#include "TimeAbilityTypes.h"

FGameplayEffectContext* UTimeAbilitySystemGlobals::AllocGameplayEffectContext() const
{
	return new FTimeGameplayEffectContext();
}
