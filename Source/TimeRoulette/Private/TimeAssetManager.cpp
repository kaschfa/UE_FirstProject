// Fill out your copyright notice in the Description page of Project Settings.


#include "TimeAssetManager.h"

#include "AbilitySystemGlobals.h"
#include "TimeGameplayTags.h"

UTimeAssetManager& UTimeAssetManager::Get()
{
	check(GEngine);

	UTimeAssetManager* TimeAssetManager = Cast<UTimeAssetManager>(GEngine->AssetManager);
	return *TimeAssetManager;
}

void UTimeAssetManager::StartInitialLoading()
{
	Super::StartInitialLoading();
	FTimeGameplayTags::InitializeNativeGameplayTags();
	// Requiered to use TargetData
	UAbilitySystemGlobals::Get().InitGlobalData();
}
