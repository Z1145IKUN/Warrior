// Fill out your copyright notice in the Description page of Project Settings.


#include "WarriorTypes/WarriorStructTypes.h"
#include "Component/AbilitySystem/GameplayAbility/WarriorGameplayAbility.h"
#include "Component/AbilitySystem/GameplayAbility/PlayerGameplayAbility.h"


bool FPlayerAbilitySet::IsValid() const
{
	return InputTag.IsValid() && Ability;
}
