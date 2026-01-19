// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "JuggernautMainWidget.generated.h"

class UProgressBar;
class AJuggernautCharacterBase;

/**
 *
 */
UCLASS()
class PROJECT_JUGGERNAUT_API UJuggernautMainWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	UProgressBar* HealthBar;

	UPROPERTY(meta = (BindWidget))
	UProgressBar* StaminaBar;

	UPROPERTY(meta = (BindWidget))
	UProgressBar* GaugeBar;

	UPROPERTY()
	AJuggernautCharacterBase* PlayerCharacter;

	void UpdateBars();
};
