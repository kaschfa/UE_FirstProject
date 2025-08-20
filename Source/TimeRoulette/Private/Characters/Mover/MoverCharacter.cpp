// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/Mover/MoverCharacter.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystem/TimeAbilitySystemComponent.h"
#include "AbilitySystem/TimeBlueprintFunctionLibrary.h"
#include "Components/CapsuleComponent.h"
#include "DefaultMovementSet/CharacterMoverComponent.h"

// Sets default values
AMoverCharacter::AMoverCharacter()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	SetReplicatingMovement(false);	// disable Actor-level movement replication, since our Mover component will handle it

	auto IsImplementedInBlueprint = [](const UFunction* Func) -> bool
	{
		return Func && ensure(Func->GetOuter())
			&& Func->GetOuter()->IsA(UBlueprintGeneratedClass::StaticClass());
	};

	static FName ProduceInputBPFuncName = FName(TEXT("OnProduceInputInBlueprint"));
	UFunction* ProduceInputFunction = GetClass()->FindFunctionByName(ProduceInputBPFuncName);
	bHasProduceInputinBpFunc = IsImplementedInBlueprint(ProduceInputFunction);
	
	CapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComponent"));
	CapsuleComponent->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	CapsuleComponent->SetGenerateOverlapEvents(true);
	SetRootComponent(CapsuleComponent);
	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(GetRootComponent());
	GetMesh()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	CharacterMotionComponent = CreateDefaultSubobject<UCharacterMoverComponent>("MoverComponent");
}

UAbilitySystemComponent* AMoverCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AMoverCharacter::MultiCastHandleDeath_Implementation()
{
	GetMesh()->SetSimulatePhysics(true);
	GetMesh()->SetEnableGravity(true);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	GetMesh()->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);

	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	bDead = true;
}

// Called when the game starts or when spawned
void AMoverCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void AMoverCharacter::InitAbilityActorInfo()
{
}

void AMoverCharacter::ApplyEffectToSelf(TSubclassOf<UGameplayEffect> GameplayEffectClass, float Level) const
{
	check(IsValid(GetAbilitySystemComponent()));
	check(GameplayEffectClass);
	const FGameplayEffectSpecHandle SpecHandle = UTimeBlueprintFunctionLibrary::MakeGameplayEffectSpecHandle(GetAbilitySystemComponent(), GameplayEffectClass, Level, this);
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), GetAbilitySystemComponent());
}

void AMoverCharacter::InitializeDefaultAttributes() const
{
	ApplyEffectToSelf(DefaultPrimaryAttributes, 1);
	ApplyEffectToSelf(DefaultSecondaryAttributes, 1);
	ApplyEffectToSelf(DefaultVitalAttributes, 1);
}

void AMoverCharacter::AddCharacterAbilities()
{
	UTimeAbilitySystemComponent* AuraASC = CastChecked<UTimeAbilitySystemComponent>(AbilitySystemComponent);
	if (!HasAuthority()) return;

	AuraASC->AddCharacterAbilities(StartupAbilities);
}

void AMoverCharacter::ProduceInput_Implementation(int32 SimTimeMs, FMoverInputCmdContext& InputCmdResult)
{
	OnProduceInput((float)SimTimeMs, InputCmdResult);
}

void AMoverCharacter::OnProduceInput(float DeltaMs, FMoverInputCmdContext& OutInputCmd)
{
}


