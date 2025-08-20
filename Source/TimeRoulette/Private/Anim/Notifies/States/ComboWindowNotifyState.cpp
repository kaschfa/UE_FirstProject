// Fill out your copyright notice in the Description page of Project Settings.


#include "Anim/Notifies/States/ComboWindowNotifyState.h"

#include "AbilitySystemComponent.h"
#include "TimeGameplayTags.h"
#include "AbilitySystem/TimeBlueprintFunctionLibrary.h"
#include "Characters/TimeCharacterBase.h"

void UComboWindowNotifyState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                          float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	if (ATimeCharacterBase* Owner = Cast<ATimeCharacterBase>(MeshComp->GetOwner()))
	{
		if (UAbilitySystemComponent* ASC = Owner->GetAbilitySystemComponent())
		{
			const FGameplayEventData Payload = FGameplayEventData();
			ASC->HandleGameplayEvent(FTimeGameplayTags::Get().Abilities_Event_EndAbility, &Payload);
			ASC->AddLooseGameplayTag(FTimeGameplayTags::Get().Abilities_Event_ComboWindow);
		}
	}
}

void UComboWindowNotifyState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	if (ATimeCharacterBase* Owner = Cast<ATimeCharacterBase>(MeshComp->GetOwner()))
	{
		if (UAbilitySystemComponent* ASC = Owner->GetAbilitySystemComponent())
		{
			ASC->RemoveLooseGameplayTag(FTimeGameplayTags::Get().Abilities_Event_ComboWindow);
		}
	}
}
