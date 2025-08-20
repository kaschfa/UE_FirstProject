// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Mover/MoverCharacter.h"
#include "Interaction/Interfaces/MovementInterface.h"
#include "MoverPlayerCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
/**
 * 
 */
UCLASS()
class TIMEROULETTE_API AMoverPlayerCharacter : public AMoverCharacter, public IMovementInterface
{
	GENERATED_BODY()

public:
	AMoverPlayerCharacter();
	
	void InitializeCamera();

	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;

	/*
	 * Movement Interface
	 */
	void SetMovementIntent_Implementation(FVector MovementIntent) override;
	void SetJumpPressed_Implementation(bool bPressed) override;
	void SetJumpJustPressed_Implementation(bool bPressed) override;

private:
	virtual void InitAbilityActorInfo() override;

	virtual void OnProduceInput(float DeltaMs, FMoverInputCmdContext& OutInputCmd) override;
	
	UPROPERTY(VisibleAnywhere)
	USpringArmComponent* CameraBoom;
	UPROPERTY(VisibleAnywhere)
	UCameraComponent* ViewCamera;
};
