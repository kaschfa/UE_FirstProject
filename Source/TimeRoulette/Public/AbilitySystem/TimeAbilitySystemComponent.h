// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "Interaction/Interfaces/ComboInterface.h"
#include "TimeAbilitySystemComponent.generated.h"



DECLARE_MULTICAST_DELEGATE_OneParam(FEffectAssetTags, const FGameplayTagContainer& /*Asset Tags*/);
DECLARE_MULTICAST_DELEGATE_OneParam(FAbilitiesGiven, UTimeAbilitySystemComponent* AuraAbilitySystemComponent);
DECLARE_DELEGATE_OneParam(FForEachAbility, const FGameplayAbilitySpec&);

/**
 * 
 */
UCLASS()
class TIMEROULETTE_API UTimeAbilitySystemComponent : public UAbilitySystemComponent, public IComboInterface
{
	GENERATED_BODY()

public:
	void AbilityActorInfoSet();

	FEffectAssetTags EffectAssetTags;
	FAbilitiesGiven AbilitiesGivenDelegate;

	UPROPERTY(BlueprintReadWrite)
	int ComboCount = 0;

	/*
	 * ComboInterface
	 */
	virtual void ResetCombo_Implementation() override;
	virtual int GetComboCount_Implementation() const override;
	virtual void ComboInputPressed_Implementation(FGameplayAbilitySpecHandle AbilityToCombo) override;
	virtual void ComboPartFinished_Implementation(float ComboTimer, int MaxComboCount) override;
	virtual void ClearComboTimer_Implementation() override;

	void AddCharacterAbilities(const TArray<TSubclassOf<UGameplayAbility>> StartupAbilities);
	bool bStartupAbilitiesGiven = false;
	UFUNCTION(BlueprintCallable, Category = "TimeAbilitySystem")
	void AbilityInputTagPressed(const FGameplayTag& InputTag);
	UFUNCTION(BlueprintCallable, Category = "TimeAbilitySystem")
	void AbilityInputTagHeld(const FGameplayTag& InputTag);
	UFUNCTION(BlueprintCallable, Category = "TimeAbilitySystem")
	void AbilityInputTagReleased(const FGameplayTag& InputTag);

	void ForEachAbility(const FForEachAbility& Delegate);

	static FGameplayTag GetAbilityTagFromSpec(const FGameplayAbilitySpec& AbilitySpec);
	static FGameplayTag GetInputTagFromSpec(const FGameplayAbilitySpec& AbilitySpec);


	void OnComboTimerExpired();

protected:

	virtual void OnRep_ActivateAbilities() override;
	
	UFUNCTION(Client, Reliable)
	void ClientEffectApplied(UAbilitySystemComponent* AbilitySystemComponent, const FGameplayEffectSpec& EffectSpec, FActiveGameplayEffectHandle ActiveEffectHandle);

	UPROPERTY(BlueprintReadWrite)
	FTimerHandle ComboTimerHandle;

	FGameplayAbilitySpecHandle ComboSpec;
};
