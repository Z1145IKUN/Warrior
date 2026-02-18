// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAsset/StartUp/DataAsset_EnemyStartUp.h"
#include "Component/AbilitySystem/WarriorAbilitySystemComponent.h"
#include "Component/AbilitySystem/GameplayAbility/EnemyGameplayAbility.h"
#include "GameplayAbilitySpec.h"

void UDataAsset_EnemyStartUp::GiveToAbilitySystemComponent(UWarriorAbilitySystemComponent* ASCToGive, int32 ApplyLevel)
{
	Super::GiveToAbilitySystemComponent(ASCToGive, ApplyLevel);

	if (!EnemyAbilities.IsEmpty())
	{
		for (const TSubclassOf<UEnemyGameplayAbility> Ability : EnemyAbilities)
		{
			if (!Ability) continue;

			FGameplayAbilitySpec Spec(Ability);
			Spec.SourceObject = this;
			Spec.Level = ApplyLevel;
			
			ASCToGive->GiveAbility(Spec);
		}
	}
}
