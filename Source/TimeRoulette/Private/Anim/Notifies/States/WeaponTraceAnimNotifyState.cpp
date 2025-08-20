// Fill out your copyright notice in the Description page of Project Settings.


#include "Anim/Notifies/States/WeaponTraceAnimNotifyState.h"

#include "TimeGameplayTags.h"
#include "AbilitySystem/TimeAbilitySystemComponent.h"
#include "AbilitySystem/TimeBlueprintFunctionLibrary.h"
#include "AbilitySystem/Data/Payloads/HitResultsPayload.h"
#include "Actor/Weapon/TimeWeaponBase.h"
#include "Characters/TimeCharacterBase.h"
#include "Components/TimeEquipmentComponent.h"
#include "Interaction/Interfaces/CombatInterface.h"
#include "Kismet/KismetSystemLibrary.h"

void UWeaponTraceAnimNotifyState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                              float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
}

void UWeaponTraceAnimNotifyState::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
}
