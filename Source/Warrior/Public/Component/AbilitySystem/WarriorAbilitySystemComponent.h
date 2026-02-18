// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "GameplayTagContainer.h"
#include "WarriorAbilitySystemComponent.generated.h"

struct FWarriorPlayerSpecialAbilitySet;
struct FPlayerAbilitySet;
struct FGameplayAbilitySpecHandle;

/**
 * 
 */
UCLASS()
class WARRIOR_API UWarriorAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	void OnAbilityInputPressed(const FGameplayTag& GameplayTag);
	void OnAbilityInputReleased(const FGameplayTag& GameplayTag);

	UFUNCTION(BlueprintCallable, Category="Weapon", meta=(ApplyLevel = "1"))
	void GrantWeaponAbility(const TArray<FPlayerAbilitySet>& WeaponAbilities,
	                        const TArray<FWarriorPlayerSpecialAbilitySet>& SpecialWeaponAbilities,
	                        int32 ApplyLevel,
	                        TArray<FGameplayAbilitySpecHandle>& GrantAbilitySpecHandles);

	UFUNCTION(BlueprintCallable, Category="Weapon")
	void RemoveWeaponAbility(UPARAM(ref) TArray<FGameplayAbilitySpecHandle>& SpecHandles);

	UFUNCTION(BlueprintCallable,Category="Ability")
	bool TryActivateAbilityByTag(FGameplayTag Tag);
};
