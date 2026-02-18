// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAsset/StartUp/DataAsset_PlayerStartUp.h"
#include "Component/AbilitySystem/WarriorAbilitySystemComponent.h"
#include "WarriorTypes/WarriorStructTypes.h"
#include "Component//AbilitySystem/GameplayAbility/PlayerGameplayAbility.h"


void UDataAsset_PlayerStartUp::GiveToAbilitySystemComponent(UWarriorAbilitySystemComponent* ASCToGive, int32 ApplyLevel)
{
	Super::GiveToAbilitySystemComponent(ASCToGive, ApplyLevel);

	for (const FPlayerAbilitySet& AbilitySet : PlayerStartUpAbilitySet)
	{
		if (!AbilitySet.IsValid()) return;

		FGameplayAbilitySpec Spec(AbilitySet.Ability);
		Spec.SourceObject = ASCToGive->GetAvatarActor();
		Spec.Level = ApplyLevel;
		Spec.GetDynamicSpecSourceTags().AddTag(AbilitySet.InputTag);

		ASCToGive->GiveAbility(Spec);
	}
}
