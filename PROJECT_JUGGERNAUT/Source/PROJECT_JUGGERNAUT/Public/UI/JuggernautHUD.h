// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "JuggernautHUD.generated.h"

class UJuggernautMainWidget;

/**
 *
 */
UCLASS()
class PROJECT_JUGGERNAUT_API AJuggernautHUD : public AHUD
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UJuggernautMainWidget> MainWidgetClass;

	UPROPERTY()
	UJuggernautMainWidget* MainWidget;
};
