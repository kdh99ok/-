// Fill out your copyright notice in the Description page of Project Settings.

#include "Core/JuggernautCameraActor.h"
#include "Camera/CameraComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Pawn.h"

AJuggernautCameraActor::AJuggernautCameraActor()
{
	PrimaryActorTick.bCanEverTick = true;
	MinCameraDistance = 800.0f;
	MaxCameraDistance = 2000.0f;
	CameraHeightOffset = 150.0f;
	CameraLagSpeed = 5.0f;
}

void AJuggernautCameraActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (Player1.IsValid() && Player2.IsValid())
	{
		// Calculate the midpoint between the two players
		FVector MidPoint = (Player1->GetActorLocation() + Player2->GetActorLocation()) / 2.0f;

		// Calculate the distance between the two players
		float Distance = FVector::Dist(Player1->GetActorLocation(), Player2->GetActorLocation());

		// Clamp the distance to determine the desired camera distance
		float TargetCameraDistance = FMath::Clamp(Distance, MinCameraDistance, MaxCameraDistance);

		// Calculate the target camera location based on the midpoint and distance
		FVector TargetLocation = MidPoint - GetActorForwardVector() * TargetCameraDistance;
		TargetLocation.Z = CameraHeightOffset;

		// Smoothly interpolate the camera's position
		FVector NewLocation = FMath::VInterpTo(GetActorLocation(), TargetLocation, DeltaTime, CameraLagSpeed);
		SetActorLocation(NewLocation);

		// Optional: Adjust FOV based on distance
		// float TargetFOV = FMath::GetMappedRangeValueClamped(FVector2D(MinCameraDistance, MaxCameraDistance), FVector2D(90.0f, 110.0f), Distance);
		// GetCameraComponent()->SetFieldOfView(TargetFOV);
	}
}

void AJuggernautCameraActor::SetTargets(APawn* Target1, APawn* Target2)
{
	Player1 = Target1;
	Player2 = Target2;
}
