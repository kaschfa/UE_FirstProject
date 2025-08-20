// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/TimeCharacterPlayer.h"

#include "KismetAnimationLibrary.h"
#include "AbilitySystem/TimeAbilitySystemComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/InputBufferComponent.h"
#include "Components/StateTreeComponent.h"
#include "Components/PreCMC/TimePreCMCTick.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Player/TimePlayerController.h"
#include "Player/TimePlayerState.h"
#include "UI/HUD/TimeHUD.h"

ATimeCharacterPlayer::ATimeCharacterPlayer()
{
	InitializeCamera();
	PreCMC = CreateDefaultSubobject<UTimePreCMCTick>("PreCMCComponent");
	StateTreeComponent = CreateDefaultSubobject<UStateTreeComponent>("State Tree");
	InputBufferComponent = CreateDefaultSubobject<UInputBufferComponent>("InputBufferComponent");
	
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	
	
	GaitSpeedMap.Add(EMovementGait::EMG_Walk, WalkSpeeds);
	GaitSpeedMap.Add(EMovementGait::EMG_Run, RunSpeeds);
	GaitSpeedMap.Add(EMovementGait::EMG_Sprint, SprintSpeeds);
}

void ATimeCharacterPlayer::InitializeCamera()
{
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 350.f;

	ViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	ViewCamera->SetupAttachment(CameraBoom);
}

void ATimeCharacterPlayer::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	TimePlayerController = Cast<ATimePlayerController>(NewController);
	InitAbilityActorInfo();
	AddCharacterAbilities();
	
}

void ATimeCharacterPlayer::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	InitAbilityActorInfo();
}

void ATimeCharacterPlayer::Die()
{
	Super::Die();
}

bool ATimeCharacterPlayer::CanSprint()
{
	bool bAbleToSprint = false;
	if (GetCharacterMovement()->bOrientRotationToMovement)
	{
		bAbleToSprint = true;
	}
	else
	{
		const FVector Acceleration = IsLocallyControlled() ? GetPendingMovementInputVector() : GetCharacterMovement()->GetCurrentAcceleration();
		const FRotator DesiredRotation = FRotationMatrix::MakeFromX(Acceleration).Rotator();
		const float DeltaRotationZ = UKismetMathLibrary::Abs(UKismetMathLibrary::NormalizedDeltaRotator(GetActorRotation(), DesiredRotation).Yaw);
		bAbleToSprint = DeltaRotationZ < 50.f;
	}
	return TimePlayerController->GetCharacterInputState().bWantsToSprint && bAbleToSprint;
}

UStateTreeComponent* ATimeCharacterPlayer::GetStateTreeComponent_Implementation()
{
	return StateTreeComponent;
}

void ATimeCharacterPlayer::PreCMCTick_Implementation()
{
	if (!IsValid(TimePlayerController)) return;
	UpdateRotation_PreCMC();
	UpdateMovement_PreCMC();
}

void ATimeCharacterPlayer::UpdateRotation_PreCMC()
{
	// Update rotation Type
	if (TimePlayerController->GetCharacterInputState().bWantsToStrafe || TimePlayerController->GetCharacterInputState().bWantsToAim)
	{
		GetCharacterMovement()->bUseControllerDesiredRotation = true;
		GetCharacterMovement()->bOrientRotationToMovement = false;
	}
	else
	{
		GetCharacterMovement()->bUseControllerDesiredRotation = false;
		GetCharacterMovement()->bOrientRotationToMovement = true;
	}
	// Rotation on Ground instantly to controll root bone rotation in anim instance
	if (GetCharacterMovement()->IsFalling())
	{
		GetCharacterMovement()->RotationRate = FRotator(0.0f, 0.0f, 200.f);
	}
	else
	{
		GetCharacterMovement()->RotationRate = FRotator(0.0f, -1.f, 0.f);
	}
	
}

void ATimeCharacterPlayer::UpdateMovement_PreCMC()
{
	CurrentGait = GetDesiredGait();

	GetCharacterMovement()->MaxAcceleration = CalculateMaxAcceleration();
	GetCharacterMovement()->BrakingDecelerationWalking = CalculateBrakingDeceleration();
	GetCharacterMovement()->GroundFriction = CalculateGroundFriction();

	GetCharacterMovement()->MaxWalkSpeed = CalculateMaxSpeed();
	GetCharacterMovement()->MaxWalkSpeedCrouched = CalculateMaxCrouchSpeed();
}

EMovementGait ATimeCharacterPlayer::GetDesiredGait()
{
	bFullMovementInput = TimePlayerController->IsFullMovementInput();
	if (CanSprint())
	{
		if (bFullMovementInput)
		{
			return EMovementGait::EMG_Sprint;
		}
		return EMovementGait::EMG_Run;
	}
	else
	{
		if (TimePlayerController->GetCharacterInputState().bWantsToWalk)
		{
			return EMovementGait::EMG_Walk;
		}
		if (bFullMovementInput)
		{
			return EMovementGait::EMG_Run;
		}
		return EMovementGait::EMG_Walk;
	}
}

