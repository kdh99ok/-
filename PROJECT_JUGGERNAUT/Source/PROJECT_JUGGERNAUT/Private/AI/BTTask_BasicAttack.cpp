// Fill out your copyright notice in a Description page of Project Settings.

#include "AI/BTTask_BasicAttack.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Characters/JuggernautCharacterBase.h"

UBTTask_BasicAttack::UBTTask_BasicAttack()
{
	NodeName = "Perform Basic Attack";
}

EBTNodeResult::Type UBTTask_BasicAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController)
	{
		return EBTNodeResult::Failed;
	}

	AJuggernautCharacterBase* ControlledCharacter = Cast<AJuggernautCharacterBase>(AIController->GetPawn());
	if (!ControlledCharacter)
	{
		return EBTNodeResult::Failed;
	}

	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	if (!BlackboardComp)
	{
		return EBTNodeResult::Failed;
	}

	AActor* TargetActor = Cast<AActor>(BlackboardComp->GetValueAsObject(TargetActorKey.SelectedKeyName));
	if (!TargetActor)
	{
		return EBTNodeResult::Failed;
	}

	// Make the character face the target before attacking
	FVector DirectionToTarget = (TargetActor->GetActorLocation() - ControlledCharacter->GetActorLocation()).GetSafeNormal();
	ControlledCharacter->SetActorRotation(DirectionToTarget.Rotation());

	// Perform a light attack
	ControlledCharacter->LightAttack();

	return EBTNodeResult::Succeeded;
}
