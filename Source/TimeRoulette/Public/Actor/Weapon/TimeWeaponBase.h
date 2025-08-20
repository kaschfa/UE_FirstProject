// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actor/Equipment/TimeEquipmentBase.h"

#include "GameFramework/Actor.h"
#include "Interaction/Interfaces/EquipmentInterface.h"
#include "TimeWeaponBase.generated.h"

class UTimeComboAbilityBase;
class UGameplayAbility;
class UCapsuleComponent;

UCLASS()
class TIMEROULETTE_API ATimeWeaponBase : public ATimeEquipmentBase, public IEquipmentInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATimeWeaponBase();

	UPROPERTY(BlueprintReadWrite)
	TArray<TObjectPtr<AActor>> IgnoreActors;

	UFUNCTION(BlueprintPure)
	UCapsuleComponent* GetCapsuleCollision(){return Capsule;};

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	FGameplayTag EquipmentSlotTag;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<UCapsuleComponent> Capsule;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<USkeletalMeshComponent> Mesh;

	
};
