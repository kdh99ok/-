// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/JuggernautHUD.h"
#include "UI/JuggernautMainWidget.h"
#include "Blueprint/UserWidget.h"

void AJuggernautHUD::BeginPlay()
{
	Super::BeginPlay();

	if (MainWidgetClass)
	{
		MainWidget = CreateWidget<UJuggernautMainWidget>(GetOwningPlayerController(), MainWidgetClass);
		if (MainWidget)
		{
			MainWidget->AddToViewport();
		}
	}
}
