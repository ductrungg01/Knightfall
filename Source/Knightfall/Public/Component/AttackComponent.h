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
	int HitCount = 0;

	void Attack();

protected:

	virtual void BeginPlay() override;

public:

	UAttackComponent();
	// virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	void RequestAttack();
	void SetupAttackComponent(UBaseCharacterData* InBaseCharacterData);
	void EN_EndAttack();
	void TraceHit();
};
