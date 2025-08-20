// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/ActorComponent.h"
#include "InputBufferComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TIMEROULETTE_API UInputBufferComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UInputBufferComponent();

	UFUNCTION(BlueprintPure, Category = "Input")
	FGameplayTag GetBufferedInputTag() const;

	UFUNCTION(BlueprintCallable, Category = "Input")
	bool ConsumeBufferedInputTag(FGameplayTag& OutInputTag);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void BufferInput(const FGameplayTag& InputTag);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void ClearBuffer();
	
protected:

	UPROPERTY(BlueprintReadWrite, Category = "Input")
	FGameplayTag BufferedInputTag;

		
};
