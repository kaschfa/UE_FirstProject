// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Characters/TimeCharacterBase.h"
#include "TimeCharacterPlayer.generated.h"

class UInputBufferComponent;
class IEquipmentInterface;
class UTimePreCMCTick;
enum class EMovementGait : uint8;
class ATimePlayerController;
class UCameraComponent;
class USpringArmComponent;

UENUM(BlueprintType)
enum class EMovementGait : uint8
{
	EMG_Walk UMETA(DisplayName = "Walk"),
	EMG_Run UMETA(DisplayName = "Run"),
	EMG_Sprint UMETA(DisplayName = "Sprint")
};

/**
 * 
 */
UCLASS()
class TIMEROULETTE_API ATimeCharacterPlayer : public ATimeCharacterBase
{
	GENERATED_BODY()


public:
	ATimeCharacterPlayer();

	void InitializeCamera();

	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;

	virtual void Die() override;

	UInputBufferComponent* GetInputBufferComponent() {return InputBufferComponent;};
	
	UFUNCTION(BlueprintPure)
	bool CanSprint();

	UFUNCTION(BlueprintCallable)
	EMovementGait GetCurrentGait() const {return CurrentGait;}

	virtual UStateTreeComponent* GetStateTreeComponent_Implementation() override;

	UPROPERTY(BlueprintReadOnly)
	bool bJustLanded = false;

	UPROPERTY(BlueprintReadOnly)
	FVector LandVelocity;

	UPROPERTY(BlueprintReadWrite)
	TMap<FGameplayTag, TObjectPtr<AActor>> Equipment;
	
protected:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Animations")
	void PreCMCTick();

	UFUNCTION()
	void UpdateRotation_PreCMC();

	UFUNCTION()
	void UpdateMovement_PreCMC();

	UFUNCTION(BlueprintPure)
	EMovementGait GetDesiredGait();

	UFUNCTION(BlueprintPure)
	float CalculateMaxAcceleration();

	UFUNCTION(BlueprintPure)
	float CalculateBrakingDeceleration();

	UFUNCTION(BlueprintPure)
	float CalculateGroundFriction();

	UFUNCTION(BlueprintPure)
	float CalculateMaxSpeed();

	UFUNCTION(BlueprintPure)
	float CalculateMaxCrouchSpeed();

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<ATimePlayerController> TimePlayerController;

	/*
	 * Movement
	 */
	UPROPERTY(EditDefaultsOnly ,BlueprintReadOnly, Category= "Movement")
	TObjectPtr<UCurveFloat> StrafeSpeedCurve;
	UPROPERTY(EditDefaultsOnly ,BlueprintReadWrite, Category= "Movement")
	FVector WalkSpeeds = FVector(200.f, 180.f, 150.f);
	UPROPERTY(EditDefaultsOnly ,BlueprintReadWrite, Category= "Movement")
	FVector RunSpeeds = FVector(500.f, 350.f, 300.f);
	UPROPERTY(EditDefaultsOnly ,BlueprintReadWrite, Category= "Movement")
	FVector SprintSpeeds = FVector(700.f, 700.f, 700.f);
	UPROPERTY(EditDefaultsOnly ,BlueprintReadWrite, Category= "Movement")
	FVector CrouchSpeeds = FVector(225.f, 200.f, 180.f);
	UPROPERTY(EditDefaultsOnly ,BlueprintReadOnly, Category= "Movement")
	TMap<EMovementGait, FVector> GaitSpeedMap;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	EMovementGait CurrentGait;

	virtual void Landed(const FHitResult& Hit) override;

	void OnJustLandedTimer();
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UTimePreCMCTick> PreCMC;
private:
	virtual void InitAbilityActorInfo() override;

	
	UPROPERTY(VisibleAnywhere)
	USpringArmComponent* CameraBoom;
	UPROPERTY(VisibleAnywhere)
	UCameraComponent* ViewCamera;
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStateTreeComponent> StateTreeComponent;
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UInputBufferComponent> InputBufferComponent ;
	

	bool bFullMovementInput = true;

	FTimerHandle JustLandedTimerHandle;;
};

