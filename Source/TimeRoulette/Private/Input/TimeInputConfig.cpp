// Fill out your copyright notice in the Description page of Project Settings.


#include "Input/TimeInputConfig.h"

const UInputAction* UTimeInputConfig::FindAbilityInputActionForTag(const FGameplayTag& InputTag,
	bool bLogNotFound) const
{
	for (const FTimeInputAction& TimeIA : AbilityInputActions)
	{
		if (TimeIA.InputAction && TimeIA.InputTag == InputTag)
		{
			return TimeIA.InputAction;
		}
	}
	if (bLogNotFound) UE_LOG(LogTemp, Error, TEXT("Can't find AbilityInputAction for InputTag [%s], on InputConfig [%s]"), *InputTag.ToString(), *GetNameSafe(this));

	return nullptr;
}
