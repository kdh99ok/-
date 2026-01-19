// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "JuggernautStandBase.generated.h"

class AJuggernautCharacterBase;

UCLASS()
class PROJECT_JUGGERNAUT_API AJuggernautStandBase : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AJuggernautStandBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stand")
	AJuggernautCharacterBase* OwnerCharacter;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual void Summon(AJuggernautCharacterBase* NewOwner);
	virtual void Dismiss();

	virtual void LightAttack();
	virtual void HeavyAttack();
	virtual void SpecialAttack();

};
