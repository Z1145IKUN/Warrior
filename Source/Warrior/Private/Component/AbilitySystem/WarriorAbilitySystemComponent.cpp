// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/AbilitySystem/WarriorAbilitySystemComponent.h"

#include "WarriorGameplayTags.h"
#include "Component/AbilitySystem/GameplayAbility/PlayerGameplayAbility.h"
#include "WarriorTypes/WarriorStructTypes.h"

void UWarriorAbilitySystemComponent::OnAbilityInputPressed(const FGameplayTag& GameplayTag)
{
	if (!GameplayTag.IsValid())
	{
		return;
	}
	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (!AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(GameplayTag)) continue;

		if (GameplayTag.MatchesTag(WarriorGameplayTags::InputTag_Toggleable) && AbilitySpec.IsActive())
		{
			CancelAbilityHandle(AbilitySpec.Handle);
		}
		else
		{
			TryActivateAbility(AbilitySpec.Handle);
		}
	}
}

void UWarriorAbilitySystemComponent::OnAbilityInputReleased(const FGameplayTag& GameplayTag)
{
	if (!GameplayTag.IsValid() || !GameplayTag.MatchesTag(WarriorGameplayTags::InputTag_MustBeHeld))
	{
		return;
	}
	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(GameplayTag) && AbilitySpec.IsActive())
		{
			CancelAbilityHandle(AbilitySpec.Handle);
		}
	}
}

void UWarriorAbilitySystemComponent::GrantWeaponAbility(const TArray<FPlayerAbilitySet>& WeaponAbilities,
                                                        const TArray<FWarriorPlayerSpecialAbilitySet>& SpecialWeaponAbilities,
                                                        int32 ApplyLevel,
                                                        TArray<FGameplayAbilitySpecHandle>& GrantAbilitySpecHandles)
{
	if (WeaponAbilities.IsEmpty()) return;

	for (const FPlayerAbilitySet& WeaponAbility : WeaponAbilities)
	{
		if (!WeaponAbility.IsValid()) continue;
		
		FGameplayAbilitySpec Spec(WeaponAbility.Ability);
		Spec.SourceObject = GetAvatarActor();
		Spec.Level = ApplyLevel;
		Spec.GetDynamicSpecSourceTags().AddTag(WeaponAbility.InputTag);

		GrantAbilitySpecHandles.AddUnique(GiveAbility(Spec));
	}

	for (const FWarriorPlayerSpecialAbilitySet& SpecialWeaponAbility : SpecialWeaponAbilities)
	{
		if (!SpecialWeaponAbility.IsValid()) continue;
		
		FGameplayAbilitySpec Spec(SpecialWeaponAbility.Ability);
		Spec.SourceObject = GetAvatarActor();
		Spec.Level = ApplyLevel;
		Spec.GetDynamicSpecSourceTags().AddTag(SpecialWeaponAbility.InputTag);

		GrantAbilitySpecHandles.AddUnique(GiveAbility(Spec));
	}
}

void UWarriorAbilitySystemComponent::RemoveWeaponAbility(TArray<FGameplayAbilitySpecHandle>& SpecHandles)
{
	if (SpecHandles.IsEmpty()) return;

	for (const FGameplayAbilitySpecHandle& SpecHandle : SpecHandles)
	{
		if (SpecHandle.IsValid())
		{
			ClearAbility(SpecHandle);
		}
	}

	SpecHandles.Empty();
}

bool UWarriorAbilitySystemComponent::TryActivateAbilityByTag(FGameplayTag Tag)
{
	check(Tag.IsValid());

	TArray<FGameplayAbilitySpec*> FoundAbilitySpecs;
	GetActivatableGameplayAbilitySpecsByAllMatchingTags(Tag.GetSingleTagContainer(), FoundAbilitySpecs);
	

	if (!FoundAbilitySpecs.IsEmpty())
	{
		//Find tags with the same GameplayAbility and randomly activate one
		const int32 RandomAbilityIndex = FMath::RandRange(0, FoundAbilitySpecs.Num() - 1);
		FGameplayAbilitySpec* AbilitySpec = FoundAbilitySpecs[RandomAbilityIndex];

		check(AbilitySpec);

		if (!AbilitySpec->IsActive())
		{
			return TryActivateAbility(AbilitySpec->Handle);
		}
	}
	return false;
}
