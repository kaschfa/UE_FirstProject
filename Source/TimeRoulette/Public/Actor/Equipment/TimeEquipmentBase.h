// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "GameplayTagContainer.h"
#include "GameFramework/Actor.h"
#include "TimeEquipmentBase.generated.h"



USTRUCT(BlueprintType)
struct FEquipmentProperties
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag EquipmentTypeTag = FGameplayTag();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<TSubclassOf<UGameplayEffect>> EquipmentStartEffects = TArray<TSubclassOf<UGameplayEffect>>();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<TSubclassOf<UGameplayAbility>> EquipmentAbilities = TArray<TSubclassOf<UGameplayAbility>>();
};

UCLASS()
class TIMEROULETTE_API ATimeEquipmentBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATimeEquipmentBase();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FEquipmentProperties EquipmentProperties;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;


	
	
};
