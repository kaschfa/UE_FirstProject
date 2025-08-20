// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/TimeBlueprintFunctionLibrary.h"

#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "GameplayEffectTypes.h"
#include "TimeAbilityTypes.h"
#include "AbilitySystem/TimeAbilitySystemComponent.h"
#include "AbilitySystem/Data/CharacterInfo.h"
#include "Characters/TimeCharacterBase.h"
#include "Characters/TimeCharacterPlayer.h"
#include "Game/TimeGameModeBase.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Player/TimePlayerState.h"
#include "UI/HUD/TimeHUD.h"
#include "UI/WidgetController/OverlayWidgetController.h"
#include "UI/WidgetController/TimeWidgetController.h"

UOverlayWidgetController* UTimeBlueprintFunctionLibrary::GetOverlayWidgetController(const UObject* WorldContextObject)
{
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(WorldContextObject, 0))
	{
		if (ATimeHUD* TimeHUD = Cast<ATimeHUD>(PC->GetHUD()))
		{
			ATimePlayerState* PS = PC->GetPlayerState<ATimePlayerState>();
			UAbilitySystemComponent* ASC = PS->GetAbilitySystemComponent();
			UAttributeSet* AS = PS->GetAttributeSet();
			const FWidgetControllerParams WidgetControllerParams (PC, PS, ASC, AS);
			return TimeHUD->GetOverlayWidgetController(WidgetControllerParams);
		}
	}
	return nullptr;
}

void UTimeBlueprintFunctionLibrary::InitializeDefaultAttributes(const UObject* WorldContextObject,
	ECharacterClass CharacterClass, float Level, UAbilitySystemComponent* ASC)
{
	const AActor* AvatarActor = ASC->GetAvatarActor();

	UCharacterInfo* CharacterClassInfo = GetCharacterInfo(WorldContextObject);
	FCharacterClassDefaultInfo ClassDefaultInfo = CharacterClassInfo->GetClassDefaultInfo(CharacterClass);
	FGameplayEffectContextHandle PrimaryAttributesContextHandle = ASC->MakeEffectContext();
	PrimaryAttributesContextHandle.AddSourceObject(AvatarActor);
	const FGameplayEffectSpecHandle PrimaryAttributesSpecHandle = ASC->MakeOutgoingSpec(ClassDefaultInfo.PrimaryAttributes, Level, PrimaryAttributesContextHandle);
	ASC->ApplyGameplayEffectSpecToSelf(*PrimaryAttributesSpecHandle.Data.Get());
	FGameplayEffectContextHandle SecondaryAttributesContextHandle = ASC->MakeEffectContext();
	SecondaryAttributesContextHandle.AddSourceObject(AvatarActor);
	const FGameplayEffectSpecHandle SecondaryAttributesSpecHandle = ASC->MakeOutgoingSpec(CharacterClassInfo->SecondaryAttributes, Level, SecondaryAttributesContextHandle);
	ASC->ApplyGameplayEffectSpecToSelf(*SecondaryAttributesSpecHandle.Data.Get());
	FGameplayEffectContextHandle VitalAttributesContextHandle = ASC->MakeEffectContext();
	VitalAttributesContextHandle.AddSourceObject(AvatarActor);
	const FGameplayEffectSpecHandle VitalAttributesSpecHandle = ASC->MakeOutgoingSpec(CharacterClassInfo->VitalAttributes, Level, VitalAttributesContextHandle);
	ASC->ApplyGameplayEffectSpecToSelf(*VitalAttributesSpecHandle.Data.Get());
}

FGameplayEffectSpecHandle UTimeBlueprintFunctionLibrary::MakeGameplayEffectSpecHandle(UAbilitySystemComponent* ASC,TSubclassOf<UGameplayEffect> GameplayeEffectClass, float Level, const UObject* SourceObject)
{
	if (!IsValid(ASC) || GameplayeEffectClass == nullptr) return FGameplayEffectSpecHandle();

	FGameplayEffectContextHandle ContextHandle = ASC->MakeEffectContext();
	if(SourceObject != nullptr) ContextHandle.AddSourceObject(SourceObject);
	return ASC->MakeOutgoingSpec(GameplayeEffectClass, Level, ContextHandle);
}

void UTimeBlueprintFunctionLibrary::GiveStartupAbilities(const UObject* WorldContextObject,
	UAbilitySystemComponent* ASC, ECharacterClass CharacterClass)
{
	UCharacterInfo* CharacterClassInfo = GetCharacterInfo(WorldContextObject);
	if (CharacterClassInfo == nullptr) return;
	for (TSubclassOf<UGameplayAbility> AbilityClass : CharacterClassInfo->CommonAbilities)
	{
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, 1);
		ASC->GiveAbility(AbilitySpec);
	}
	const FCharacterClassDefaultInfo& DefaultInfo = CharacterClassInfo->GetClassDefaultInfo(CharacterClass);
	for (TSubclassOf<UGameplayAbility> AbilityClass : DefaultInfo.ClassAbilities)
	{
		if (ICombatInterface* CombatInterface = Cast<ICombatInterface>(ASC->GetAvatarActor()))
		{
			FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, 1 /*CombatInterface->GetPlayerLevel()*/);
			ASC->GiveAbility(AbilitySpec);
		}
	}
}

