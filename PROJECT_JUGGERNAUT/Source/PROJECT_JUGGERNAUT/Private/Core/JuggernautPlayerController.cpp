// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/JuggernautPlayerController.h"
#include "Characters/JuggernautCharacterBase.h"

void AJuggernautPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	InputComponent->BindAxis("MoveForward", this, &AJuggernautPlayerController::MoveForward);
	InputComponent->BindAxis("MoveRight", this, &AJuggernautPlayerController::MoveRight);

	InputComponent->BindAction("Jump", IE_Pressed, this, &AJuggernautPlayerController::Jump);
	InputComponent->BindAction("Jump", IE_Released, this, &AJuggernautPlayerController::StopJumping);
	InputComponent->BindAction("Dash", IE_Pressed, this, &AJuggernautPlayerController::Dash);
	InputComponent->BindAction("Guard", IE_Pressed, this, &AJuggernautPlayerController::Guard);
	InputComponent->BindAction("Guard", IE_Released, this, &AJuggernautPlayerController::StopGuarding);

	InputComponent->BindAction("LightAttack", IE_Pressed, this, &AJuggernautPlayerController::HandleLightAttack);
	InputComponent->BindAction("HeavyAttack", IE_Pressed, this, &AJuggernautPlayerController::HandleHeavyAttack);
	InputComponent->BindAction("SpecialAttack", IE_Pressed, this, &AJuggernautPlayerController::HandleSpecialAttack);
	InputComponent->BindAction("SummonStand", IE_Pressed, this, &AJuggernautPlayerController::HandleSummonStand);
	InputComponent->BindAction("UltimateAttack", IE_Pressed, this, &AJuggernautPlayerController::HandleUltimateAttack);
}

void AJuggernautPlayerController::MoveForward(float Value)
{
	if (APawn* ControlledPawn = GetPawn())
	{
		ControlledPawn->AddMovementInput(ControlledPawn->GetActorForwardVector(), Value);
	}
}

void AJuggernautPlayerController::MoveRight(float Value)
{
	if (APawn* ControlledPawn = GetPawn())
	{
		ControlledPawn->AddMovementInput(ControlledPawn->GetActorRightVector(), Value);
	}
}

void AJuggernautPlayerController::Jump()
{
	if (ACharacter* ControlledCharacter = GetCharacter())
	{
		ControlledCharacter->Jump();
	}
}

void AJuggernautPlayerController::StopJumping()
{
	if (ACharacter* ControlledCharacter = GetCharacter())
	{
		ControlledCharacter->StopJumping();
	}
}

void AJuggernautPlayerController::Dash()
{
	if (AJuggernautCharacterBase* ControlledCharacter = Cast<AJuggernautCharacterBase>(GetPawn()))
	{
		ControlledCharacter->Server_Dash();
	}
}

void AJuggernautPlayerController::Guard()
{
	if (AJuggernautCharacterBase* ControlledCharacter = Cast<AJuggernautCharacterBase>(GetPawn()))
	{
		ControlledCharacter->Server_SetGuarding(true);
	}
}

void AJuggernautPlayerController::StopGuarding()
{
	if (AJuggernautCharacterBase* ControlledCharacter = Cast<AJuggernautCharacterBase>(GetPawn()))
	{
		ControlledCharacter->Server_SetGuarding(false);
	}
}

void AJuggernautPlayerController::HandleLightAttack()
{
	if (AJuggernautCharacterBase* ControlledCharacter = Cast<AJuggernautCharacterBase>(GetPawn()))
	{
		ControlledCharacter->LightAttack();
	}
}

void AJuggernautPlayerController::HandleHeavyAttack()
{
	if (AJuggernautCharacterBase* ControlledCharacter = Cast<AJuggernautCharacterBase>(GetPawn()))
	{
		ControlledCharacter->HeavyAttack();
	}
}

void AJuggernautPlayerController::HandleSpecialAttack()
{
	if (AJuggernautCharacterBase* ControlledCharacter = Cast<AJuggernautCharacterBase>(GetPawn()))
	{
		ControlledCharacter->SpecialAttack();
	}
}

void AJuggernautPlayerController::HandleSummonStand()
{
	if (AJuggernautCharacterBase* ControlledCharacter = Cast<AJuggernautCharacterBase>(GetPawn()))
	{
		ControlledCharacter->HandleSummonStand();
	}
}

void AJuggernautPlayerController::HandleUltimateAttack()
{
	if (AJuggernautCharacterBase* ControlledCharacter = Cast<AJuggernautCharacterBase>(GetPawn()))
	{
		ControlledCharacter->UltimateAttack();
	}
}
