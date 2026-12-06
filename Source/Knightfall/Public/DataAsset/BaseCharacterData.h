// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "BaseCharacterData.generated.h"

class UAnimMontage;

UCLASS()
class KNIGHTFALL_API UBaseCharacterData : public UDataAsset
{
	GENERATED_BODY()

public:

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage* AttackMontage;

	// Trace Hit
	UPROPERTY(EditDefaultsOnly, Category = "Trace Hit")
	TArray<TEnumAsByte<EObjectTypeQuery>> TraceObjectTypes;

	UPROPERTY(EditDefaultsOnly, Category = "Trace Hit")
	TArray<AActor*> TraceIgnoreActors;

	UPROPERTY(EditDefaultsOnly, Category = "Trace Hit")
	float TraceRadius = 20.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Trace Hit")
	FName TraceStartSocketName = "FX_Sword_Bottom";

	UPROPERTY(EditDefaultsOnly, Category = "Trace Hit")
	FName TraceEndSocketName = "FX_Sword_Top";

	UPROPERTY(EditDefaultsOnly, Category = "Trace Hit")
	float TraceDebugDrawTime = 1.0f;
};
