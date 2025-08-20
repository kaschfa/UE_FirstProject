// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectTypes.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "TimeBlueprintFunctionLibrary.generated.h"

class UInputBufferComponent;
class ATimeCharacterPlayer;
struct FGameplayEventData;
enum class ECharacterClass : uint8;
class UTimeEquipmentComponent;
class ATimeCharacterBase;
class UTimeAbilitySystemComponent;
class UAbilitySystemComponent;
class UGameplayEffect;
/**
 * 
 */
UCLASS()
class TIMEROULETTE_API UTimeBlueprintFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "AuraAbilitySystemLibrary|WidgetController")
	static UOverlayWidgetController* GetOverlayWidgetController(const UObject* WorldContextObject);
	//UFUNCTION(BlueprintPure, Category = "AuraAbilitySystemLibrary|WidgetController")
	//static UAttributeMenuWidgetController* GetAttributeMenuWidgetController(const UObject* WorldContextObject);
	UFUNCTION(BlueprintCallable, Category = "AuraAbilitySystemLibrary|CharacterClassDefaults")
	static void InitializeDefaultAttributes(const UObject* WorldContextObject, ECharacterClass CharacterClass, float Level, UAbilitySystemComponent* ASC);
	UFUNCTION(BlueprintCallable, Category = "AuraAbilitySystemLibrary|GAS|Abilities")
	static FGameplayEffectSpecHandle MakeGameplayEffectSpecHandle(UAbilitySystemComponent* ASC, TSubclassOf<UGameplayEffect> GameplayeEffectClass, float Level = 1, const UObject* SourceObject = nullptr);
	UFUNCTION(BlueprintCallable, Category = "AuraAbilitySystemLibrary|CharacterClassDefaults")
	static void GiveStartupAbilities(const UObject* WorldContextObject, UAbilitySystemComponent* ASC, ECharacterClass CharacterClass);
	UFUNCTION(BlueprintCallable, Category = "AuraAbilitySystemLibrary|CharacterClassDefaults")
	static UCharacterInfo* GetCharacterInfo(const UObject* WorldContextObject);
	UFUNCTION(BlueprintPure, Category = "AuraAbilitySystemLibrary|GameplayEffects")
	static bool IsBlockedHit (const FGameplayEffectContextHandle& EffectContextHandle);
	UFUNCTION(BlueprintPure, Category = "AuraAbilitySystemLibrary|GameplayEffects")
	static bool IsCriticalHit (const FGameplayEffectContextHandle& EffectContextHandle);
	UFUNCTION(BlueprintCallable, Category = "AuraAbilitySystemLibrary|GameplayEffects")
	static void SetIsBlockedHit(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, bool bInIsBlockedHit);
	UFUNCTION(BlueprintCallable, Category = "AuraAbilitySystemLibrary|GameplayEffects")
	static void SetIsCriticalHit(UPARAM(ref) FGameplayEffectContextHandle& EffectContextHandle, bool bInIsCriticalHit);
	//UFUNCTION(BlueprintCallable, Category = "AuraAbilitySystemLibrary|GameplayMechanics")
	//static void GetLifePlayersWithinRadius(const UObject* WorldContextObject, TArray<AActor*>& OutOverlappingActors, const TArray<AActor*>& ActorsToIgnore, float Radius, const FVector& SphereOrigin);
	UFUNCTION(BlueprintPure, Category = "AuraAbilitySystemLibrary|GameplayMechanics")
	static bool IsNotFriend(AActor* FirstActor, AActor* SecondActor);

	UFUNCTION(BlueprintCallable, Category = "TimeBlueprintLibrary|Movement")
	static FVector GetCurrentCharacterAcceleration(ACharacter* Character);

	UFUNCTION(BlueprintCallable, Category = "TimeBlueprintLibrary|GAS|Abilities")
	static UTimeAbilitySystemComponent* GetTimeAbilitySystemComponent(ATimeCharacterBase* Character);

	UFUNCTION(BlueprintCallable, Category = "TimeBlueprintLibrary|GAS|Abilities")
	static UInputBufferComponent* GetInputBufferComponent(ATimeCharacterPlayer* Character);

	UFUNCTION(BlueprintPure, Category = "TimeBlueprintLibrary|GAS|Abilities")
	static FName GetDirectionalHitReactSectionName(const AActor* Actor, const FVector& ImpactPoint);

	UFUNCTION(BlueprintPure, Category = "TimeBlueprintLibrary|GAS|Abilities")
	static FName GetDirectionalDodgeSectionName(const AActor* Actor, const FVector& MovementDirection);

	UFUNCTION(BlueprintPure, Category = "TimeBlueprintLibrary|GAS|Abilities")
	static const AActor* GetActorFromGameplayEventData(const FGameplayEventData& Data);
	
};
