// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/AttackComponent.h"
#include "DataAsset/BaseCharacterData.h"
#include "Interface/AttackInterface.h"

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
	if (bIsAttacking)
	{
		// logic of attack, such as dealing damage, playing effects, etc.
	}
}

void UAttackComponent::SetupAttackComponent(UBaseCharacterData* InBaseCharacterData)
{
	BaseCharacterData = InBaseCharacterData;
}

void UAttackComponent::EN_EndAttack()
{
	bIsAttacking = false;
}
