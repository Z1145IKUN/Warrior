// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "Interface/PawnCombatInterface.h"
#include "Interface/PawnUIInterface.h"
#include "BaseCharacter.generated.h"

class UWarriorAbilitySystemComponent;
class UWarriorAttributeSet;
class UDataAsset_StartUpBase;
class UMotionWarpingComponent;

UCLASS()
class WARRIOR_API ABaseCharacter : public ACharacter, public IAbilitySystemInterface,public IPawnCombatInterface,public IPawnUIInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABaseCharacter();

	/***
	 * APawn Interface
	 * Ability system component is Initialize in PossessedBy 
	 */
	virtual void PossessedBy(AController* NewController) override;

	/***
	 * IAbilitySystemInterface
	 */
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	/***
	 * IPawnCombatInterface
	 */
	virtual UPawnCombatComponent* GetPawnCombatComponent() const override;

	/***
	 * IPawnUIInterface
	 */
	virtual UPawnUIComponent* GetPawnUIComponent() const override;

protected:
	/***
	 * Ability System
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	TObjectPtr<UWarriorAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	TObjectPtr<UWarriorAttributeSet> AttributeSet;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MotionWarping")
	TObjectPtr<UMotionWarpingComponent> MotionWarpingComponent;

	UPROPERTY(EditDefaultsOnly,BlueprintReadWrite, Category = "CharacterData")
	TSoftObjectPtr<UDataAsset_StartUpBase> StartUpDataAsset;


public:
	FORCEINLINE UWarriorAttributeSet* GetWarriorAttributeSet() const {return AttributeSet;}
	
};
