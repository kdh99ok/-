// Copyright Epic Games, Inc. All Rights Reserved.

#include "Core/PROJECT_JUGGERNAUTGameModeBase.h"
#include "Characters/JuggernautCharacterBase.h"
#include "Core/JuggernautPlayerController.h"
#include "Core/JuggernautCameraActor.h"
#include "UI/JuggernautHUD.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerStart.h"

APROJECT_JUGGERNAUTGameModeBase::APROJECT_JUGGERNAUTGameModeBase()
{
	PrimaryActorTick.bCanEverTick = true; // Needed for time dilation reset
	DefaultPawnClass = AJuggernautCharacterBase::StaticClass();
	PlayerControllerClass = AJuggernautPlayerController::StaticClass();
	HUDClass = AJuggernautHUD::StaticClass();

	RoundsToWin = 2;
	Player1Score = 0;
	Player2Score = 0;
	MatchState = EMatchState::WaitingToStart;
}

void APROJECT_JUGGERNAUTGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	// Wait for players to join
}

void APROJECT_JUGGERNAUTGameModeBase::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	PlayerControllers.Add(NewPlayer);

	if (PlayerControllers.Num() >= 2)
	{
		HandleRoundStart();
	}
}

void APROJECT_JUGGERNAUTGameModeBase::Logout(AController* Exiting)
{
	Super::Logout(Exiting);
	PlayerControllers.Remove(Cast<APlayerController>(Exiting));
}

void APROJECT_JUGGERNAUTGameModeBase::HandleRoundStart()
{
	MatchState = EMatchState::InProgress;
	SpawnPlayers();

	// Setup cinematic camera
	if (CinematicCameraClass)
	{
		if(CinematicCamera)
		{
			CinematicCamera->Destroy();
		}
		CinematicCamera = GetWorld()->SpawnActor<AJuggernautCameraActor>(CinematicCameraClass, FVector::ZeroVector, FRotator::ZeroRotator);
		if (CinematicCamera && PlayerControllers.Num() == 2)
		{
			CinematicCamera->SetTargets(PlayerControllers[0]->GetPawn(), PlayerControllers[1]->GetPawn());
			for (APlayerController* PC : PlayerControllers)
			{
				PC->SetViewTargetWithBlend(CinematicCamera, 0.5f);
			}
		}
	}
	// TODO: Start countdown, enable input
}

void APROJECT_JUGGERNAUTGameModeBase::HandleRoundEnd(AController* LoserController)
{
	MatchState = EMatchState::RoundOver;

	if (LoserController == PlayerControllers[0])
	{
		Player2Score++;
	}
	else
	{
		Player1Score++;
	}

	if (Player1Score >= RoundsToWin || Player2Score >= RoundsToWin)
	{
		HandleMatchEnd();
	}
	else
	{
		FTimerHandle TimerHandle;
		GetWorldTimerManager().SetTimer(TimerHandle, this, &APROJECT_JUGGERNAUTGameModeBase::HandleRoundStart, 3.0f, false);
	}
}

void APROJECT_JUGGERNAUTGameModeBase::HandleMatchEnd()
{
	MatchState = EMatchState::MatchOver;
	// TODO: Display winner, offer rematch
}

void APROJECT_JUGGERNAUTGameModeBase::SpawnPlayers()
{
	TArray<AActor*> PlayerStarts;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlayerStart::StaticClass(), PlayerStarts);

	for (int32 i = 0; i < PlayerControllers.Num(); ++i)
	{
		if (PlayerStarts.Num() > i)
		{
			FVector SpawnLocation = PlayerStarts[i]->GetActorLocation();
			FRotator SpawnRotation = PlayerStarts[i]->GetActorRotation();

			AJuggernautCharacterBase* NewCharacter = GetWorld()->SpawnActor<AJuggernautCharacterBase>(PlayerCharacterClass, SpawnLocation, SpawnRotation);
			PlayerControllers[i]->Possess(NewCharacter);
		}
	}
}

void APROJECT_JUGGERNAUTGameModeBase::HandleHitStop(float Duration)
{
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 0.05f);
	FTimerHandle TimerHandle;
	GetWorldTimerManager().SetTimer(TimerHandle, this, &APROJECT_JUGGERNAUTGameModeBase::ResetTimeDilation, Duration, false);
}

void APROJECT_JUGGERNAUTGameModeBase::SetTimeDilation(float Dilation, float Duration, AActor* ExcludedActor)
{
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), Dilation);

	if (ExcludedActor)
	{
		ExcludedActor->CustomTimeDilation = 1.0f / Dilation;
	}

	if (Duration > 0)
	{
		FTimerHandle TimerHandle;
		GetWorldTimerManager().SetTimer(TimerHandle, this, &APROJECT_JUGGERNAUTGameModeBase::ResetTimeDilation, Duration, false);
	}
}

void APROJECT_JUGGERNAUTGameModeBase::ResetTimeDilation()
{
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.0f);
	// Reset CustomTimeDilation for all actors that might have had it changed
	for (TActorIterator<AActor> It(GetWorld()); It; ++It)
	{
		AActor* Actor = *It;
		if (Actor)
		{
			Actor->CustomTimeDilation = 1.0f;
		}
	}
}
