// Fill out your copyright notice in the Description page of Project Settings.

#include "Characters/JuggernautCharacterBase.h"
#include "Combat/JuggernautCombatComponent.h"
#include "Stands/JuggernautStandBase.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Core/PROJECT_JUGGERNAUTGameModeBase.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AJuggernautCharacterBase::AJuggernautCharacterBase()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CombatComponent = CreateDefaultSubobject<UJuggernautCombatComponent>(TEXT("CombatComponent"));

	MaxHealth = 1000.0f;
	CurrentHealth = MaxHealth;
	MaxStamina = 100.0f;
	CurrentStamina = MaxStamina;
	MaxGauge = 100.0f;
	CurrentGauge = 0.0f;

	bIsGuarding = false;
	bIsStandSummoned = false;
	DashDistance = 1200.0f;
	DashCooldown = 1.0f;
	LastDashTime = -DashCooldown;
}

// Called when the game starts or when spawned
void AJuggernautCharacterBase::BeginPlay()
{
	Super::BeginPlay();
}

void AJuggernautCharacterBase::OnRep_CurrentHealth()
{
	// Called on clients when CurrentHealth is replicated.
	// Can be used to trigger UI updates or VFX.
}

float AJuggernautCharacterBase::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	float DamageToApply = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	if (bIsGuarding)
	{
		DamageToApply *= 0.2f; // Reduce damage by 80% if guarding
	}

	CurrentHealth = FMath::Clamp(CurrentHealth - DamageToApply, 0.0f, MaxHealth);

	// Add gauge on taking damage
	AddGauge(DamageToApply * 0.5f);

	if (CurrentHealth <= 0)
	{
		// Notify GameMode of death
		if (APROJECT_JUGGERNAUTGameModeBase* GameMode = GetWorld()->GetAuthGameMode<APROJECT_JUGGERNAUTGameModeBase>())
		{
			GameMode->HandleRoundEnd(GetController());
		}
		// TODO: Play death animation, disable input
	}

	return DamageToApply;
}

// Called every frame
void AJuggernautCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AJuggernautCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

float AJuggernautCharacterBase::GetHealthPercent() const
{
	return CurrentHealth / MaxHealth;
}

float AJuggernautCharacterBase::GetStaminaPercent() const
{
	return CurrentStamina / MaxStamina;
}

void AJuggernautCharacterBase::LightAttack()
{
	if (CombatComponent)
	{
		CombatComponent->LightAttack();
	}
}

void AJuggernautCharacterBase::HeavyAttack()
{
	if (CombatComponent)
	{
		CombatComponent->HeavyAttack();
	}
}

void AJuggernautCharacterBase::SpecialAttack()
{
	if (CombatComponent)
	{
		CombatComponent->SpecialAttack();
	}
}

void AJuggernautCharacterBase::UltimateAttack()
{
	if (UseGauge(100.0f)) // Assuming ultimate costs 100 gauge
	{
		Server_UltimateAttack();
	}
}

void AJuggernautCharacterBase::Server_UltimateAttack_Implementation()
{
	if (APROJECT_JUGGERNAUTGameModeBase* GameMode = GetWorld()->GetAuthGameMode<APROJECT_JUGGERNAUTGameModeBase>())
	{
		// Example: Stop time for 3 seconds, excluding the character who initiated the ultimate.
		GameMode->SetTimeDilation(0.05f, 3.0f, this);
	}
	// TODO: Play ultimate attack cinematic/montage
}


void AJuggernautCharacterBase::HandleSummonStand()
{
	if (bIsStandSummoned)
	{
		Server_DismissStand();
	}
	else
	{
		Server_SummonStand();
	}
}

void AJuggernautCharacterBase::Server_SummonStand_Implementation()
{
	if (HasAuthority() && StandClass && !CurrentStand)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = GetInstigator();
		CurrentStand = GetWorld()->SpawnActor<AJuggernautStandBase>(StandClass, GetActorLocation(), GetActorRotation(), SpawnParams);
		if (CurrentStand)
		{
			CurrentStand->Summon(this);
			bIsStandSummoned = true;
		}
	}
}

void AJuggernautCharacterBase::Server_DismissStand_Implementation()
{
	if (HasAuthority() && CurrentStand)
	{
		CurrentStand->Dismiss();
		CurrentStand->Destroy();
		CurrentStand = nullptr;
		bIsStandSummoned = false;
	}
}

void AJuggernautCharacterBase::Server_Dash_Implementation()
{
	if (GetWorld()->GetTimeSeconds() > LastDashTime + DashCooldown)
	{
		const FVector ForwardDir = this->GetActorRotation().Vector();
		this->LaunchCharacter(ForwardDir * DashDistance, true, true);
		LastDashTime = GetWorld()->GetTimeSeconds();
	}
}

void AJuggernautCharacterBase::Server_SetGuarding_Implementation(bool bNewGuarding)
{
	bIsGuarding = bNewGuarding;
}

void AJuggernautCharacterBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AJuggernautCharacterBase, CurrentHealth);
	DOREPLIFETIME(AJuggernautCharacterBase, CurrentStamina);
	DOREPLIFETIME(AJuggernautCharacterBase, bIsGuarding);
	DOREPLIFETIME(AJuggernautCharacterBase, CurrentStand);
	DOREPLIFETIME(AJuggernautCharacterBase, bIsStandSummoned);
	DOREPLIFETIME(AJuggernautCharacterBase, CurrentGauge);
}

float AJuggernautCharacterBase::GetGaugePercent() const
{
	return CurrentGauge / MaxGauge;
}

void AJuggernautCharacterBase::AddGauge(float Amount)
{
	if (HasAuthority())
	{
		CurrentGauge = FMath::Clamp(CurrentGauge + Amount, 0.0f, MaxGauge);
	}
}

bool AJuggernautCharacterBase::UseGauge(float Amount)
{
	if (HasAuthority() && CurrentGauge >= Amount)
	{
		CurrentGauge -= Amount;
		return true;
	}
	return false;
}
