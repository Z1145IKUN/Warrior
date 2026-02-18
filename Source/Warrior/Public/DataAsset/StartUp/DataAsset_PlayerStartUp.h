// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DataAsset/StartUp/DataAsset_StartUpBase.h"
#include "DataAsset_PlayerStartUp.generated.h"

struct FPlayerAbilitySet;

/**
 * 
 */
UCLASS()
class WARRIOR_API UDataAsset_PlayerStartUp : public UDataAsset_StartUpBase
{
	GENERATED_BODY()

public:
	virtual void GiveToAbilitySystemComponent(UWarriorAbilitySystemComponent* ASCToGive, int32 ApplyLevel = 1) override;

private:
	UPROPERTY(EditDefaultsOnly, Category="AbilitySet")
	TArray<FPlayerAbilitySet> PlayerStartUpAbilitySet;
};
