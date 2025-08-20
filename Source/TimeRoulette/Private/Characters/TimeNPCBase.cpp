// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/TimeNPCBase.h"

#include "TimeGameplayTags.h"
#include "AbilitySystem/TimeAbilitySystemComponent.h"
#include "AbilitySystem/TimeAttributeSet.h"
#include "AbilitySystem/TimeBlueprintFunctionLibrary.h"
#include "AI/Controller/TimeAIController.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UI/Widget/TimeUserWidget.h"

ATimeNPCBase::ATimeNPCBase()
{
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility, ECR_Block);

	AbilitySystemComponent = CreateDefaultSubobject<UTimeAbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	GetCharacterMovement()->bUseControllerDesiredRotation = true;

	AttributeSet = CreateDefaultSubobject<UTimeAttributeSet>("AttributeSet");

	HealthBarWidget = CreateDefaultSubobject<UWidgetComponent>("HealthBar");
	HealthBarWidget->SetupAttachment(GetRootComponent());
}

void ATimeNPCBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	TimeAIController = Cast<ATimeAIController>(NewController);
}

void ATimeNPCBase::BroadcastInitialValues()
{
	const UTimeAttributeSet* TimeAttributeSet = CastChecked<UTimeAttributeSet>(AttributeSet);
	OnHealthChanged.Broadcast(TimeAttributeSet->GetHealth());
	OnMaxHealthChanged.Broadcast(TimeAttributeSet->GetMaxHealth());
}

void ATimeNPCBase::BindCallbacksToDependencies()
{
	const UTimeAttributeSet* TimeAttributeSet = CastChecked<UTimeAttributeSet>(AttributeSet);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(TimeAttributeSet->GetHealthAttribute()).AddLambda([this](const FOnAttributeChangeData& Data) {OnHealthChanged.Broadcast(Data.NewValue); });
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(TimeAttributeSet->GetMaxHealthAttribute()).AddLambda([this](const FOnAttributeChangeData& Data) {OnMaxHealthChanged.Broadcast(Data.NewValue); });
	AbilitySystemComponent->RegisterGameplayTagEvent(FTimeGameplayTags::Get().Effects_HitReact, EGameplayTagEventType::NewOrRemoved).AddUObject(
		this,
		&ATimeNPCBase::HitReactTagChanged
	);
}

void ATimeNPCBase::Die()
{
	SetLifeSpan(LifeSpan);
	Super::Die();
}

void ATimeNPCBase::HitReactTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	bHitReacting = NewCount > 0;
	GetCharacterMovement()->MaxWalkSpeed = bHitReacting ? 0.f : BaseWalkSpeed;
}

void ATimeNPCBase::BeginPlay()
{
	Super::BeginPlay();
	GetCharacterMovement()->MaxWalkSpeed = BaseWalkSpeed;
	InitAbilityActorInfo();
	InitOverHeadUI();
	if (HasAuthority())
	{
		UTimeBlueprintFunctionLibrary::GiveStartupAbilities(this, AbilitySystemComponent, CharacterClass);
	}
}

void ATimeNPCBase::InitAbilityActorInfo()
{
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
	Cast<UTimeAbilitySystemComponent>(AbilitySystemComponent)->AbilityActorInfoSet();

	if (HasAuthority())
	{
		InitializeDefaultAttributes();
	}
}

void ATimeNPCBase::InitOverHeadUI()
{
	UTimeUserWidget* TimeWidget = Cast<UTimeUserWidget>(HealthBarWidget->GetWidget());
	TimeWidget->SetWidgetController(this);
	BroadcastInitialValues();
	BindCallbacksToDependencies();
}

void ATimeNPCBase::InitializeDefaultAttributes() const
{
	UTimeBlueprintFunctionLibrary::InitializeDefaultAttributes(this, CharacterClass, Level, AbilitySystemComponent);
}
