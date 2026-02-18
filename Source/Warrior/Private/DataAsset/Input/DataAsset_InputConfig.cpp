// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAsset/Input/DataAsset_InputConfig.h"

bool FWarriorInputActionConfig::IsValid() const
{
	return InputTag.IsValid() && InputAction;
}

UInputAction* UDataAsset_InputConfig::FindNativeInputActionByTag(const FGameplayTag& InputTag) const
{
	for (const FWarriorInputActionConfig& InputConfig : InputActionConfigs)
	{
		if (InputConfig.InputTag == InputTag)
		{
			return InputConfig.InputAction;
		}
	}
	return nullptr;
}

UInputAction* UDataAsset_InputConfig::FindNativeAbilityInputActionByTag(const FGameplayTag& InputTag) const
{
	for (const FWarriorInputActionConfig& InputConfig : AbilityInputActionConfigs)
	{
		if (InputConfig.InputTag == InputTag)
		{
			return InputConfig.InputAction;
		}
	}
	return nullptr;
}
