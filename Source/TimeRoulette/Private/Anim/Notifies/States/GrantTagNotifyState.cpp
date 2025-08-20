// Fill out your copyright notice in the Description page of Project Settings.


#include "Anim/Notifies/States/GrantTagNotifyState.h"

#include "AbilitySystemComponent.h"
#include "Characters/TimeCharacterBase.h"

void UGrantTagNotifyState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                       float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	if (ATimeCharacterBase* Owner = Cast<ATimeCharacterBase>(MeshComp->GetOwner()))
	{
		if (UAbilitySystemComponent* ASC = Owner->GetAbilitySystemComponent())
		{
			ASC->AddLooseGameplayTag(TagToGrant);
		}
	}
}

void UGrantTagNotifyState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	if (ATimeCharacterBase* Owner = Cast<ATimeCharacterBase>(MeshComp->GetOwner()))
	{
		if (UAbilitySystemComponent* ASC = Owner->GetAbilitySystemComponent())
		{
			ASC->RemoveLooseGameplayTag(TagToGrant);
		}
	}
}
