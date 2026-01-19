// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/JuggernautMainWidget.h"
#include "Components/ProgressBar.h"
#include "Characters/JuggernautCharacterBase.h"
#include "Kismet/GameplayStatics.h"

void UJuggernautMainWidget::NativeConstruct()
{
	Super::NativeConstruct();
	PlayerCharacter = Cast<AJuggernautCharacterBase>(GetOwningPlayerPawn());
}

void UJuggernautMainWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	UpdateBars();
}

void UJuggernautMainWidget::UpdateBars()
{
	if (PlayerCharacter)
	{
		if (HealthBar)
		{
			HealthBar->SetPercent(PlayerCharacter->GetHealthPercent());
		}
		if (StaminaBar)
		{
			StaminaBar->SetPercent(PlayerCharacter->GetStaminaPercent());
		}
		if (GaugeBar)
		{
			GaugeBar->SetPercent(PlayerCharacter->GetGaugePercent());
		}
	}
	else
	{
		// Attempt to get the player character again if it wasn't valid initially
		PlayerCharacter = Cast<AJuggernautCharacterBase>(GetOwningPlayerPawn());
	}
}
