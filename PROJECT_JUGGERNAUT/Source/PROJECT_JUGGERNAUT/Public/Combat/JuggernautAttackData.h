// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "JuggernautAttackData.generated.h"

class UAnimMontage;

/**
 *
 */
UCLASS(BlueprintType)
class PROJECT_JUGGERNAUT_API UJuggernautAttackData : public UDataAsset
{
	GENERATED_BODY()

public:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attack")
    float Damage;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attack")
    float HitStunDuration;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attack")
    float BlockStunDuration;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attack")
    FVector KnockbackVector;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation")
    UAnimMontage* AttackMontage;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "VFX")
    UParticleSystem* HitVFX;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SFX")
    USoundBase* HitSFX;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Feedback")
    float HitStopDuration;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Feedback")
    TSubclassOf<class UCameraShakeBase> ScreenShakeEffect;
};
