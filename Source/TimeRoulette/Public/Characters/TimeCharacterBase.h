// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "Interaction/Interfaces/CombatInterface.h"
#include "TimeCharacterBase.generated.h"

struct FEquipmentProperties;
class UTimeEquipmentComponent;
class UNiagaraSystem;
class UTimeCharacterMovementComponent;
class UGameplayAbility;
class UGameplayEffect;
class UMotionWarpingComponent;
class UAttributeSet;
class UAbilitySystemComponent;

UCLASS()
class TIMEROULETTE_API ATimeCharacterBase : public ACharacter, public IAbilitySystemInterface, public ICombatInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ATimeCharacterBase();
	/*
	 * CombatInterface
	 */
	virtual UAnimMontage* GetHitReactMontage_Implementation() override;
	virtual UAnimMontage* GetDodgeMontage_Implementation() override;
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual void Die() override;
	virtual bool IsDead_Implementation() const override;
	virtual AActor* GetAvatar_Implementation() override;
	virtual UTimeEquipmentComponent* GetEquipmentComponent_Implementation() override;
	virtual UNiagaraSystem* GetBloodEffect_Implementation() override;
	virtual UCapsuleComponent* GetAttackHitbox_Implementation(const FName& VolumeTagName) override;
	/*
	 * End CombatInterface
	 */
	UAttributeSet* GetAttributeSet() const {return AttributeSet;}

	UFUNCTION(NetMulticast, Reliable)
	virtual void MultiCastHandleDeath();
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void InitAbilityActorInfo();

	bool bDead = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	TObjectPtr<UAttributeSet> AttributeSet;
	
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UMotionWarpingComponent> MotionWarpingComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Combat")
	TObjectPtr<UTimeEquipmentComponent> EquipmentComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
	TSubclassOf<UGameplayEffect> DefaultPrimaryAttributes;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
	TSubclassOf<UGameplayEffect> DefaultSecondaryAttributes;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
	TSubclassOf<UGameplayEffect> DefaultVitalAttributes;
	

	void ApplyEffectToSelf(TSubclassOf<UGameplayEffect> GameplayEffectClass, float Level) const ;
	
	
	virtual void InitializeDefaultAttributes() const;

	void AddCharacterAbilities();

	UFUNCTION()
	void OnEquipped(const FEquipmentProperties& Properties);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	UNiagaraSystem* BloodEffect;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	USoundBase* DeathSound;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GAS|Attributes")
	TSubclassOf<UGameplayEffect> VitalRegenEffect;

	FTimerHandle ComboTimer;

private:
	UPROPERTY(EditAnywhere, Category = "Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartupAbilities;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	TObjectPtr<UAnimMontage> HitReactMontage;
	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	TObjectPtr<UAnimMontage> DodgeMontage;
};


