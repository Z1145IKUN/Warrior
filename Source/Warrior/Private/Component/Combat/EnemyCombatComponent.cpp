// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/Combat/EnemyCombatComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "WarriorGameplayTags.h"
#include "WarriorFunctionLibrary.h"
#include "Character/EnemyCharacter.h"
#include "Components/BoxComponent.h"

void UEnemyCombatComponent::OnHitTargetActor(AActor* HitActor)
{
	if (OverlappedActors.Contains(HitActor))
	{
		return;
	}
	OverlappedActors.AddUnique(HitActor);

	bool bIsValidBlock = false;
	const bool bIsPlayerBlocking = UWarriorFunctionLibrary::Native_DoesActorHasGameplayTag(
		HitActor, WarriorGameplayTags::Player_Status_Blocking);
	const bool IsMyAttackUnblockable = UWarriorFunctionLibrary::Native_DoesActorHasGameplayTag(
		GetOwningPawn(),WarriorGameplayTags::Enemy_Status_Unblockable);

	//Handle is valid block
	if (bIsPlayerBlocking && !IsMyAttackUnblockable)
	{
		bIsValidBlock = UWarriorFunctionLibrary::IsValidBlock(GetOwningPawn(), HitActor);
	}

	FGameplayEventData EventData;
	EventData.Instigator = GetOwningPawn();
	EventData.Target = HitActor;

	if (bIsValidBlock)
	{
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
			HitActor,
			WarriorGameplayTags::Player_Event_SuccessfulBlock,
			EventData);
	}
	else
	{
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
			GetOwningPawn(),
			WarriorGameplayTags::Shared_Event_MeleeHit,
			EventData);
	}
}

void UEnemyCombatComponent::OnWeaponPulledFromTargetActor(AActor* TargetActor)
{
}

void UEnemyCombatComponent::ToggleBodyCollision(bool bShouldEnable, EToggleDamageType ToggleDamageType)
{
	AEnemyCharacter* OwningEnemyCharacter = Cast<AEnemyCharacter>(GetOwningPawn());

	check(OwningEnemyCharacter);
	UBoxComponent* LeftHandCollisionBox = OwningEnemyCharacter->GetLeftHandBoxComponent();
	UBoxComponent* RightHandCollisionBox = OwningEnemyCharacter->GetRightHandBoxComponent();

	switch (ToggleDamageType)
	{
	case EToggleDamageType::LeftHand:
		LeftHandCollisionBox->SetCollisionEnabled(bShouldEnable
			                                          ? ECollisionEnabled::Type::QueryOnly
			                                          : ECollisionEnabled::Type::NoCollision);
		break;
	case EToggleDamageType::RightHand:
		RightHandCollisionBox->SetCollisionEnabled(bShouldEnable
			                                           ? ECollisionEnabled::Type::QueryOnly
			                                           : ECollisionEnabled::Type::NoCollision);
		break;
	default:
		break;
	}

	if (!bShouldEnable)
	{
		OverlappedActors.Empty();
	}
	
}
