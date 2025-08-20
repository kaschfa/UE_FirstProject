// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/PreCMC/TimePreCMCTick.h"

#include "Characters/TimeCharacterPlayer.h"

// Sets default values for this component's properties
UTimePreCMCTick::UTimePreCMCTick()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	
}


// Called when the game starts
void UTimePreCMCTick::BeginPlay()
{
	Super::BeginPlay();

	TimeCharacter = Cast<ATimeCharacterPlayer>(GetOwner());
	
}


// Called every frame
void UTimePreCMCTick::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	TimeCharacter->PreCMCTick_Implementation();
}

