// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/Weapon/PlayerWeapon.h"
#include "GameplayAbilitySpecHandle.h"

void APlayerWeapon::AssignGrantedAbilitySpecHandles(const TArray<FGameplayAbilitySpecHandle> SpecHandles)
{
	GrantedAbilitySpecHandles = SpecHandles;
}

TArray<FGameplayAbilitySpecHandle> APlayerWeapon::GetGrantAbilitySpecHandles() const
{
	return GrantedAbilitySpecHandles;
}
