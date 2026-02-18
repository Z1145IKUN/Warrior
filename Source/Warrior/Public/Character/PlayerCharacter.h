// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/BaseCharacter.h"
#include "PlayerCharacter.generated.h"

class UPlayerUIComponent;
class USpringArmComponent;
class UCameraComponent;
class UPlayerCombatComponent;
/**
 * 
 */
UCLASS()
class WARRIOR_API APlayerCharacter : public ABaseCharacter
{
	GENERATED_BODY()

public:
	APlayerCharacter();

	virtual void BeginPlay() override;

	virtual void PossessedBy(AController* NewController) override;

	/***
	 * IPawnCombatInterface
	 */
	virtual UPawnCombatComponent* GetPawnCombatComponent() const override;

	/***
	 * IPawnUIComponent
	 */
	virtual UPawnUIComponent* GetPawnUIComponent() const override;
	virtual UPlayerUIComponent* GetPlayerUIComponent() const override;

private:
	/***
	 * Component
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera", meta=(AllowPrivateAccess=true))
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera", meta=(AllowPrivateAccess=true))
	TObjectPtr<UCameraComponent> Camera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat", meta=(AllowPrivateAccess=true))
	TObjectPtr<UPlayerCombatComponent> PlayerCombatComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat", meta=(AllowPrivateAccess=true))
	TObjectPtr<UPlayerUIComponent> PlayerUIComponent;

public:
	FORCEINLINE UPlayerCombatComponent* GetPlayerCombat() const { return PlayerCombatComponent; }

	FORCEINLINE UWarriorAbilitySystemComponent* GetPlayerASC() const {return AbilitySystemComponent;}
};
