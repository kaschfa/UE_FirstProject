// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameFramework/PlayerController.h"
#include "TimePlayerController.generated.h"

class UInputBufferComponent;
class UStateTreeComponent;
class UTimeInputConfig;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;
class UTimeAbilitySystemComponent;

DECLARE_MULTICAST_DELEGATE_OneParam(FMovementSignature, bool)
DECLARE_MULTICAST_DELEGATE(FMenuToggleSignature);

UENUM(BlueprintType)
enum class EAnalogStickBehaviour : uint8
{
	EAS_SingleGait_FixedSpeed UMETA(DisplayName = "Fixed Speed - Single Gait"),
	EAS_WalkRun_FixedSpeed UMETA(DisplayName = "Fixed Speed - Walk / Run"),
	EAS_SingleGait_VariableSpeed UMETA(DisplayName = "Variable Speed - Single Gait"),
	EAS_WalkRun_VariableSpeed UMETA(DisplayName = "Variable Speed - Walk / Run")
};



USTRUCT(BlueprintType)
struct FCharacterInputState
{
	GENERATED_BODY()

	FCharacterInputState()
	: bWantsToSprint(false)
	, bWantsToWalk(false)
	, bWantsToStrafe(true)
	, bWantsToAim(false)
	{}

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input State")
	bool bWantsToSprint = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input State")
	bool bWantsToWalk = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input State")
	bool bWantsToStrafe = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input State")
	bool bWantsToAim = false;
};

/**
 * 
 */
UCLASS()
class TIMEROULETTE_API ATimePlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ATimePlayerController();
	virtual void PlayerTick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable)
	const FCharacterInputState& GetCharacterInputState() const {return CharacterInputState;};

	UFUNCTION(BlueprintCallable)
	bool IsFullMovementInput() const;

	FMovementSignature MovementDelegate;

	FMenuToggleSignature MenuDelegate;

	//TODO: Figure out better way then making public or writing getter(binding for ui);
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> MenuAction;
protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "States")
	TObjectPtr<UStateTreeComponent> StateTreeComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	EAnalogStickBehaviour MovementStickMode = EAnalogStickBehaviour::EAS_SingleGait_FixedSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	FCharacterInputState CharacterInputState;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TMap<FGameplayTag, FGameplayTag> InputsToActionsMap;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	float AnalogWalkThreshold = 0.7f;
	
	UPROPERTY(BlueprintReadOnly)
	bool bMovementInputOverThreshold = true;

private:

	void MoveTriggered(const FInputActionValue& InputActionValue);
	void MoveCompleted(const FInputActionValue& InputActionValue);
	void Look(const FInputActionValue& InputActionValue);
	void ToggleMenu(const FInputActionValue& InputActionValue);
	
	void AbilityInputTagPressed(FGameplayTag InputTag);
	void AbilityInputTagReleased(FGameplayTag InputTag);
	void AbilityInputTagHeld(FGameplayTag InputTag);

	UFUNCTION()
	void OnComboWindowChanged(const FGameplayTag Tag, int32 NewCount);

	UFUNCTION()
	void OnInputBuffer(const FGameplayTag Tag, int32 NewCount);

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UTimeInputConfig> InputConfig;
	
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputMappingContext> TimeContext;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY()
	TObjectPtr<UTimeAbilitySystemComponent> TimeAbilitySystemComponent;

	UPROPERTY()
	TObjectPtr<UStateTreeComponent> StateTree;

	UPROPERTY()
	TObjectPtr<UInputBufferComponent> InputBuffer;

	UTimeAbilitySystemComponent* GetASC();

	UStateTreeComponent* GetStateTree();

	UInputBufferComponent* GetInputBuffer();

	bool bBufferInput = false;

	
};
