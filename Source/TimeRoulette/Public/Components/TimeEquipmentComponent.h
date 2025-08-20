// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Actor/Equipment/TimeEquipmentBase.h"
#include "Components/ActorComponent.h"
#include "TimeEquipmentComponent.generated.h"

class ATimeWeaponBase;
DECLARE_MULTICAST_DELEGATE_OneParam(FEquippedSignature, const FEquipmentProperties&);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FWeaponHitSignature, AActor*, OtherActor);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TIMEROULETTE_API UTimeEquipmentComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UTimeEquipmentComponent();

	FEquippedSignature EquippedDelegate;

	UPROPERTY(BlueprintAssignable)
	FWeaponHitSignature WeaponHitDelegate;

	UFUNCTION(BlueprintPure, Category = "TimeEquipment")
	ATimeWeaponBase* GetWeapon();

	bool HasWeapon();
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TMap<FGameplayTag, FName> EquipmentSocketMap;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TMap<FGameplayTag, TSubclassOf<ATimeEquipmentBase>> StartEquipment;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TMap<FGameplayTag, ATimeEquipmentBase*> CurrentEquipment;

	UFUNCTION(BlueprintCallable)
	ATimeEquipmentBase* Equip (const TSubclassOf<ATimeEquipmentBase>& Equipment, const FName SocketName);

	UFUNCTION()
	void OnWeaponHit(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

		
};
