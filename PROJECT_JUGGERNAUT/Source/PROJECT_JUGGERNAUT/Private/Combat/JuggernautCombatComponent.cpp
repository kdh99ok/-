// Fill out your copyright notice in the Description page of Project Settings.


#include "Combat/JuggernautCombatComponent.h"
#include "Characters/JuggernautCharacterBase.h"
#include "Combat/JuggernautAttackData.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimInstance.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"

UJuggernautCombatComponent::UJuggernautCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	bIsAttacking = false;
	bCanContinueCombo = false;
	CurrentAttack = nullptr;
	HitTraceRadius = 30.0f;
	HitTraceDistance = 150.0f;
}

void UJuggernautCombatComponent::BeginPlay()
{
	Super::BeginPlay();
	OwnerCharacter = Cast<AJuggernautCharacterBase>(GetOwner());
}

void UJuggernautCombatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UJuggernautCombatComponent::ExecuteAttack(UJuggernautAttackData* AttackData)
{
	if (!OwnerCharacter || !AttackData || bIsAttacking) return;

	CurrentAttack = AttackData;
	bIsAttacking = true;
	bCanContinueCombo = false;
	HitActors.Empty(); // Clear previously hit actors for the new attack

	if (UAnimInstance* AnimInstance = OwnerCharacter->GetMesh()->GetAnimInstance())
	{
		AnimInstance->Montage_Play(CurrentAttack->AttackMontage);
		float MontageLength = CurrentAttack->AttackMontage->GetPlayLength();

		// Set a timer to allow combo continuation during the later part of the animation
		FTimerHandle ComboWindowHandle;
		GetWorld()->GetTimerManager().SetTimer(ComboWindowHandle, [this]() { bCanContinueCombo = true; }, MontageLength * 0.5f, false);

		// Set a timer to end the attack state
		GetWorld()->GetTimerManager().SetTimer(ComboTimerHandle, this, &UJuggernautCombatComponent::ResetCombo, MontageLength, false);
	}
}

void UJuggernautCombatComponent::PerformHitDetection()
{
	if (!OwnerCharacter || !CurrentAttack) return;

	FVector Start = OwnerCharacter->GetActorLocation();
	FVector End = Start + (OwnerCharacter->GetActorForwardVector() * HitTraceDistance);
	TArray<FHitResult> HitResults;
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_Pawn));

	// Optional: Draw debug sphere for visualization
	// DrawDebugSphere(GetWorld(), End, HitTraceRadius, 12, FColor::Red, false, 2.0f);

	bool bHit = UKismetSystemLibrary::SphereTraceMultiForObjects(
		GetWorld(),
		Start,
		End,
		HitTraceRadius,
		ObjectTypes,
		false,
		TArray<AActor*>(),
		EDrawDebugTrace::None,
		HitResults,
		true
	);

	if (bHit)
	{
		for (auto& Hit : HitResults)
		{
			AActor* HitActor = Hit.GetActor();
			if (HitActor && HitActor != OwnerCharacter && !HitActors.Contains(HitActor))
			{
				UGameplayStatics::ApplyDamage(
					HitActor,
					CurrentAttack->Damage,
					OwnerCharacter->GetController(),
					OwnerCharacter,
					UDamageType::StaticClass()
				);
				HitActors.Add(HitActor); // Ensure this actor isn't hit again by the same attack

				// Add gauge to attacker on successful hit
				if (OwnerCharacter)
				{
					OwnerCharacter->AddGauge(CurrentAttack->Damage * 0.25f);
				}

				// Spawn VFX and SFX
				if (CurrentAttack->HitVFX)
				{
					UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), CurrentAttack->HitVFX, Hit.ImpactPoint);
				}
				if (CurrentAttack->HitSFX)
				{
					UGameplayStatics::PlaySoundAtLocation(GetWorld(), CurrentAttack->HitSFX, Hit.ImpactPoint);
				}

				// Trigger HitStop and ScreenShake
				if (APROJECT_JUGGERNAUTGameModeBase* GameMode = GetWorld()->GetAuthGameMode<APROJECT_JUGGERNAUTGameModeBase>())
				{
					GameMode->HandleHitStop(CurrentAttack->HitStopDuration);
				}

				if (OwnerCharacter)
				{
					if (APlayerController* PC = Cast<APlayerController>(OwnerCharacter->GetController()))
					{
						if (CurrentAttack->ScreenShakeEffect)
						{
							PC->ClientStartCameraShake(CurrentAttack->ScreenShakeEffect);
						}
					}
				}
			}
		}
	}
}

void UJuggernautCombatComponent::ResetCombo()
{
	bIsAttacking = false;
	bCanContinueCombo = false;
	CurrentAttack = nullptr;
}

void UJuggernautCombatComponent::LightAttack()
{
	if (!OwnerCharacter) return;

	if (bCanContinueCombo && CurrentAttack)
	{
		UJuggernautAttackData** NextAttack = ComboMap.Find(CurrentAttack);
		if (NextAttack && *NextAttack)
		{
			ExecuteAttack(*NextAttack);
		}
	}
	else if (!bIsAttacking)
	{
		if (StartingLightAttack)
		{
			ExecuteAttack(StartingLightAttack);
		}
	}
}

void UJuggernautCombatComponent::HeavyAttack()
{
	if (!OwnerCharacter) return;
	// Similar logic to LightAttack for initiating or continuing a heavy combo chain
}

void UJuggernautCombatComponent::SpecialAttack()
{
	if (!OwnerCharacter) return;
	// Logic for special attacks, which might not be part of the standard combo chain
}
