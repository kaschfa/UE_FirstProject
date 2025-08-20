// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/TimeGameplayAbilityBase.h"
#include "TimeComboAbilityBase.generated.h"

class UTimeEquipmentComponent;
class UTimeAbilitySystemComponent;
/**
 * 
 */
UCLASS()
class TIMEROULETTE_API UTimeComboAbilityBase : public UTimeGameplayAbilityBase
{
	GENERATED_BODY()
public:

	virtual void InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) override;
	UFUNCTION(BlueprintCallable)
	void CauseDamage(AActor* TargetActor);

protected:

	UPROPERTY(BlueprintReadOnly)
	TArray<TObjectPtr<UAnimMontage>> Montages;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> DamageEffectClass;

	UPROPERTY(EditDefaultsOnly, Category = "Damage")
	TMap<FGameplayTag, FScalableFloat> DamageTypes;
};
