// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "DataAsset/Input/DataAsset_InputConfig.h"
#include "WarriorEnhancedInputComponent.generated.h"

/**
 * 
 */
UCLASS()
class WARRIOR_API UWarriorEnhancedInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()

public:
	template <class UserObject, class CallbackFunc>
	void BindNativeInputAction(const UDataAsset_InputConfig* InputConfig, const FGameplayTag GameplayTag,
	                           ETriggerEvent TriggerEvent, UserObject* ContextObject, CallbackFunc Func);

	template <class UserObject, class CallbackFunc>
	void BindNativeAbilityInputAction(const UDataAsset_InputConfig* InputConfig,
	                                  UserObject* ContextObject,
	                                  CallbackFunc PressedFunc, CallbackFunc ReleasedFunc);
};

template <class UserObject, class CallbackFunc>
void UWarriorEnhancedInputComponent::BindNativeInputAction(const UDataAsset_InputConfig* InputConfig,
                                                           const FGameplayTag GameplayTag,
                                                           ETriggerEvent TriggerEvent, UserObject* ContextObject,
                                                           CallbackFunc Func)
{
	if (UInputAction* InputAction = InputConfig->FindNativeInputActionByTag(GameplayTag))
	{
		BindAction(InputAction, TriggerEvent, ContextObject, Func);
	}
}

template <class UserObject, class CallbackFunc>
void UWarriorEnhancedInputComponent::BindNativeAbilityInputAction(const UDataAsset_InputConfig* InputConfig,
	UserObject* ContextObject, CallbackFunc PressedFunc, CallbackFunc ReleasedFunc)
{
	check(InputConfig);

	for (const FWarriorInputActionConfig& AbilityInputActionConfig : InputConfig->AbilityInputActionConfigs)
	{
		if (!AbilityInputActionConfig.IsValid()) continue;
		
		BindAction(AbilityInputActionConfig.InputAction,ETriggerEvent::Started,ContextObject,PressedFunc,AbilityInputActionConfig.InputTag);
		BindAction(AbilityInputActionConfig.InputAction,ETriggerEvent::Completed,ContextObject,ReleasedFunc,AbilityInputActionConfig.InputTag);
	}
}
