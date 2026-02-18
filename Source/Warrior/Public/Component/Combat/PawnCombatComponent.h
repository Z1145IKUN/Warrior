// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Component/PawnExtensionComponentBase.h"
#include "GameplayTagContainer.h"

#include "PawnCombatComponent.generated.h"

UENUM(BlueprintType)
enum class EToggleDamageType: uint8
{
	CurrentEquippedWeapon,
	LeftHand,
	RightHand,
};



// struct FGameplayTag;
class ABaseWeapon;
/**
 * 
 */
UCLASS()
class WARRIOR_API UPawnCombatComponent : public UPawnExtensionComponentBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void RegisterSpawnWeapon(FGameplayTag RegisterWeaponTag, ABaseWeapon* RegisterWeapon,
	                         bool RegisterAsEquippedWeapon = false);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	ABaseWeapon* GetCharacterCarriedWeaponByTag(FGameplayTag WeaponTag) const;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	ABaseWeapon* GetEquippedWeapon() const;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void ToggleWeaponCollision(bool bShouldEnable,EToggleDamageType ToggleDamageType = EToggleDamageType::CurrentEquippedWeapon);

	virtual void OnHitTargetActor(AActor* HitActor);
	virtual void OnWeaponPulledFromTargetActor(AActor* TargetActor);

protected:
	virtual void ToggleCurrentEquippedWeaponCollision(bool bShouldEnable);

	virtual void ToggleBodyCollision(bool bShouldEnable,EToggleDamageType ToggleDamageType);
	
	UPROPERTY(VisibleDefaultsOnly, Category = "Combat")
	TMap<FGameplayTag,ABaseWeapon*> CharacterCarriedWeapons;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Combat")
	FGameplayTag EquippedWeaponTag;

	TArray<TObjectPtr<AActor>> OverlappedActors;
};
