// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "JuggernautPlayerController.generated.h"

/**
 *
 */
UCLASS()
class PROJECT_JUGGERNAUT_API AJuggernautPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void SetupInputComponent() override;

	void MoveForward(float Value);
	void MoveRight(float Value);
	void Jump();
	void StopJumping();
	void Dash();
	void Guard();
	void StopGuarding();

	void HandleLightAttack();
	void HandleHeavyAttack();
	void HandleSpecialAttack();
	void HandleSummonStand();
	void HandleUltimateAttack();
};
