 // Fill out your copyright notice in the Description page of Project Settings.


#include "Component/Combat/PlayerCombatComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "WarriorGameplayTags.h"
#include "Item/Weapon/PlayerWeapon.h"

APlayerWeapon* UPlayerCombatComponent::GetPlayerCarriedWeaponByTag(FGameplayTag GameplayTag) const
{
	return Cast<APlayerWeapon>(GetCharacterCarriedWeaponByTag(GameplayTag));
}

APlayerWeapon* UPlayerCombatComponent::GetPlayerEquippedWeapon() const
{
	return Cast<APlayerWeapon>(GetEquippedWeapon());
}

float UPlayerCombatComponent::GetEquippedWeaponDamageAtLevel(int32 Level)
{
	return GetPlayerEquippedWeapon()->PlayerWeaponData.WeaponBaseDamage.GetValueAtLevel(Level);
}

void UPlayerCombatComponent::OnHitTargetActor(AActor* HitActor)
{
	if (OverlappedActors.Contains(HitActor))
	{
		return;
	}

	OverlappedActors.AddUnique(HitActor);

	FGameplayEventData EventData;
	EventData.Instigator = GetOwningPawn();
	EventData.Target = HitActor;

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(GetOwningPawn(),
	                                                         WarriorGameplayTags::Shared_Event_MeleeHit,
	                                                         EventData);

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(GetOwningPawn(),
															 WarriorGameplayTags::Player_Event_HitPause,
															 FGameplayEventData());
}

void UPlayerCombatComponent::OnWeaponPulledFromTargetActor(AActor* TargetActor)
{
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(GetOwningPawn(),
															 WarriorGameplayTags::Player_Event_HitPause,
															 FGameplayEventData());
}
