// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Component/AbilitySystem/GameplayAbility/WarriorGameplayAbility.h"
#include "GameplayTagContainer.h"
#include "PlayerGameplayAbility.generated.h"

class UPlayerUIComponent;
class UPlayerCombatComponent;
class APlayerCharacter;
class AWarriorPlayerController;
struct FGameplayEffectSpecHandle;
class UGameplayEffect;

/**
 * 
 */
UCLASS()
class WARRIOR_API UPlayerGameplayAbility : public UWarriorGameplayAbility
{
	GENERATED_BODY()

	/***
	 * get player Actor info
	 */
	UPROPERTY()
	TWeakObjectPtr<APlayerCharacter> CachedPlayerCharacter;
	UPROPERTY()
	TWeakObjectPtr<AWarriorPlayerController> CachedPlayerController;
	UPROPERTY()
	TWeakObjectPtr<UPlayerCombatComponent> CachedPlayerCombatComponent;
	UPROPERTY()
	TWeakObjectPtr<UWarriorAbilitySystemComponent> CachedPlayerAbilitySystemComponent;
	UPROPERTY()
	TWeakObjectPtr<UPlayerUIComponent> CachedPlayerUIComponent;

public:
	UFUNCTION(BlueprintPure, Category="Warrior|Ability")
	APlayerCharacter* GetPlayerCharacterFromActorInfo();
	UFUNCTION(BlueprintPure, Category="Warrior|Ability")
	AWarriorPlayerController* GetPlayerControllerFromActorInfo();
	UFUNCTION(BlueprintPure, Category="Warrior|Ability")
	UPlayerCombatComponent* GetPlayerCombatComponentFromActorInfo();
	UFUNCTION(BlueprintPure, Category="Warrior|Ability")
	UWarriorAbilitySystemComponent* GetPlayerAbilitySystemComponent();
	UFUNCTION(BlueprintPure, Category="Warrior|Ability")
	UPlayerUIComponent* GetPlayerUIComponentFromActorInfo();

	UFUNCTION(BlueprintCallable, Category="Warrior|Ability")
	bool GetAbilityRemainingTimeByTag(FGameplayTag CooldownTag,float& TotalTime,float& RemainingTime);

	UFUNCTION(BlueprintPure, Category="Warrior|Ability")
	FGameplayEffectSpecHandle MakePlayerDamageEffectSpecHandle(TSubclassOf<UGameplayEffect> EffectClass,
	                                                           float WeaponBaseDamage, FGameplayTag AttackTypeTag,
	                                                           int32 CombatCount);

	UFUNCTION(BlueprintCallable, Category="Warrior|Ability")
	void ApplyGameplayEffectSpecHandleToHitResults(const FGameplayEffectSpecHandle& SpecHandle,
	                                               const TArray<FHitResult>& HitResults);
};
