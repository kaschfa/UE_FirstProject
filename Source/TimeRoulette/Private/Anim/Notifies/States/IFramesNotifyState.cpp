// Fill out your copyright notice in the Description page of Project Settings.


#include "Anim/Notifies/States/IFramesNotifyState.h"

#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"

void UIFramesNotifyState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                      float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	if (ACharacter* Character = Cast<ACharacter>(MeshComp->GetOwner())) Character->GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
}

void UIFramesNotifyState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	if (ACharacter* Character = Cast<ACharacter>(MeshComp->GetOwner())) Character->GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block);
}
