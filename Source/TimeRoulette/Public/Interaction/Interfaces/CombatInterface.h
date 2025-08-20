// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "NiagaraSystem.h"
#include "UObject/Interface.h"
#include "CombatInterface.generated.h"

class UCapsuleComponent;
class UStateTreeComponent;
class UTimeEquipmentComponent;
class UAbilitySystemComponent;
// This class does not need to be modified.
UINTERFACE(MinimalAPI, BlueprintType)
class UCombatInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class TIMEROULETTE_API ICombatInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	//virtual int32 GetPlayerLevel();
	UFUNCTION(BlueprintNativeEvent ,BlueprintCallable)
	FVector GetCombatSocketLocation(const FGameplayTag& MontageTag);
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void SetOrUpdateFacingTargetLocation(const FVector& TargetLocation);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	UAnimMontage* GetHitReactMontage();
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	UAnimMontage* GetDodgeMontage();

	virtual void Die() = 0;

	UFUNCTION(BlueprintNativeEvent ,BlueprintCallable)
	bool IsDead() const;
	UFUNCTION(BlueprintNativeEvent ,BlueprintCallable)
	AActor* GetAvatar();

	UFUNCTION(BlueprintNativeEvent ,BlueprintCallable)
	UNiagaraSystem* GetBloodEffect();

	UFUNCTION(BlueprintNativeEvent ,BlueprintCallable)
	UTimeEquipmentComponent* GetEquipmentComponent();

	UFUNCTION(BlueprintNativeEvent ,BlueprintCallable)
	UStateTreeComponent* GetStateTreeComponent();

	UFUNCTION(BlueprintNativeEvent ,BlueprintCallable)
	UCapsuleComponent* GetAttackHitbox(const FName& VolumeTagName);
};
