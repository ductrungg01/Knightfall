// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AttackComponent.generated.h"

class UBaseCharacterData;
class ACharacter;
class IAttackInterface;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class KNIGHTFALL_API UAttackComponent : public UActorComponent
{
	GENERATED_BODY()

private:

	UPROPERTY()
	TScriptInterface<IAttackInterface> AttackInterface;
	UPROPERTY()
	UBaseCharacterData* BaseCharacterData;
	bool bIsAttacking = false;

	/*
	 * Trace hit
	 */
	TArray<AActor*> HittedActors;
	// Blade position at the previous trace, to sweep the gap a fast swing leaves between two frames
	FVector LastTraceStartLocation = FVector::ZeroVector;
	FVector LastTraceEndLocation = FVector::ZeroVector;
	bool bHasLastTraceLocation = false;

	void Attack();
	bool TraceSegment(const FVector& StartLocation, const FVector& EndLocation);

protected:

	virtual void BeginPlay() override;

public:

	UAttackComponent();
	// virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	void RequestAttack();
	void SetupAttackComponent(UBaseCharacterData* InBaseCharacterData);
	void EN_EndAttack();
	void TraceHit();
	void SetupTraceHit();
};
