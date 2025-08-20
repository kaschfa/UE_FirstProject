// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/AbilityTask_TraceDuringMontage.h"

#include "Actor/Weapon/TimeWeaponBase.h"
#include "Components/TimeEquipmentComponent.h"
#include "GameFramework/Character.h"
#include "Interaction/Interfaces/CombatInterface.h"
#include "Kismet/KismetSystemLibrary.h"

UAbilityTask_TraceDuringMontage* UAbilityTask_TraceDuringMontage::TraceDuringMontage(UGameplayAbility* OwningAbility,
                                                                                     FName StartSocket, FName EndSocket, float TraceInterval, float TraceRadius, TEnumAsByte<EDrawDebugTrace::Type> TraceType)
{
	UAbilityTask_TraceDuringMontage* MyTask = NewAbilityTask<UAbilityTask_TraceDuringMontage>(OwningAbility);
	MyTask->TraceStartSocket = StartSocket;
	MyTask->TraceEndSocket = EndSocket;
	MyTask->Interval = TraceInterval;
	MyTask->Radius = TraceRadius;
	MyTask->DebugTraceType = TraceType;
	return MyTask;
}

void UAbilityTask_TraceDuringMontage::Activate()
{
	Super::Activate();
	bTickingTask = true;
	IgnoreActors.AddUnique(GetAvatarActor());
}

void UAbilityTask_TraceDuringMontage::TickTask(float DeltaTime)
{

}

void UAbilityTask_TraceDuringMontage::OnDestroy(bool bInOwnerFinished)
{
	Super::OnDestroy(bInOwnerFinished);
	IgnoreActors.Empty();
}
