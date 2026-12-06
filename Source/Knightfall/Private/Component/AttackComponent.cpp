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

	const FVector StartLocation =
		AttackInterface->I_GetSocketLocation(BaseCharacterData->TraceStartSocketName);

	const FVector EndLocation =
		AttackInterface->I_GetSocketLocation(BaseCharacterData->TraceEndSocketName);

	if (!bHasLastTraceLocation)
	{
		LastTraceStartLocation = StartLocation;
		LastTraceEndLocation = EndLocation;
		bHasLastTraceLocation = true;
	}

	// A fast swing moves the blade far between two frames: trace intermediate blade positions,
	// spaced one radius apart, so a target in between is not skipped
	const float MovedDistance = FMath::Max(
		FVector::Dist(LastTraceStartLocation, StartLocation),
		FVector::Dist(LastTraceEndLocation, EndLocation)
	);

	const float StepLength = FMath::Max(BaseCharacterData->TraceRadius, 1.f);

	const int32 SubstepCount = FMath::Clamp(
		FMath::CeilToInt(MovedDistance / StepLength),
		1,
		FMath::Max(BaseCharacterData->MaxTraceSubsteps, 1)
	);

	bool bDoHitSomething = false;

	for (int32 Step = 1; Step <= SubstepCount; ++Step)
	{
		const float Alpha = static_cast<float>(Step) / SubstepCount;

		bDoHitSomething |= TraceSegment(
			FMath::Lerp(LastTraceStartLocation, StartLocation, Alpha),
			FMath::Lerp(LastTraceEndLocation, EndLocation, Alpha)
		);
	}

	LastTraceStartLocation = StartLocation;
	LastTraceEndLocation = EndLocation;
}

bool UAttackComponent::TraceSegment(const FVector& StartLocation, const FVector& EndLocation)
{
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
		return false;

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

		HittedActors.Emplace(HitResult.GetActor());
	}

	return true;
}

void UAttackComponent::SetupTraceHit()
{
	HittedActors.Empty();
	bHasLastTraceLocation = false;
}
