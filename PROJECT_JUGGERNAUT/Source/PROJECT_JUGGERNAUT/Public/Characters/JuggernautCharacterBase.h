// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "JuggernautCharacterBase.generated.h"

class UJuggernautCombatComponent;
class AJuggernautStandBase;

UCLASS()
class PROJECT_JUGGERNAUT_API AJuggernautCharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	AJuggernautCharacterBase();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UJuggernautCombatComponent* CombatComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Stand")
	TSubclassOf<AJuggernautStandBase> StandClass;

	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category = "Stand")
	AJuggernautStandBase* CurrentStand;

	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	float MaxHealth;

	UPROPERTY(ReplicatedUsing = OnRep_CurrentHealth, VisibleAnywhere, Category = "Stats")
	float CurrentHealth;

	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	float MaxStamina;

	UPROPERTY(Replicated, VisibleAnywhere, Category = "Stats")
	float CurrentStamina;

	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	float MaxGauge;

	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category = "Stats")
	float CurrentGauge;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Combat")
	bool bIsGuarding;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Stand")
	bool bIsStandSummoned;

	UPROPERTY(EditDefaultsOnly, Category = "Movement")
	float DashDistance;

	UPROPERTY(EditDefaultsOnly, Category = "Movement")
	float DashCooldown;

	float LastDashTime;

	UFUNCTION()
	void OnRep_CurrentHealth();

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

public:
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UFUNCTION(BlueprintCallable, Category = "Stats")
	float GetHealthPercent() const;

	UFUNCTION(BlueprintCallable, Category = "Stats")
	float GetStaminaPercent() const;

	UFUNCTION(BlueprintCallable, Category = "Stats")
	float GetGaugePercent() const;

	void AddGauge(float Amount);
	bool UseGauge(float Amount);

	virtual void LightAttack();
	virtual void HeavyAttack();
	virtual void SpecialAttack();
	void HandleSummonStand();
	void UltimateAttack();

	UFUNCTION(Server, Reliable)
	void Server_UltimateAttack();

	UFUNCTION(Server, Reliable)
	void Server_SummonStand();

	UFUNCTION(Server, Reliable)
	void Server_DismissStand();

	UFUNCTION(Server, Reliable)
	void Server_Dash();

	UFUNCTION(Server, Reliable)
	void Server_SetGuarding(bool bNewGuarding);
};
