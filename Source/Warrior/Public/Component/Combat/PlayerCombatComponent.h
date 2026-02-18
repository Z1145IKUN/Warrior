// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Component/Combat/PawnCombatComponent.h"
#include "GameplayTagContainer.h"
#include "PlayerCombatComponent.generated.h"

class APlayerWeapon;
/**
 * 
 */
UCLASS()
class WARRIOR_API UPlayerCombatComponent : public UPawnCombatComponent
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable,Category="Combat")
	APlayerWeapon* GetPlayerCarriedWeaponByTag(FGameplayTag GameplayTag) const;

	UFUNCTION(BlueprintCallable,Category="Combat")
	APlayerWeapon* GetPlayerEquippedWeapon() const;
	
	UFUNCTION(BlueprintPure,Category="Combat")
	float GetEquippedWeaponDamageAtLevel(int32 Level);
	

	virtual void OnHitTargetActor(AActor* HitActor) override;
	virtual void OnWeaponPulledFromTargetActor(AActor* TargetActor) override;
};
