// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraActor.h"
#include "JuggernautCameraActor.generated.h"

class APawn;

/**
 *
 */
UCLASS()
class PROJECT_JUGGERNAUT_API AJuggernautCameraActor : public ACameraActor
{
	GENERATED_BODY()

public:
	AJuggernautCameraActor();

	virtual void Tick(float DeltaTime) override;

	void SetTargets(APawn* Target1, APawn* Target2);

protected:
	UPROPERTY()
	TWeakObjectPtr<APawn> Player1;

	UPROPERTY()
	TWeakObjectPtr<APawn> Player2;

	UPROPERTY(EditAnywhere, Category = "Camera Settings")
	float MinCameraDistance;

	UPROPERTY(EditAnywhere, Category = "Camera Settings")
	float MaxCameraDistance;

	UPROPERTY(EditAnywhere, Category = "Camera Settings")
	float CameraHeightOffset;

	UPROPERTY(EditAnywhere, Category = "Camera Settings")
	float CameraLagSpeed;
};
