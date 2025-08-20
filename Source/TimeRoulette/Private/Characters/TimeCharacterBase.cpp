// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/TimeCharacterBase.h"

#include "AbilitySystemComponent.h"
#include "GameplayEffectTypes.h"
#include "MotionWarpingComponent.h"
#include "TimeGameplayTags.h"
#include "AbilitySystem/TimeAbilitySystemComponent.h"
#include "AbilitySystem/TimeBlueprintFunctionLibrary.h"
#include "Actor/Weapon/TimeWeaponBase.h"
#include "Components/CapsuleComponent.h"
#include "Components/TimeEquipmentComponent.h"
#include "Interaction/Interfaces/EquipmentInterface.h"

// Sets default values
ATimeCharacterBase::ATimeCharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	GetCapsuleComponent()->SetGenerateOverlapEvents(true);
	GetMesh()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	MotionWarpingComponent = CreateDefaultSubobject<UMotionWarpingComponent>("MotionWarping");
	EquipmentComponent = CreateDefaultSubobject<UTimeEquipmentComponent>("EquipmentComponent");

}

UAnimMontage* ATimeCharacterBase::GetHitReactMontage_Implementation()
{
	return HitReactMontage;
}

UAnimMontage* ATimeCharacterBase::GetDodgeMontage_Implementation()
{
	return DodgeMontage;
}

UAbilitySystemComponent* ATimeCharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void ATimeCharacterBase::Die()
{
	MultiCastHandleDeath();
}

bool ATimeCharacterBase::IsDead_Implementation() const
{
	return bDead;
}

AActor* ATimeCharacterBase::GetAvatar_Implementation()
{
	return ICombatInterface::GetAvatar_Implementation();
}

UTimeEquipmentComponent* ATimeCharacterBase::GetEquipmentComponent_Implementation()
{
	return EquipmentComponent;
}

UNiagaraSystem* ATimeCharacterBase::GetBloodEffect_Implementation()
{
	return BloodEffect;
}

UCapsuleComponent* ATimeCharacterBase::GetAttackHitbox_Implementation(const FName& VolumeTagName)
{
	if (EquipmentComponent->HasWeapon())
	{
		return EquipmentComponent->GetWeapon()->GetCapsuleCollision();
	}

	return Cast<UCapsuleComponent>(this->FindComponentByTag(UCapsuleComponent::StaticClass(), VolumeTagName));

}

void ATimeCharacterBase::MultiCastHandleDeath_Implementation()
{
	GetMesh()->SetSimulatePhysics(true);
	GetMesh()->SetEnableGravity(true);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	GetMesh()->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);

	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	bDead = true;
}

// Called when the game starts or when spawned
void ATimeCharacterBase::BeginPlay()
{
	Super::BeginPlay();

	EquipmentComponent->EquippedDelegate.AddUObject(this, &ATimeCharacterBase::OnEquipped);
}

void ATimeCharacterBase::InitAbilityActorInfo()
{
}


void ATimeCharacterBase::ApplyEffectToSelf(TSubclassOf<UGameplayEffect> GameplayEffectClass, float Level) const
{
	check(IsValid(GetAbilitySystemComponent()));
	check(GameplayEffectClass);
	const FGameplayEffectSpecHandle SpecHandle = UTimeBlueprintFunctionLibrary::MakeGameplayEffectSpecHandle(GetAbilitySystemComponent(), GameplayEffectClass, Level, this);
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), GetAbilitySystemComponent());
}

void ATimeCharacterBase::InitializeDefaultAttributes() const
{
	ApplyEffectToSelf(DefaultPrimaryAttributes, 1);
	ApplyEffectToSelf(DefaultSecondaryAttributes, 1);
	ApplyEffectToSelf(DefaultVitalAttributes, 1);
	if (IsValid(VitalRegenEffect)) ApplyEffectToSelf(VitalRegenEffect, 1);
}

void ATimeCharacterBase::AddCharacterAbilities()
{
	UTimeAbilitySystemComponent* TimeASC = CastChecked<UTimeAbilitySystemComponent>(AbilitySystemComponent);
	if (!HasAuthority()) return;

	TimeASC->AddCharacterAbilities(StartupAbilities);
}

void ATimeCharacterBase::OnEquipped(const FEquipmentProperties& Properties)
{
	if (!Properties.EquipmentStartEffects.IsEmpty())
	{
		for (TSubclassOf<UGameplayEffect> GameplayEffectClass : Properties.EquipmentStartEffects)
		{
			ApplyEffectToSelf(GameplayEffectClass, 1);
		}
	}
	if (!Properties.EquipmentAbilities.IsEmpty())
	{
		UTimeAbilitySystemComponent* TimeASC = CastChecked<UTimeAbilitySystemComponent>(AbilitySystemComponent);
		TimeASC->AddCharacterAbilities(Properties.EquipmentAbilities);
	}
}


