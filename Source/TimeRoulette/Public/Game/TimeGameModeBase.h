// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TimeGameModeBase.generated.h"

class UCharacterInfo;
/**
 * 
 */
UCLASS()
class TIMEROULETTE_API ATimeGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category = "CharacterClassDefaults")
	TObjectPtr<UCharacterInfo> CharacterInfo;
};
