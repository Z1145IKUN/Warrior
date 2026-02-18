// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DataAsset/StartUp/DataAsset_StartUpBase.h"
#include "DataAsset_EnemyStartUp.generated.h"

class UEnemyGameplayAbility;

/**
 * 
 */
UCLASS()
class WARRIOR_API UDataAsset_EnemyStartUp : public UDataAsset_StartUpBase
{
	GENERATED_BODY()

private:
	UPROPERTY(EditDefaultsOnly,Category="StartUpData")
	TArray<TSubclassOf<UEnemyGameplayAbility>> EnemyAbilities;

	virtual void GiveToAbilitySystemComponent(UWarriorAbilitySystemComponent* ASCToGive,int32 ApplyLevel = 1) override;
};
