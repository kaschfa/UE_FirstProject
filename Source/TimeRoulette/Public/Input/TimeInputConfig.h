// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "TimeInputConfig.generated.h"


USTRUCT(BlueprintType)
struct FTimeInputAction
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	const class UInputAction* InputAction = nullptr;
	UPROPERTY(EditDefaultsOnly)
	FGameplayTag InputTag = FGameplayTag();
	UPROPERTY(EditDefaultsOnly)
	TArray<ETriggerEvent> ActionTriggers;
};

/**
 * 
 */
UCLASS()
class TIMEROULETTE_API UTimeInputConfig : public UDataAsset
{
	GENERATED_BODY()

public:
	
	const UInputAction* FindAbilityInputActionForTag(const FGameplayTag& InputTag, bool bLogNotFound) const ;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<FTimeInputAction> AbilityInputActions;
};
