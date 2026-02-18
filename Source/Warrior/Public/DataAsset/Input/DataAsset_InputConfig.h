// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "DataAsset_InputConfig.generated.h"

class UInputAction;
class UInputMappingContext;

USTRUCT(BlueprintType)
struct FWarriorInputActionConfig
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,meta=(Category="InputTag"))
	FGameplayTag InputTag;

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	TObjectPtr<UInputAction> InputAction;

	bool IsValid() const;
};

/**
 * 
 */
UCLASS()
class WARRIOR_API UDataAsset_InputConfig : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	TObjectPtr<UInputMappingContext> InputMappingContext;

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	TArray<FWarriorInputActionConfig> InputActionConfigs;

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	TArray<FWarriorInputActionConfig> AbilityInputActionConfigs;
	
	UInputAction* FindNativeInputActionByTag(const FGameplayTag& InputTag) const;
	
	UInputAction* FindNativeAbilityInputActionByTag(const FGameplayTag& InputTag) const;

	
	
};
