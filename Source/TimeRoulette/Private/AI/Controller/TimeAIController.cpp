// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/Controller/TimeAIController.h"

#include "TimeGameplayTags.h"
#include "Components/StateTreeAIComponent.h"
#include "Perception/AIPerceptionComponent.h"


ATimeAIController::ATimeAIController()
{
	StateTreeAiComponent = CreateDefaultSubobject<UStateTreeAIComponent>("StateTreeAiComponent");
	AIPerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>("AIPerceptionComponent");
	BindCallbacksToDependencies();
}

void ATimeAIController::UpdateActiveTarget()
{
	float ActiveTargetStimulusStrength = 0.f;
	if (ActiveTarget)
	{
		ActiveTargetStimulusStrength = PerceivedActors[ActiveTarget].Strength;
	}
	if (PerceivedActors.Num() > 0)
	{
		for (const TTuple<TObjectPtr<AActor>, FAIStimulus> ActorStimulus : PerceivedActors)
		{
			if (ActorStimulus.Value.Strength > ActiveTargetStimulusStrength)
			{
				ActiveTarget = ActorStimulus.Key;
				StateTreeAiComponent->SendStateTreeEvent(FTimeGameplayTags::Get().AI_Perception_Update_Target_Received, FConstStructView::Make(FStateTreeTargetData(ActiveTarget, ActorStimulus.Value.StimulusLocation, ActorStimulus.Value.WasSuccessfullySensed())));
			}
		}
	}
}

void ATimeAIController::BindCallbacksToDependencies()
{
	AIPerceptionComponent->OnTargetPerceptionUpdated.AddDynamic(this, &ATimeAIController::OnPerceptionUpdate);
}

void ATimeAIController::OnPerceptionUpdate(AActor* Actor,const FAIStimulus Stimulus)
{
	if (!Stimulus.WasSuccessfullySensed())
	{
		if (Actor == ActiveTarget)
		{
			PerceivedActors.Add(Actor, Stimulus);
			StateTreeAiComponent->SendStateTreeEvent(FTimeGameplayTags::Get().AI_Perception_Update_Target_Forgotten, FConstStructView::Make(FStateTreeTargetData(Actor, Stimulus.StimulusLocation, Stimulus.WasSuccessfullySensed())));
			PerceivedActors.Remove(Actor);
			ActiveTarget = nullptr;
			UpdateActiveTarget();
		}
		else
		{
			PerceivedActors.Remove(Actor);
		}
	}
	else
	{
		PerceivedActors.Add(Actor, Stimulus);
		UpdateActiveTarget();
	}
}