UCharacterInfo* UTimeBlueprintFunctionLibrary::GetCharacterInfo(const UObject* WorldContextObject)
{
	ATimeGameModeBase* TimeGameMode = Cast<ATimeGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (TimeGameMode == nullptr) return nullptr;

	return TimeGameMode->CharacterInfo;
}

bool UTimeBlueprintFunctionLibrary::IsBlockedHit(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FTimeGameplayEffectContext* TimeEffectContext = static_cast<const FTimeGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return TimeEffectContext->IsBlockedHit();
	}
	return false;
}

bool UTimeBlueprintFunctionLibrary::IsCriticalHit(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FTimeGameplayEffectContext* TimeEffectContext = static_cast<const FTimeGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return TimeEffectContext->IsCriticalHit();
	}
	return false;
}

void UTimeBlueprintFunctionLibrary::SetIsBlockedHit(FGameplayEffectContextHandle& EffectContextHandle,
	bool bInIsBlockedHit)
{
	if (FTimeGameplayEffectContext* TimeEffectContext = static_cast<FTimeGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		TimeEffectContext->SetIsBlockedHit(bInIsBlockedHit);
	}
}

void UTimeBlueprintFunctionLibrary::SetIsCriticalHit(FGameplayEffectContextHandle& EffectContextHandle,
	bool bInIsCriticalHit)
{
	if (FTimeGameplayEffectContext* TimeEffectContext = static_cast<FTimeGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		TimeEffectContext->SetIsCriticalHit(bInIsCriticalHit);
	}
}

bool UTimeBlueprintFunctionLibrary::IsNotFriend(AActor* FirstActor, AActor* SecondActor)
{
	return true;
}

FVector UTimeBlueprintFunctionLibrary::GetCurrentCharacterAcceleration(ACharacter* Character)
{
	if (Character->IsLocallyControlled())
	{
		return Character->GetPendingMovementInputVector();
	}
	return Character->GetCharacterMovement()->GetCurrentAcceleration();
}

UTimeAbilitySystemComponent* UTimeBlueprintFunctionLibrary::GetTimeAbilitySystemComponent(ATimeCharacterBase* Character)
{
	return Cast<UTimeAbilitySystemComponent>(Character->GetAbilitySystemComponent());
}

UInputBufferComponent* UTimeBlueprintFunctionLibrary::GetInputBufferComponent(ATimeCharacterPlayer* Character)
{
	return Character->GetInputBufferComponent();
}

FName UTimeBlueprintFunctionLibrary::GetDirectionalHitReactSectionName(const AActor* Actor,const FVector& ImpactPoint)
{
	const FVector Forward = Actor->GetActorForwardVector();
	const FVector ToHit = (ImpactPoint - Actor->GetActorLocation()).GetSafeNormal();
	// Forward * ToHit = |Forward| * |ToHit| * cos(theta)
	const double CosTheta = FVector::DotProduct(Forward, ToHit);
	// Take the inverse cosine to get the angle 
	double Theta = FMath::Acos(CosTheta);
	// Convert to degrees
	Theta = FMath::RadiansToDegrees(Theta);
	// if crossproduct points down , theta should be negative
	const FVector CrossProduct = FVector::CrossProduct(Forward, ToHit);
	if (CrossProduct.Z < 0)
	{
		Theta *= -1.0;
	}

	if (Theta >= -45.f && Theta <= 45.f)
	{
		return FName("FromFront");
	}
	else if (Theta > 45.f && Theta <= 135.f)
	{
		return FName("FromRight");
	}
	else if (Theta < -45.f && Theta >= -135.f)
	{
		return FName("FromLeft");
	}
	return FName("FromBack");
}

FName UTimeBlueprintFunctionLibrary::GetDirectionalDodgeSectionName(const AActor* Actor,
	const FVector& MovementDirection)
{
	const FVector Forward = Actor->GetActorForwardVector();
	const FVector ToHit = (MovementDirection - Actor->GetActorLocation()).GetSafeNormal();
	// Forward * ToHit = |Forward| * |ToHit| * cos(theta)
	const double CosTheta = FVector::DotProduct(Forward, ToHit);
	// Take the inverse cosine to get the angle 
	double Theta = FMath::Acos(CosTheta);
	// Convert to degrees
	Theta = FMath::RadiansToDegrees(Theta);
	// if crossproduct points down , theta should be negative
	const FVector CrossProduct = FVector::CrossProduct(Forward, ToHit);
	if (CrossProduct.Z < 0)
	{
		Theta *= -1.0;
	}

	if (Theta >= -45.f && Theta <= 45.f)
	{
		return FName("Front");
	}
	else if (Theta > 45.f && Theta <= 135.f)
	{
		return FName("Right");
	}
	else if (Theta < -45.f && Theta >= -135.f)
	{
		return FName("Left");
	}
	return FName("Back");
}

const AActor* UTimeBlueprintFunctionLibrary::GetActorFromGameplayEventData(const FGameplayEventData& Data)
{
	return Data.Instigator;
}

