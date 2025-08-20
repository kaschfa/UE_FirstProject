// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayAbilitySpecHandle.h"
#include "UObject/Interface.h"
#include "ComboInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UComboInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class TIMEROULETTE_API IComboInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "ComboInterface")
	void ResetCombo();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "ComboInterface")
	int GetComboCount() const;

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "ComboInterface")
	void ComboInputPressed(FGameplayAbilitySpecHandle AbilityToActivate);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "ComboInterface")
	void ComboPartFinished(float ComboTimer, int MaxComboCount);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "ComboInterface")
	void ClearComboTimer();
};
