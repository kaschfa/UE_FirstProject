// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "Anim/Notifies/States/WeaponTraceAnimNotifyState.h"
#include "AbilityTask_TraceDuringMontage.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FMontageTraceHitResultDelegate, const TArray<FHitResult>, HitResults);

/**
 * 
 */
UCLASS()
class TIMEROULETTE_API UAbilityTask_TraceDuringMontage : public UAbilityTask
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FMontageTraceHitResultDelegate OnTraceHits;
	UFUNCTION(BlueprintCallable, Category = "Ability|Tasks", meta = (DisplayName = "Trace During Montage", HidePin = "OwningAbility", DefaultToSelf = "OwningAbility"))
	static UAbilityTask_TraceDuringMontage* TraceDuringMontage(
		UGameplayAbility* OwningAbility,
		FName StartSocket,
		FName EndSocket,
		float TraceInterval = 0.02f,
		float TraceRadius = 10.0f,
		TEnumAsByte<EDrawDebugTrace::Type> TraceType = EDrawDebugTrace::None
	);

	virtual void Activate() override;
	virtual void TickTask(float DeltaTime) override;
	virtual void OnDestroy(bool bInOwnerFinished) override;

protected:
	TArray<TObjectPtr<AActor>> IgnoreActors;

	
	
private:
	FName TraceStartSocket;
	FName TraceEndSocket;
	float Interval;
	float Radius;
	TEnumAsByte<EDrawDebugTrace::Type> DebugTraceType;

	float TimeSinceLastTrace = 0.0f;	
};
