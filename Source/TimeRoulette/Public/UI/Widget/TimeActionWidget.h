// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "UI/Widget/TimeUserWidget.h"
#include "TimeActionWidget.generated.h"

/**
 * 
 */
UCLASS()
class TIMEROULETTE_API UTimeActionWidget : public UTimeUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Action Widget")
	FGameplayTag ActionTag;
};
