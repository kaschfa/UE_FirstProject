// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TimePreCMCTick.generated.h"


class ATimeCharacterPlayer;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TIMEROULETTE_API UTimePreCMCTick : public UActorComponent
{
	GENERATED_BODY()

public:	
	UTimePreCMCTick();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
protected:
	virtual void BeginPlay() override;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<ATimeCharacterPlayer> TimeCharacter;
	



		
};
