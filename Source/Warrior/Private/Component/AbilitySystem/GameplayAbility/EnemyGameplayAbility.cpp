// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/AbilitySystem/GameplayAbility/EnemyGameplayAbility.h"

#include "WarriorGameplayTags.h"
#include "Character/EnemyCharacter.h"
#include "Component/AbilitySystem/WarriorAbilitySystemComponent.h"
#include "Component/Combat/EnemyCombatComponent.h"

AEnemyCharacter* UEnemyGameplayAbility::GetEnemyCharacterFromActorInfo()
{
	if (!CachedEnemyCharacter.IsValid())
	{
		CachedEnemyCharacter = Cast<AEnemyCharacter>(CurrentActorInfo->AvatarActor);
	}

	return CachedEnemyCharacter.Get();
}

UEnemyCombatComponent* UEnemyGameplayAbility::GetEnemyCombatComponentFromActorInfo()
{
	if (!CachedEnemyCombatComponent.IsValid())
	{
		CachedEnemyCombatComponent = Cast<UEnemyCombatComponent>(GetEnemyCharacterFromActorInfo()->GetEnemyCombatComponent());
	}
	
	return CachedEnemyCombatComponent.Get();
}

FGameplayEffectSpecHandle UEnemyGameplayAbility::MakeEnemyDamageEffectSpecHandle(
	TSubclassOf<UGameplayEffect> EffectClass, const FScalableFloat& InDamageScalableFloat)
{
	check(EffectClass);

	FGameplayEffectContextHandle ContextHandle = GetWarriorAbilitySystemComponentFromActorInfo()->MakeEffectContext();
	ContextHandle.SetAbility(this);
	ContextHandle.AddSourceObject(GetAvatarActorFromActorInfo());
	ContextHandle.AddInstigator(GetAvatarActorFromActorInfo(),GetAvatarActorFromActorInfo());

	FGameplayEffectSpecHandle SpecHandle = GetWarriorAbilitySystemComponentFromActorInfo()->MakeOutgoingSpec(
		EffectClass,
		GetAbilityLevel(),
		ContextHandle);

	SpecHandle.Data->SetSetByCallerMagnitude(
		WarriorGameplayTags::Shared_SetByCaller_BaseDamage,
		InDamageScalableFloat.GetValueAtLevel(GetAbilityLevel()));

	return SpecHandle;
}