float ATimeCharacterPlayer::CalculateMaxAcceleration()
{
	const FVector Acceleration = GetCharacterMovement()->GetCurrentAcceleration();
	float Speed2D = FVector2D(Acceleration.X, Acceleration.Y).Length();
	switch (CurrentGait)
	{
		case EMovementGait::EMG_Sprint : return UKismetMathLibrary::MapRangeClamped(Speed2D, 300.f, 700.f, 800.f, 300.f);
		default : return 800.f;
	}
}

float ATimeCharacterPlayer::CalculateBrakingDeceleration()
{
	if (GetPendingMovementInputVector().Equals(FVector::ZeroVector))
	{
		return 500.f;
	}
	return 2000.f;
}

float ATimeCharacterPlayer::CalculateGroundFriction()
{
	const FVector Acceleration = GetCharacterMovement()->GetCurrentAcceleration();
	float Speed2D = FVector2D(Acceleration.X, Acceleration.Y).Length();
	switch (CurrentGait)
	{
		case EMovementGait::EMG_Sprint : return UKismetMathLibrary::MapRangeClamped(Speed2D, 0.f, 500.f, 5.f, 3.f);
		default : return 5.f;
	}
}

float ATimeCharacterPlayer::CalculateMaxSpeed()
{
	float StrafeSpeedValue = 0.f;
	if (GetCharacterMovement()->bUseControllerDesiredRotation)
	{
		float Direction = FMath::Abs(UKismetAnimationLibrary::CalculateDirection(GetCharacterMovement()->Velocity, GetActorRotation()));
		StrafeSpeedValue = StrafeSpeedCurve->GetFloatValue(Direction);
	}
	const FVector* SpeedVector = GaitSpeedMap.Find(CurrentGait);
	if (StrafeSpeedValue < 1.f)
	{
		return UKismetMathLibrary::MapRangeClamped(StrafeSpeedValue, 0.f, 1.f, SpeedVector->X, SpeedVector->Y);
	}
	return UKismetMathLibrary::MapRangeClamped(StrafeSpeedValue, 1.f, 2.f, SpeedVector->Y, SpeedVector->Z);
}

float ATimeCharacterPlayer::CalculateMaxCrouchSpeed()
{
	float StrafeSpeedValue = 0.f;
	if (GetCharacterMovement()->bUseControllerDesiredRotation)
	{
		float Direction = FMath::Abs(UKismetAnimationLibrary::CalculateDirection(GetCharacterMovement()->Velocity, GetActorRotation()));
		StrafeSpeedValue = StrafeSpeedCurve->GetFloatValue(Direction);
	}
	if (StrafeSpeedValue < 1.f)
	{
		return UKismetMathLibrary::MapRangeClamped(StrafeSpeedValue, 0.f, 1.f, CrouchSpeeds.X, CrouchSpeeds.Y);
	}
	return UKismetMathLibrary::MapRangeClamped(StrafeSpeedValue, 1.f, 2.f, CrouchSpeeds.Y, CrouchSpeeds.Z);
}

void ATimeCharacterPlayer::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);

	LandVelocity = GetCharacterMovement()->Velocity;
	bJustLanded = true;
	
	GetWorld()->GetTimerManager().ClearTimer(JustLandedTimerHandle);

	GetWorld()->GetTimerManager().SetTimer(JustLandedTimerHandle, this, &ATimeCharacterPlayer::OnJustLandedTimer, 0.3f, false);
}

void ATimeCharacterPlayer::OnJustLandedTimer()
{
	bJustLanded = false;
}

void ATimeCharacterPlayer::InitAbilityActorInfo()
{
	ATimePlayerState* TimePlayerState = GetPlayerState<ATimePlayerState>();
	check(TimePlayerState);
	TimePlayerState->GetAbilitySystemComponent()->InitAbilityActorInfo(TimePlayerState, this);
	Cast<UTimeAbilitySystemComponent>(TimePlayerState->GetAbilitySystemComponent())->AbilityActorInfoSet();
	AbilitySystemComponent = TimePlayerState->GetAbilitySystemComponent();
	AttributeSet = TimePlayerState->GetAttributeSet();

	if (TimePlayerController)
	{
		if (ATimeHUD* TimeHUD = Cast<ATimeHUD>(TimePlayerController->GetHUD()))
		{
			TimeHUD->InitOverlay(TimePlayerController, TimePlayerState, AbilitySystemComponent, AttributeSet);
		}
	}
	InitializeDefaultAttributes();
}
