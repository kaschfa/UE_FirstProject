// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "UI/WidgetController/TimeWidgetController.h"
#include "OverlayWidgetController.generated.h"

class UInputMappingContext;
struct FTimeAbilityInfo;
class UTimeAbilitySystemComponent;
class UAbilityInfo;

USTRUCT(BlueprintType)
struct FUIWidgetRow : public FTableRowBase
{
	GENERATED_BODY()


	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag MessageTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FText Message;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<class UTimeUserWidget> MessageWidget;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UTexture2D* Image = nullptr;
};

USTRUCT(BlueprintType)
struct FUIInputMappingContextInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UInputMappingContext> UIInputContext = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bPauseGame = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bShowCursor = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Priority = 100;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UTimeUserWidget> WidgetToFocus = nullptr;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAttributeChangedSignature, float, NewHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FMessageWidgetRowSignature, FUIWidgetRow, Row);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAbilityInfoSignature, const FTimeAbilityInfo&, Info);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FMainMenuSignature);

class UTimeUserWidget;

struct FOnAttributeChangeData;

/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class TIMEROULETTE_API UOverlayWidgetController : public UTimeWidgetController
{
	GENERATED_BODY()
	
public:
	virtual void BroadcastInitialValues() override;	
	virtual void BindCallbacksToDependencies() override;

	UFUNCTION(BlueprintCallable, Category = "UI|Input")
	void SetActiveUIInputContext(const FUIInputMappingContextInfo& Context);
	UFUNCTION(BlueprintCallable, Category = "UI|Input")
	bool EnableActiveUIInputContext();
	UFUNCTION(BlueprintCallable, Category = "UI|Input")
	bool DisableActiveUIInputContext();

	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnAttributeChangedSignature OnHealthChanged;
	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnAttributeChangedSignature OnMaxHealthChanged;
	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnAttributeChangedSignature OnManaChanged;
	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnAttributeChangedSignature OnMaxManaChanged;
	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnAttributeChangedSignature OnStaminaChanged;
	UPROPERTY(BlueprintAssignable, Category = "GAS|Attributes")
	FOnAttributeChangedSignature OnMaxStaminaChanged;
	UPROPERTY(BlueprintAssignable, Category = "GAS|Messages")
	FMessageWidgetRowSignature MessageWidgetRowDelegate;
	UPROPERTY(BlueprintAssignable, Category = "GAS|Messages")
	FAbilityInfoSignature AbilityInfoDelegate;
	UPROPERTY(BlueprintAssignable, Category = "UI|Messages")
	FMainMenuSignature MainMenuDelegate;

	UPROPERTY(BlueprintReadWrite, Category = "UI|Widgets")
	bool bMenuOpen;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FUIInputMappingContextInfo ActiveUIInputContext;
	UPROPERTY(BlueprintReadOnly, Category = "UI|Widgets")
	bool bUIContextActive = false;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Widget Data")
	TObjectPtr<UDataTable> MessageWidgetDataTable;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Widget Data")
	TObjectPtr<UAbilityInfo> AbilityInfo;

	template<typename T>
	T* GetDataTableRowByTag(UDataTable* DataTable, const FGameplayTag& Tag);

	void OnInitializeStartupAbilities(UTimeAbilitySystemComponent* TimeAbilitySystemComponent);

};

template<typename T>
T* UOverlayWidgetController::GetDataTableRowByTag(UDataTable* DataTable, const FGameplayTag& Tag)
{
	return DataTable->FindRow<T>(Tag.GetTagName(), TEXT(""));
	
}

