// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PROJECT_JUGGERNAUTGameModeBase.generated.h"

class AJuggernautCameraActor;

UENUM(BlueprintType)
enum class EMatchState : uint8
{
	WaitingToStart,
	InProgress,
	RoundOver,
	MatchOver
};

UCLASS()
class PROJECT_JUGGERNAUT_API APROJECT_JUGGERNAUTGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	APROJECT_JUGGERNAUTGameModeBase();

protected:
	virtual void BeginPlay() override;
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void Logout(AController* Exiting) override;

	UPROPERTY(BlueprintReadOnly, Category = "GameMode")
	EMatchState MatchState;

	UPROPERTY(EditDefaultsOnly, Category = "GameMode")
	TSubclassOf<class AJuggernautCharacterBase> PlayerCharacterClass;

	UPROPERTY(EditDefaultsOnly, Category = "GameMode")
	TSubclassOf<AJuggernautCameraActor> CinematicCameraClass;

	UPROPERTY()
	AJuggernautCameraActor* CinematicCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GameMode")
	TArray<class APlayerController*> PlayerControllers;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameMode")
	int32 RoundsToWin;

	int32 Player1Score;
	int32 Player2Score;

	void HandleRoundStart();
	void HandleRoundEnd(AController* LoserController);
	void HandleMatchEnd();
	void SpawnPlayers();

public:
	void SetTimeDilation(float Dilation, float Duration, AActor* ExcludedActor = nullptr);
	void ResetTimeDilation();
	void HandleHitStop(float Duration);
};
