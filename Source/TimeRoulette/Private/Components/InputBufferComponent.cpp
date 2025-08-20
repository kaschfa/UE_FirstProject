// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/InputBufferComponent.h"

// Sets default values for this component's properties
UInputBufferComponent::UInputBufferComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

FGameplayTag UInputBufferComponent::GetBufferedInputTag() const
{
	if (BufferedInputTag.IsValid()) return BufferedInputTag;
	return FGameplayTag();
}

bool UInputBufferComponent::ConsumeBufferedInputTag(FGameplayTag& OutInputTag)
{
	OutInputTag = GetBufferedInputTag();
	BufferedInputTag = FGameplayTag();
	return BufferedInputTag.IsValid();
}

void UInputBufferComponent::BufferInput(const FGameplayTag& InputTag)
{
	BufferedInputTag = InputTag;
}

void UInputBufferComponent::ClearBuffer()
{
	BufferedInputTag = FGameplayTag();
}

