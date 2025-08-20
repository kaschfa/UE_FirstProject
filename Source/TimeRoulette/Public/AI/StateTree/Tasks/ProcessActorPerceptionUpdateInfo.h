// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/StateTreeTaskBlueprintBase.h"
#include "Perception/AIPerceptionComponent.h"
#include "ProcessActorPerceptionUpdateInfo.generated.h"

struct FActorPerceptionUpdateInfo;
/**
 * 
 */
UCLASS()
class TIMEROULETTE_API UProcessActorPerceptionUpdateInfo : public UStateTreeTaskBlueprintBase
{
	GENERATED_BODY()

public:

	// This runs when the state/task starts
	virtual EStateTreeRunStatus EnterState(
		FStateTreeExecutionContext& Context,
		const FStateTreeTransitionResult& Transition) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Input")
	FActorPerceptionUpdateInfo ActorPerceptionInfo = FActorPerceptionUpdateInfo();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output")
	TObjectPtr<AActor> Target;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output")
	float StimulusStrength;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output")
	FVector StimulusLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output")
	bool SuccessfullySensed;
};
