// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "MoverSimulationTypes.h"
#include "GameFramework/Pawn.h"
#include "Interaction/Interfaces/CombatInterface.h"
#include "MoverCharacter.generated.h"

class UCapsuleComponent;
class UCharacterMoverComponent;
class UGameplayAbility;
class UGameplayEffect;
class UMotionWarpingComponent;
class UAttributeSet;
class UAbilitySystemComponent;

UCLASS()
class TIMEROULETTE_API AMoverCharacter : public APawn, public IAbilitySystemInterface, public IMoverInputProducerInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AMoverCharacter();
	/*
	 * CombatInterface
	 */
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	
	/*
	 * End CombatInterface
	 */
	UAttributeSet* GetAttributeSet() const {return AttributeSet;}
	USkeletalMeshComponent* GetMesh() const {return Mesh;}
	UCapsuleComponent* GetCapsuleComponent() const {return CapsuleComponent;}
	UFUNCTION(BlueprintPure, BlueprintCallable,Category = "Mover")
	UCharacterMoverComponent* GetMoverComponent() const {return CharacterMotionComponent;}

	UFUNCTION(NetMulticast, Reliable)
	virtual void MultiCastHandleDeath();
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void InitAbilityActorInfo();

	bool bDead = false;

	bool bHasProduceInputinBpFunc = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UCapsuleComponent> CapsuleComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USkeletalMeshComponent> Mesh;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<UAttributeSet> AttributeSet;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UMotionWarpingComponent> MotionWarpingComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UCharacterMoverComponent> CharacterMotionComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
	TSubclassOf<UGameplayEffect> DefaultPrimaryAttributes;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
	TSubclassOf<UGameplayEffect> DefaultSecondaryAttributes;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
	TSubclassOf<UGameplayEffect> DefaultVitalAttributes;
	

	void ApplyEffectToSelf(TSubclassOf<UGameplayEffect> GameplayEffectClass, float Level) const ;
	
	
	virtual void InitializeDefaultAttributes() const;

	void AddCharacterAbilities();

	/*
	 * Mover Interface
	 */
	// Entry point for input production. Do not override. To extend in derived character types, override OnProduceInput for native types or implement "Produce Input" blueprint event
	virtual void ProduceInput_Implementation(int32 SimTimeMs, FMoverInputCmdContext& InputCmdResult) override;
	// Override this function in native class to author input for the next simulation frame. Consider also calling Super method.
	virtual void OnProduceInput(float DeltaMs, FMoverInputCmdContext& OutInputCmd);

	UPROPERTY(EditAnywhere, Category = "Movement")
	bool bOrientRotationToMovement = true;

	UPROPERTY(EditAnywhere, Category = "Movement")
	bool bMaintainLastInputOrientation = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
	bool bUseBaseRelativeMovement = true;

	FVector LastAffirmativeMoveInput = FVector::ZeroVector;	// Movement input (intent or velocity) the last time we had one that wasn't zero

	FVector CachedMoveInputIntent = FVector::ZeroVector;
	FVector CachedMoveInputVelocity = FVector::ZeroVector;

	FRotator CachedTurnInput = FRotator::ZeroRotator;
	FRotator CachedLookInput = FRotator::ZeroRotator;

	bool bIsJumpJustPressed = false;
	bool bIsJumpPressed = false;
	bool bIsFlyingActive = false;
	bool bShouldToggleFlying = false;

private:
	UPROPERTY(EditAnywhere, Category = "Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartupAbilities;
};
