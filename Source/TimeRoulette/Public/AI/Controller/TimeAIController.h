// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionTypes.h"
#include "TimeAIController.generated.h"

struct FActorPerceptionUpdateInfo;
class UStateTreeAIComponent;

USTRUCT(BlueprintType)
struct FStateTreeTargetData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<AActor> Actor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector LastKnownLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bWasSuccessfullySensed;

	FStateTreeTargetData() = default;
	FStateTreeTargetData(AActor* InActor, const FVector& Location, bool Sensed) : Actor(InActor), LastKnownLocation(Location), bWasSuccessfullySensed(Sensed) {}
};

/**
 * 
 */
UCLASS()
class TIMEROULETTE_API ATimeAIController : public AAIController
{
	GENERATED_BODY()

public:
	ATimeAIController();

	void UpdateActiveTarget();
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess="true"))
	TObjectPtr<UStateTreeAIComponent> StateTreeAiComponent;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess="true"))
	TObjectPtr<UAIPerceptionComponent> AIPerceptionComponent;

	void BindCallbacksToDependencies();

	UFUNCTION()
	void OnPerceptionUpdate(AActor* Actor, const FAIStimulus Stimulus);

	UPROPERTY(BlueprintReadWrite, Category="AI|Behaviour", meta=(AllowPrivateAccess="true"))
	TMap<TObjectPtr<AActor>, FAIStimulus> PerceivedActors;

	UPROPERTY(BlueprintReadWrite, Category="AI|Behaviour", meta=(AllowPrivateAccess="true"))
	TObjectPtr<AActor> ActiveTarget;
	
};
