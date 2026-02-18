// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAsset/StartUp/DataAsset_StartUpBase.h"
#include "Component/AbilitySystem/WarriorAbilitySystemComponent.h"
#include "Component/AbilitySystem/GameplayAbility/WarriorGameplayAbility.h"

void UDataAsset_StartUpBase::GiveToAbilitySystemComponent(UWarriorAbilitySystemComponent* ASCToGive,
	int32 ApplyLevel)
{
	check(ASCToGive);
	GrantAbilities(ActivateOnGivenAbilities,ASCToGive,ApplyLevel);
	GrantAbilities(ReactiveAbilities,ASCToGive,ApplyLevel);

	ApplyEffect(ASCToGive,ApplyLevel);
	
}

void UDataAsset_StartUpBase::GrantAbilities(
	const TArray<TSubclassOf<UWarriorGameplayAbility>>& Abilities,
	UWarriorAbilitySystemComponent* ASCToGive, int32 ApplyLevel)
{
	if (Abilities.IsEmpty()) return;

	for (const TSubclassOf<UWarriorGameplayAbility>& Ability : Abilities )
	{
		if (!Ability) continue;

		FGameplayAbilitySpec AbilitySpec(Ability);
		AbilitySpec.SourceObject = ASCToGive->GetAvatarActor();
		AbilitySpec.Level = ApplyLevel;
		
		ASCToGive->GiveAbility(AbilitySpec);
	}
}

void UDataAsset_StartUpBase::ApplyEffect(UWarriorAbilitySystemComponent* ASCToGive, int32 ApplyLevel)
{
	if (!StartUpGameplayEffects.IsEmpty())
	{
		for (const TSubclassOf<UGameplayEffect>& GameplayEffect : StartUpGameplayEffects)
		{
			if (!GameplayEffect) continue;

			UGameplayEffect* EffectCDO = GameplayEffect->GetDefaultObject<UGameplayEffect>();
			
			ASCToGive->ApplyGameplayEffectToSelf(EffectCDO, ApplyLevel,ASCToGive->MakeEffectContext());
		}
	}
}

