// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/TimePlayerState.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystem/TimeAbilitySystemComponent.h"
#include "AbilitySystem/TimeAttributeSet.h"

ATimePlayerState::ATimePlayerState()
{
	AbilitySystemComponent = CreateDefaultSubobject<UTimeAbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	AttributeSet = CreateDefaultSubobject<UTimeAttributeSet>("AttributeSet");
	SetNetUpdateFrequency(100.f);
}

void ATimePlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
}

UAbilitySystemComponent* ATimePlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void ATimePlayerState::OnRep_Level(int32 OldLevel)
{
}
