// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/TimeGameplayAbilityBase.h"
#include "TimeDamageAbilityBase.generated.h"

/**
 * 
 */
UCLASS()
class TIMEROULETTE_API UTimeDamageAbilityBase : public UTimeGameplayAbilityBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void CauseDamage(AActor* TargetActor);

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Damage")
	TSubclassOf<UGameplayEffect> DamageEffectClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly,Category = "Damage")
	TMap<FGameplayTag, FScalableFloat> DamageTypes;
};
