// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/StateTree/Tasks/ProcessActorPerceptionUpdateInfo.h"

#include "AIController.h"
#include "StateTreeExecutionContext.h"
#include "Perception/AIPerceptionComponent.h"


EStateTreeRunStatus UProcessActorPerceptionUpdateInfo::EnterState(FStateTreeExecutionContext& Context,
                                                                  const FStateTreeTransitionResult& Transition)
{
	EStateTreeRunStatus ParentResult = Super::EnterState(Context, Transition);
	if (IsValid(Context.GetOwner()))
	{
		Target = ActorPerceptionInfo.Target.Get();
		StimulusStrength = ActorPerceptionInfo.Stimulus.Strength;
		StimulusLocation = ActorPerceptionInfo.Stimulus.StimulusLocation;
		SuccessfullySensed = ActorPerceptionInfo.Stimulus.WasSuccessfullySensed();
		return EStateTreeRunStatus::Running;
	}
	return EStateTreeRunStatus::Failed;
}
