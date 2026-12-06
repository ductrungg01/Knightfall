// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "Trace_ANS.generated.h"

class IAttackInterface;

/*
 * One instance lives in the animation asset and is shared by every character playing it:
 * AttackInterface only holds the last owner that began the notify, which is safe while a single character attacks at a time
 */
UCLASS()
class KNIGHTFALL_API UTrace_ANS : public UAnimNotifyState
{
	GENERATED_BODY()

private:
	UPROPERTY()
	TScriptInterface<IAttackInterface> AttackInterface;

public:

	virtual void NotifyBegin(
		USkeletalMeshComponent* MeshComp,
		UAnimSequenceBase* Animation,
		float TotalDuration,
		const FAnimNotifyEventReference& EventReference
	) override;

	virtual void NotifyTick(
		USkeletalMeshComponent* MeshComp,
		UAnimSequenceBase* Animation,
		float FrameDeltaTime,
		const FAnimNotifyEventReference& EventReference
	) override;

	virtual void NotifyEnd(
		USkeletalMeshComponent* MeshComp,
		UAnimSequenceBase* Animation,
		const FAnimNotifyEventReference& EventReference
	) override;
};
