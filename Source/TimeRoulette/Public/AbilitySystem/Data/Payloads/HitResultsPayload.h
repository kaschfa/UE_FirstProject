// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "HitResultsPayload.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class TIMEROULETTE_API UHitResultsPayload : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<FHitResult> HitResults;
};
