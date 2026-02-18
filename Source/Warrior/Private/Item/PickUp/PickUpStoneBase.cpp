// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/PickUp/PickUpStoneBase.h"

#include "WarriorGameplayTags.h"
#include "Component/AbilitySystem/WarriorAbilitySystemComponent.h"
#include "Character/PlayerCharacter.h"

void APickUpStoneBase::Consume(UWarriorAbilitySystemComponent* AbilitySystemComponent, int32 ApplyLevel)
{
	check(StoneGameplayEffectClass);

	UGameplayEffect* EffectCDO = StoneGameplayEffectClass->GetDefaultObject<UGameplayEffect>();
	AbilitySystemComponent->ApplyGameplayEffectToSelf(
		EffectCDO,
		ApplyLevel,
		AbilitySystemComponent->MakeEffectContext()
		);

	OnStoneConsumed();
}

void APickUpStoneBase::OnPickUpCollisionSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                                           UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(OtherActor))
	{
		PlayerCharacter->GetPlayerASC()->TryActivateAbilityByTag(WarriorGameplayTags::Player_Ability_PickUp_Stone);
	}
}
