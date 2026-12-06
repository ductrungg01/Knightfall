// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/AttackComponent.h"

#include "DataAsset/BaseCharacterData.h"

#include "Interface/AttackInterface.h"

#include "Kismet/KismetSystemLibrary.h"

UAttackComponent::UAttackComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}


void UAttackComponent::BeginPlay()
{
	Super::BeginPlay();

	AttackInterface = TScriptInterface<IAttackInterface>(GetOwner());
}

void UAttackComponent::RequestAttack()
{
	if (bIsAttacking)
		return;
	Attack();
}

void UAttackComponent::Attack()
{
	if (BaseCharacterData && BaseCharacterData->AttackMontage && AttackInterface)
		AttackInterface->I_PlayAttackMontage(BaseCharacterData->AttackMontage);
	bIsAttacking = true;
}

void UAttackComponent::SetupAttackComponent(UBaseCharacterData* InBaseCharacterData)
{
	BaseCharacterData = InBaseCharacterData;
}

void UAttackComponent::EN_EndAttack()
{
	bIsAttacking = false;
}

void UAttackComponent::TraceHit()
{
	if (!BaseCharacterData)
		return;

	if (!AttackInterface)
		return;

	const FVector& StartLocation =
		AttackInterface->I_GetSocketLocation(BaseCharacterData->TraceStartSocketName);

	const FVector& EndLocation =
		AttackInterface->I_GetSocketLocation(BaseCharacterData->TraceEndSocketName);

	TArray<FHitResult> HitResults;

	bool bDoHitSomething = UKismetSystemLibrary::SphereTraceMultiForObjects(
		this,
		StartLocation,
		EndLocation,
		BaseCharacterData->TraceRadius,
		BaseCharacterData->TraceObjectTypes,
		false,
		BaseCharacterData->TraceIgnoreActors,
		EDrawDebugTrace::ForDuration,
		HitResults,
		true,
		FLinearColor::Red,
		FLinearColor::Green,
		BaseCharacterData->TraceDebugDrawTime
	);

	if (!bDoHitSomething)
		return;

	HittedActors.Empty();
	HitCount = 0;

	for (const auto& HitResult : HitResults)
	{
		if (HittedActors.Contains(HitResult.GetActor()))
			continue;

		UKismetSystemLibrary::DrawDebugLine(
			this,
			StartLocation,
			HitResult.ImpactPoint,
			FLinearColor::Red,
			EDrawDebugTrace::ForOneFrame,
			1.f
		);

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(
				-1,
				1.f,
				FColor::Cyan,
				FString::Printf(TEXT("Hit Actor: %s"), *HitResult.BoneName.ToString())
			);
		}

		HitCount++;
		HittedActors.Emplace(HitResult.GetActor());
	}

	FString DebugMessage = FString::Printf(TEXT("Hit Count: %d"), HitCount);
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			-1,
			1.f,
			FColor::Cyan,
			DebugMessage
		);
	}
}
