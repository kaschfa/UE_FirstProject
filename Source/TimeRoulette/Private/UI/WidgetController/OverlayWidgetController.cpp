// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/OverlayWidgetController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "AbilitySystem/TimeAbilitySystemComponent.h"
#include "AbilitySystem/TimeAttributeSet.h"
#include "AbilitySystem/Data/AbilityInfo.h"
#include "Player/TimePlayerController.h"
#include "UI/Widget/TimeUserWidget.h"


void UOverlayWidgetController::BroadcastInitialValues()
{
	const UTimeAttributeSet* TimeAttributeSet = CastChecked<UTimeAttributeSet>(AttributeSet);
	OnHealthChanged.Broadcast(TimeAttributeSet->GetHealth());
	OnMaxHealthChanged.Broadcast(TimeAttributeSet->GetMaxHealth());
	OnManaChanged.Broadcast(TimeAttributeSet->GetMana());
	OnMaxManaChanged.Broadcast(TimeAttributeSet->GetMaxMana());
	OnStaminaChanged.Broadcast(TimeAttributeSet->GetStamina());
	OnMaxStaminaChanged.Broadcast(TimeAttributeSet->GetMaxStamina());
}

void UOverlayWidgetController::BindCallbacksToDependencies()
{
	const UTimeAttributeSet* TimeAttributeSet = CastChecked<UTimeAttributeSet>(AttributeSet);
	// bind callbacks
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(TimeAttributeSet->GetHealthAttribute()).AddLambda([this](const FOnAttributeChangeData& Data) {OnHealthChanged.Broadcast(Data.NewValue); });
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(TimeAttributeSet->GetMaxHealthAttribute()).AddLambda([this](const FOnAttributeChangeData& Data) {OnMaxHealthChanged.Broadcast(Data.NewValue); });
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(TimeAttributeSet->GetManaAttribute()).AddLambda([this](const FOnAttributeChangeData& Data) {OnManaChanged.Broadcast(Data.NewValue); });
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(TimeAttributeSet->GetMaxManaAttribute()).AddLambda([this](const FOnAttributeChangeData& Data) {OnMaxManaChanged.Broadcast(Data.NewValue); });
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(TimeAttributeSet->GetStaminaAttribute()).AddLambda([this](const FOnAttributeChangeData& Data) {OnStaminaChanged.Broadcast(Data.NewValue); });
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(TimeAttributeSet->GetMaxStaminaAttribute()).AddLambda([this](const FOnAttributeChangeData& Data) {OnMaxStaminaChanged.Broadcast(Data.NewValue); });

	if (UTimeAbilitySystemComponent* TimeASC = Cast<UTimeAbilitySystemComponent>(AbilitySystemComponent))
	{
		if (TimeASC->bStartupAbilitiesGiven)
		{
			OnInitializeStartupAbilities(TimeASC);
		}
		else
		{
			TimeASC->AbilitiesGivenDelegate.AddUObject(this, &UOverlayWidgetController::OnInitializeStartupAbilities);
		}
		TimeASC->EffectAssetTags.AddLambda(
		[/*Captures*/this](/*Arguments*/const FGameplayTagContainer& AssetTags) 
			{
				/*Function Body*/
				for (const FGameplayTag& Tag : AssetTags)
				{
					FGameplayTag MessageTag = FGameplayTag::RequestGameplayTag(FName("Message"));
					if (Tag.MatchesTag(MessageTag))
					{
					const FUIWidgetRow* Row = GetDataTableRowByTag<FUIWidgetRow>(MessageWidgetDataTable, Tag);
					MessageWidgetRowDelegate.Broadcast(*Row);
					}
				}
			}
		);
	}
	if (ATimePlayerController* TimePC = Cast<ATimePlayerController>(PlayerController))
	{
		TimePC->MenuDelegate.AddLambda([this](){MainMenuDelegate.Broadcast();});
	}
}

void UOverlayWidgetController::SetActiveUIInputContext(const FUIInputMappingContextInfo& Context)
{
	if (bUIContextActive) DisableActiveUIInputContext();
	ActiveUIInputContext = Context;
}

bool UOverlayWidgetController::EnableActiveUIInputContext()
{
	if (ActiveUIInputContext.UIInputContext == nullptr) return false;
	if (bUIContextActive) return true;
	if(UEnhancedInputLocalPlayerSubsystem* SubSystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
	{
		SubSystem->AddMappingContext(ActiveUIInputContext.UIInputContext, ActiveUIInputContext.Priority);
		PlayerController->SetShowMouseCursor(ActiveUIInputContext.bShowCursor);
		PlayerController->SetPause(ActiveUIInputContext.bPauseGame);
		FInputModeGameAndUI Mode;
		if (ActiveUIInputContext.WidgetToFocus)
		{
			Mode.SetWidgetToFocus(ActiveUIInputContext.WidgetToFocus->TakeWidget());
			// Optional niceties to avoid stray captures:
		}
		Mode.SetLockMouseToViewportBehavior(EMouseLockMode::LockAlways);
		Mode.SetHideCursorDuringCapture(false);
		PlayerController->SetInputMode(Mode);
		// Ensure keyboard focus (so Esc/Back works while paused)
		if (ActiveUIInputContext.WidgetToFocus) ActiveUIInputContext.WidgetToFocus->SetKeyboardFocus();
		bUIContextActive = true;
		return true;
	}
	return false;
}

bool UOverlayWidgetController::DisableActiveUIInputContext()
{
	if (ActiveUIInputContext.UIInputContext == nullptr) return false;
	if (!bUIContextActive) return true;
	if(UEnhancedInputLocalPlayerSubsystem* SubSystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
	{
		SubSystem->RemoveMappingContext(ActiveUIInputContext.UIInputContext);
		PlayerController->SetShowMouseCursor(false);
		PlayerController->SetPause(false);
		PlayerController->SetInputMode(FInputModeGameOnly());
		bUIContextActive = false;
		return true;
	}
	return false;
}

void UOverlayWidgetController::OnInitializeStartupAbilities(UTimeAbilitySystemComponent* TimeAbilitySystemComponent)
{
	//TODO Get Information about all given Abilities, look up their AbilityInfo and Broadcast it to widgets
	if (!TimeAbilitySystemComponent->bStartupAbilitiesGiven) return;

	FForEachAbility BroadcastDelegate;
	BroadcastDelegate.BindLambda([this, TimeAbilitySystemComponent](const FGameplayAbilitySpec& AbilitySpec)
	{
		//TODO Figure out Tag for spec
		/*FTimeAbilityInfo Info = AbilityInfo->FindAbilityInfoForTag(TimeAbilitySystemComponent->GetAbilityTagFromSpec(AbilitySpec));
		Info.InputTag = TimeAbilitySystemComponent->GetInputTagFromSpec(AbilitySpec);
		AbilityInfoDelegate.Broadcast(Info);*/
	});
	TimeAbilitySystemComponent->ForEachAbility(BroadcastDelegate);
}
