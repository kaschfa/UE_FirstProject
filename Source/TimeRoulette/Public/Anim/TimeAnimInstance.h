// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimNodeReference.h"
#include "Animation/TrajectoryTypes.h"
#include "Characters/TimeCharacterPlayer.h"
#include "PoseSearch/PoseSearchTrajectoryLibrary.h"
#include "TimeAnimInstance.generated.h"

class UTimeCharacterMovementComponent;
class ATimeCharacterPlayer;

UENUM(BlueprintType)
enum class EMovementBase : uint8
{
	EMB_OnGround UMETA(DisplayName = "OnGround"),
	EMB_InAir UMETA(DisplayName = "InAir")
};

UENUM(BlueprintType)
enum class ERotationMode : uint8
{
	ERM_OrientToMovement UMETA(DisplayName = "OrientToMovement"),
	ERM_Strafe UMETA(DisplayName = "Strafe"),
};

UENUM(BlueprintType)
enum class EMovementState : uint8
{
	EMS_Idle UMETA(DisplayName = "Idle"),
	EMS_Moving UMETA(DisplayName = "Moving")
};

UENUM(BlueprintType)
enum class ECharacterStance : uint8
{
	ECS_Standing UMETA(DisplayName = "Standing"),
	ECS_Crouch UMETA(DisplayName = "Crouching")
};

/**
 * 
 */
UCLASS()
class TIMEROULETTE_API UTimeAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:

	UPROPERTY(BlueprintReadWrite, Category = "Essential")
	TObjectPtr<ATimeCharacterPlayer> PlayerCharacter;

	UPROPERTY(BlueprintReadWrite, Category = "Essential")
	TObjectPtr<UCharacterMovementComponent> CharacterMovement;

protected:

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Trajectory")
	FPoseSearchTrajectoryData TrajectoryGenerationDataIdle;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Trajectory")
	FPoseSearchTrajectoryData TrajectoryGenerationDataMoving;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Trajectory")
	FTransformTrajectory Trajectory;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Trajectory")
	FPoseSearchTrajectory_WorldCollisionResults TrajectoryCollision;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Trajectory")
	FVector TrjPastVelocity;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Trajectory")
	FVector TrjCurrentVelocity;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Trajectory")
	FVector TrjFutureVelocity;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Trajectory")
	float PreviousDesiredControllerYaw;

	UPROPERTY(BlueprintReadWrite, Category = "Essential")
	FTransform CharacterTransformLastFrame;
	UPROPERTY(BlueprintReadWrite, Category = "Essential")
	FTransform CharacterTransform;
	UPROPERTY(BlueprintReadWrite, Category = "Essential")
	FTransform RootTransform;
	UPROPERTY(BlueprintReadWrite, Category = "Essential")
	FVector VelocityLastFrame;
	UPROPERTY(BlueprintReadWrite, Category = "Essential")
	FVector Velocity;
	UPROPERTY(BlueprintReadWrite, Category = "Essential")
	FVector VelocityAcceleration;
	UPROPERTY(BlueprintReadWrite, Category = "Essential")
	FVector LastNonZeroVelocity;
	UPROPERTY(BlueprintReadWrite, Category = "Essential")
	float Speed2D;
	UPROPERTY(BlueprintReadWrite, Category = "Essential")
	bool bHasVelocity;
	UPROPERTY(BlueprintReadWrite, Category = "Essential")
	FVector AccelerationLastFrame;
	UPROPERTY(BlueprintReadWrite, Category = "Essential")
	FVector Acceleration;
	UPROPERTY(BlueprintReadWrite, Category = "Essential")
	float AccelerationAmount;
	UPROPERTY(BlueprintReadWrite, Category = "Essential")
	bool bHasAcceleration;

	UPROPERTY(BlueprintReadWrite, Category = "States")
	EMovementBase MovementBase;
	UPROPERTY(BlueprintReadWrite, Category = "States")
	EMovementBase MovementBaseLastFrame;
	UPROPERTY(BlueprintReadWrite, Category = "States")
	ERotationMode RotationMode;
	UPROPERTY(BlueprintReadWrite, Category = "States")
	ERotationMode RotationModeLastFrame;
	UPROPERTY(BlueprintReadWrite, Category = "States")
	EMovementState MovementState;
	UPROPERTY(BlueprintReadWrite, Category = "States")
	EMovementState MovementStateLastFrame;
	UPROPERTY(BlueprintReadWrite, Category = "States")
	EMovementGait Gait;
	UPROPERTY(BlueprintReadWrite, Category = "States")
	EMovementGait GaitLastFrame;
	UPROPERTY(BlueprintReadWrite, Category = "States")
	ECharacterStance Stance;
	UPROPERTY(BlueprintReadWrite, Category = "States")
	ECharacterStance StanceLastFrame;


};
