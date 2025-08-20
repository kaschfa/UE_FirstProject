// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/Tasks/WeaponTraceTask.h"

#include "AnimNotifyWeaponTrace.h"
#include "Actor/Weapon/TimeWeaponBase.h"
#include "Components/CapsuleComponent.h"


UWeaponTraceTask* UWeaponTraceTask::WeaponTraceTask(UGameplayAbility* OwningAbility, UCapsuleComponent* Capsule, float TraceInterval)
{
	UWeaponTraceTask* MyTask = NewAbilityTask<UWeaponTraceTask>(OwningAbility);
	MyTask->Interval = TraceInterval;
	MyTask->Volume = Capsule;
	return MyTask;
}

void UWeaponTraceTask::Activate()
{
	Super::Activate();
	bTickingTask = true;
	IgnoreActors.AddUnique(GetAvatarActor());
	Volume->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	Volume->SetHiddenInGame(false);
}

void UWeaponTraceTask::TickTask(float DeltaTime)
{
	Super::TickTask(DeltaTime);
	TimeSinceLastTrace += DeltaTime;
	if (TimeSinceLastTrace >= Interval)
	{
		TimeSinceLastTrace = 0.0f;
		
		//UKismetSystemLibrary::CapsuleTraceMulti(Mesh, TraceCenter, TraceCenter, Radius, TraceHalfSize, UEngineTypes::ConvertToTraceType(ECC_GameTraceChannel1), false, IgnoreActors, DebugTraceType, HitResults, true);
		TArray<FOverlapResult> Overlaps;
		FComponentQueryParams Params;
		Params.AddIgnoredActors(IgnoreActors);
		GetWorld()->ComponentOverlapMultiByChannel(Overlaps, Volume, Volume->GetComponentLocation(), Volume->GetComponentQuat(), ECC_GameTraceChannel1, Params);
		TArray<AActor*> HitActors;
		for (FOverlapResult& Overlap : Overlaps)
		{
			if (!IgnoreActors.Contains(Overlap.GetActor()))OnTrace.Broadcast(Overlap.GetActor());
			IgnoreActors.AddUnique(Overlap.GetActor());
		}
	}
}

void UWeaponTraceTask::OnDestroy(bool bInOwnerFinished)
{
	Super::OnDestroy(bInOwnerFinished);
	IgnoreActors.Empty();
	Volume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Volume->SetHiddenInGame(true);
}
