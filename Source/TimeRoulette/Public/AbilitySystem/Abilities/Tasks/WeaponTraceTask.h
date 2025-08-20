// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "Engine/OverlapResult.h"
#include "Kismet/KismetSystemLibrary.h"
#include "WeaponTraceTask.generated.h"

class UCapsuleComponent;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTraceMultiHitSignature, const AActor*, OverlapedActor);

/**
 * 
 */
UCLASS()
class TIMEROULETTE_API UWeaponTraceTask : public UAbilityTask
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FTraceMultiHitSignature OnTrace;
	
	UFUNCTION(BlueprintCallable, Category = "Ability|Tasks", meta = (DisplayName = "Hit Trace", HidePin = "OwningAbility", DefaultToSelf = "OwningAbility"))
	static UWeaponTraceTask* WeaponTraceTask
	(
		UGameplayAbility* OwningAbility,
		UCapsuleComponent* Capsule,
		float TraceInterval = 0.02f
	);

	virtual void Activate() override;
	virtual void TickTask(float DeltaTime) override;
	virtual void OnDestroy(bool bInOwnerFinished) override;

protected:
	TArray<TObjectPtr<AActor>> IgnoreActors;

private:

	float Interval;
	TObjectPtr<UCapsuleComponent> Volume;
	float TimeSinceLastTrace = 0.0f;	
};
