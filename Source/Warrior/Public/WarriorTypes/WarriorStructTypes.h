// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "GameplayTagContainer.h"
#include "ScalableFloat.h"
#include "WarriorStructTypes.generated.h"

class UInputMappingContext;
class UPlayerGameplayAbility;
class UPlayerLinkedAnimLayer;
class UMaterialInterface;

/***
 * player ability
 */
USTRUCT(BlueprintType)
struct FPlayerAbilitySet
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Input")
	FGameplayTag InputTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UPlayerGameplayAbility> Ability;

	bool IsValid() const;
};

USTRUCT(BlueprintType)
struct FWarriorPlayerSpecialAbilitySet : public FPlayerAbilitySet
{
	GENERATED_BODY()
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSoftObjectPtr<UMaterialInterface> AbilityIconMaterial;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(Categories="Player.Cooldown"))
	FGameplayTag AbilityCoolDownTag;
};

/***
 * player Weapon data;
 */
USTRUCT(BlueprintType)
struct FWarriorPlayerWeaponData
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	TSubclassOf<UPlayerLinkedAnimLayer> WeaponAnimLayer;

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	TArray<FPlayerAbilitySet> WeaponAbilities;

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	TArray<FWarriorPlayerSpecialAbilitySet> SpecialWeaponAbilities;

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	TObjectPtr<UInputMappingContext> WeaponInputMappingContext;

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	FScalableFloat WeaponBaseDamage;

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	TSoftObjectPtr<UTexture2D> SoftWeaponIcon;
	
};
