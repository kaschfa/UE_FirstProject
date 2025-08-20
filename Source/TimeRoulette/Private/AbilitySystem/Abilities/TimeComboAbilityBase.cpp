// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/TimeComboAbilityBase.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystem/TimeAbilitySystemComponent.h"
#include "Interaction/Interfaces/CombatInterface.h"


void UTimeComboAbilityBase::InputPressed(const FGameplayAbilitySpecHandle Handle,
                                         const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo)
{
	Super::InputPressed(Handle, ActorInfo, ActivationInfo);
	IComboInterface::Execute_ComboInputPressed(GetAbilitySystemComponentFromActorInfo(), Handle);
}

void UTimeComboAbilityBase::CauseDamage(AActor* TargetActor)
{
	FGameplayEffectSpecHandle DamageSpecHandle = MakeOutgoingGameplayEffectSpec(DamageEffectClass, 1.f);
	for(TTuple<FGameplayTag, FScalableFloat> Pair : DamageTypes)
	{
		UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(DamageSpecHandle, Pair.Key, Pair.Value.GetValueAtLevel(GetAbilityLevel()));
	}
	GetAbilitySystemComponentFromActorInfo()->ApplyGameplayEffectSpecToTarget(*DamageSpecHandle.Data.Get(), UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor));
}
