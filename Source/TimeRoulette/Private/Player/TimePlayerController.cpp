// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/TimePlayerController.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "TimeGameplayTags.h"
#include "AbilitySystem/TimeAbilitySystemComponent.h"
#include "AbilitySystem/TimeBlueprintFunctionLibrary.h"
#include "Characters/TimeCharacterPlayer.h"
#include "Components/InputBufferComponent.h"
#include "Input/TimeInputComponent.h"
#include "Interaction/Interfaces/CombatInterface.h"

ATimePlayerController::ATimePlayerController()
{
}

void ATimePlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);
}

bool ATimePlayerController::IsFullMovementInput() const
{
	switch (MovementStickMode)
	{
		case EAnalogStickBehaviour::EAS_SingleGait_FixedSpeed : return true;
		case EAnalogStickBehaviour::EAS_SingleGait_VariableSpeed : return true;
		default : return bMovementInputOverThreshold;
		
	}
}

void ATimePlayerController::BeginPlay()
{
	Super::BeginPlay();

	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (Subsystem)
	{
		Subsystem->AddMappingContext(TimeContext, 1);
	}
	if (GetASC())
	{
		GetASC()->RegisterGameplayTagEvent(FTimeGameplayTags::Get().Abilities_Event_ComboWindow, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ATimePlayerController::OnComboWindowChanged);
		GetASC()->RegisterGameplayTagEvent(FTimeGameplayTags::Get().Input_Buffer, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ATimePlayerController::OnInputBuffer);
	}
}

void ATimePlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UTimeInputComponent* TimeInputComponent = CastChecked<UTimeInputComponent>(InputComponent);
	
	TimeInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ATimePlayerController::MoveTriggered);
	TimeInputComponent->BindAction(MoveAction, ETriggerEvent::Completed, this, &ATimePlayerController::MoveCompleted);
	TimeInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ATimePlayerController::Look);
	TimeInputComponent->BindAction(MenuAction, ETriggerEvent::Started, this, &ATimePlayerController::ToggleMenu);

	TimeInputComponent->BindAbilityActions(InputConfig, this, &ATimePlayerController::AbilityInputTagPressed, &ATimePlayerController::AbilityInputTagReleased, &ATimePlayerController::AbilityInputTagHeld);
}

void ATimePlayerController::MoveTriggered(const FInputActionValue& InputActionValue)
{
	FVector2D InputAxisVector =InputActionValue.Get<FVector2D>();
	bMovementInputOverThreshold = InputAxisVector.Length() >= AnalogWalkThreshold;
	const FRotator Rotation = GetControlRotation();
	const FRotator YawRotation(0.f, Rotation.Yaw, 0.f);

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	if (APawn* ControlledPawn = GetPawn<APawn>())
	{
		if (MovementStickMode == EAnalogStickBehaviour::EAS_SingleGait_FixedSpeed || MovementStickMode == EAnalogStickBehaviour::EAS_WalkRun_FixedSpeed)
		{
			InputAxisVector = InputAxisVector.GetSafeNormal();
		}
		MovementDelegate.Broadcast(true);
		ControlledPawn->AddMovementInput(ForwardDirection, InputAxisVector.Y);
		ControlledPawn->AddMovementInput(RightDirection, InputAxisVector.X);
	}
}

void ATimePlayerController::MoveCompleted(const FInputActionValue& InputActionValue)
{
	MovementDelegate.Broadcast(false);
}

void ATimePlayerController::Look(const FInputActionValue& InputActionValue)
{
	const FVector2D LookAxis = InputActionValue.Get<FVector2D>();
	if (APawn* ControlledPawn = GetPawn<APawn>())
	{
		ControlledPawn->AddControllerPitchInput(LookAxis.Y);
		ControlledPawn->AddControllerYawInput(LookAxis.X);
	}
}

void ATimePlayerController::ToggleMenu(const FInputActionValue& InputActionValue)
{
	MenuDelegate.Broadcast();
}

void ATimePlayerController::AbilityInputTagPressed(FGameplayTag InputTag)
{
	if (GetASC() )
	{
		if (bBufferInput)
		{
			GetInputBuffer()->BufferInput(InputTag);
		}
		else
		{
			GetASC()->AbilityInputTagPressed(InputTag);
		}
	}
}

void ATimePlayerController::AbilityInputTagReleased(FGameplayTag InputTag)
{
	if (GetASC()) GetASC()->AbilityInputTagReleased(InputTag);
}

void ATimePlayerController::AbilityInputTagHeld(FGameplayTag InputTag)
{
	if (GetASC()) GetASC()->AbilityInputTagHeld(InputTag);
}

void ATimePlayerController::OnComboWindowChanged(const FGameplayTag Tag, int32 NewCount)
{
	if (NewCount > 0)
	{
		bBufferInput = false;
		FGameplayTag InputTag;
		GetInputBuffer()->ConsumeBufferedInputTag(InputTag);
		GetASC()->AbilityInputTagPressed(InputTag);
	}
	else
	{
		GetInputBuffer()->ClearBuffer();
	}
}

void ATimePlayerController::OnInputBuffer(const FGameplayTag Tag, int32 NewCount)
{
	if (NewCount > 0)
	{
		bBufferInput = true;
	}
	else
	{
		bBufferInput = false;
	}
}

UTimeAbilitySystemComponent* ATimePlayerController::GetASC()
{
	if (TimeAbilitySystemComponent == nullptr)
	{
		TimeAbilitySystemComponent = Cast<UTimeAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn<APawn>()));
	}
	return TimeAbilitySystemComponent;
}

UStateTreeComponent* ATimePlayerController::GetStateTree()
{
	if (StateTree == nullptr)
	{
		StateTree = ICombatInterface::Execute_GetStateTreeComponent(GetPawn());
	}
	return StateTree;
}

UInputBufferComponent* ATimePlayerController::GetInputBuffer()
{
	if (InputBuffer == nullptr)
	{
		InputBuffer = UTimeBlueprintFunctionLibrary::GetInputBufferComponent(Cast<ATimeCharacterPlayer>(GetPawn<ACharacter>()));
	}
	return InputBuffer;
}

