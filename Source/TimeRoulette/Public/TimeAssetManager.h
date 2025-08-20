// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/AssetManager.h"
#include "TimeAssetManager.generated.h"

/**
 * 
 */
UCLASS()
class TIMEROULETTE_API UTimeAssetManager : public UAssetManager
{
	GENERATED_BODY()

public:

	static UTimeAssetManager& Get();
	
protected:

	virtual void StartInitialLoading() override;
};
