// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/Combat/PawnCombatComponent.h"
#include "Item/Weapon/BaseWeapon.h"
#include "Components/BoxComponent.h"


void UPawnCombatComponent::RegisterSpawnWeapon(FGameplayTag RegisterWeaponTag, ABaseWeapon* RegisterWeapon,
                                               bool RegisterAsEquippedWeapon)
{
	check(RegisterWeapon);
	check(!CharacterCarriedWeapons.Contains(RegisterWeaponTag))

	CharacterCarriedWeapons.Emplace(RegisterWeaponTag, RegisterWeapon);

	RegisterWeapon->OnWeaponHitActor.BindUObject(this, &ThisClass::OnHitTargetActor);
	RegisterWeapon->OnWeaponPulledFromActor.BindUObject(this,&ThisClass::OnWeaponPulledFromTargetActor);

	if (RegisterAsEquippedWeapon)
	{
		EquippedWeaponTag = RegisterWeaponTag;
	}
}

ABaseWeapon* UPawnCombatComponent::GetCharacterCarriedWeaponByTag(FGameplayTag WeaponTag) const
{
	check(WeaponTag.IsValid());

	if (CharacterCarriedWeapons.Contains(WeaponTag))
	{
		if (ABaseWeapon* const* FoundWeapon = CharacterCarriedWeapons.Find(WeaponTag))
		{
			return *FoundWeapon;
		}
	}
	return nullptr;
}

ABaseWeapon* UPawnCombatComponent::GetEquippedWeapon() const
{
	if (!EquippedWeaponTag.IsValid()) return nullptr;

	return GetCharacterCarriedWeaponByTag(EquippedWeaponTag);
}

void UPawnCombatComponent::ToggleWeaponCollision(bool bShouldEnable, EToggleDamageType ToggleDamageType)
{
	if (ToggleDamageType == EToggleDamageType::CurrentEquippedWeapon)
	{
		ToggleCurrentEquippedWeaponCollision(bShouldEnable);
	}
	else
	{
		ToggleBodyCollision(bShouldEnable,ToggleDamageType);
	}
}

void UPawnCombatComponent::OnHitTargetActor(AActor* HitActor)
{
}

void UPawnCombatComponent::OnWeaponPulledFromTargetActor(AActor* TargetActor)
{
}

void UPawnCombatComponent::ToggleCurrentEquippedWeaponCollision(bool bShouldEnable)
{
	ABaseWeapon* WeaponToToggle = GetEquippedWeapon();

	check(WeaponToToggle);

	if (bShouldEnable)
	{
		WeaponToToggle->GetBoxCollision()->SetCollisionEnabled(ECollisionEnabled::Type::QueryOnly);
	}
	else
	{
		WeaponToToggle->GetBoxCollision()->SetCollisionEnabled(ECollisionEnabled::Type::NoCollision);
		OverlappedActors.Empty();
	}
}

void UPawnCombatComponent::ToggleBodyCollision(bool bShouldEnable, EToggleDamageType ToggleDamageType)
{
}
