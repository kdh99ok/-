// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "JuggernautCombatComponent.generated.h"

class AJuggernautCharacterBase;
class UJuggernautAttackData;

UENUM(BlueprintType)
enum class EAttackType : uint8
{
	None,
	Light,
	Heavy,
	Special
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECT_JUGGERNAUT_API UJuggernautCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UJuggernautCombatComponent();

protected:
	virtual void BeginPlay() override;

	UPROPERTY()
	AJuggernautCharacterBase* OwnerCharacter;

	UPROPERTY(EditDefaultsOnly, Category = "Combat|Combos")
	UJuggernautAttackData* StartingLightAttack;

	UPROPERTY(EditDefaultsOnly, Category = "Combat|Combos")
	TMap<UJuggernautAttackData*, UJuggernautAttackData*> ComboMap;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat|State")
	UJuggernautAttackData* CurrentAttack;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat|State")
	bool bIsAttacking;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat|State")
	bool bCanContinueCombo;

	FTimerHandle ComboTimerHandle;

	UPROPERTY(EditDefaultsOnly, Category = "Combat|Hit Detection")
	float HitTraceRadius;

	UPROPERTY(EditDefaultsOnly, Category = "Combat|Hit Detection")
	float HitTraceDistance;

	TArray<AActor*> HitActors;

	void ExecuteAttack(UJuggernautAttackData* AttackData);
	void ResetCombo();

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void PerformHitDetection();

	void LightAttack();
	void HeavyAttack();
	void SpecialAttack();
};
