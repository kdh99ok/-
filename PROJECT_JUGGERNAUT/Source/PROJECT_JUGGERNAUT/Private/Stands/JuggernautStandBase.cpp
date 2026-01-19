// Fill out your copyright notice in the Description page of Project Settings.


#include "Stands/JuggernautStandBase.h"
#include "Characters/JuggernautCharacterBase.h"

// Sets default values
AJuggernautStandBase::AJuggernautStandBase()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
}

// Called when the game starts or when spawned
void AJuggernautStandBase::BeginPlay()
{
	Super::BeginPlay();

}

// Called every frame
void AJuggernautStandBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AJuggernautStandBase::Summon(AJuggernautCharacterBase* NewOwner)
{
	OwnerCharacter = NewOwner;
	// Attach to owner, set visibility, etc.
}

void AJuggernautStandBase::Dismiss()
{
	// Detach from owner, hide, etc.
	OwnerCharacter = nullptr;
}

void AJuggernautStandBase::LightAttack()
{
	// Stand's light attack logic
}

void AJuggernautStandBase::HeavyAttack()
{
	// Stand's heavy attack logic
}

void AJuggernautStandBase::SpecialAttack()
{
	// Stand's special attack logic
}
