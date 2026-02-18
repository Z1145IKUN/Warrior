// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/AbilitySystem/GameplayAbility/PlayerGameplayAbility.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "WarriorFunctionLibrary.h"
#include "Component/AbilitySystem/WarriorAbilitySystemComponent.h"
#include "Character/PlayerCharacter.h"
#include "Component/Combat/PlayerCombatComponent.h"
#include "PlayerController/WarriorPlayerController.h"
#include "WarriorGameplayTags.h"
#include "Component/UI/PlayerUIComponent.h"

APlayerCharacter* UPlayerGameplayAbility::GetPlayerCharacterFromActorInfo()
{
	if (!CachedPlayerCharacter.IsValid())
	{
		CachedPlayerCharacter = Cast<APlayerCharacter>(CurrentActorInfo->AvatarActor);
	}
	return CachedPlayerCharacter.Get();
}

AWarriorPlayerController* UPlayerGameplayAbility::GetPlayerControllerFromActorInfo()
{
	if (!CachedPlayerController.IsValid())
	{
		CachedPlayerController = Cast<AWarriorPlayerController>(GetPlayerCharacterFromActorInfo()->GetController());
	}
	return CachedPlayerController.Get();
}

UPlayerCombatComponent* UPlayerGameplayAbility::GetPlayerCombatComponentFromActorInfo()
{
	if (!CachedPlayerCombatComponent.IsValid())
	{
		CachedPlayerCombatComponent = Cast<
			UPlayerCombatComponent>(GetPlayerCharacterFromActorInfo()->GetPlayerCombat());
	}
	return CachedPlayerCombatComponent.Get();
}

UWarriorAbilitySystemComponent* UPlayerGameplayAbility::GetPlayerAbilitySystemComponent()
{
	if (!CachedPlayerAbilitySystemComponent.IsValid())
	{
		CachedPlayerAbilitySystemComponent = Cast<UWarriorAbilitySystemComponent>(
			GetPlayerCharacterFromActorInfo()->GetAbilitySystemComponent());
	}
	return CachedPlayerAbilitySystemComponent.Get();
}

UPlayerUIComponent* UPlayerGameplayAbility::GetPlayerUIComponentFromActorInfo()
{
	if (!CachedPlayerUIComponent.IsValid())
	{
		CachedPlayerUIComponent = Cast<UPlayerUIComponent>(GetPlayerCharacterFromActorInfo()->GetPlayerUIComponent());
	}
	return CachedPlayerUIComponent.Get();
}

bool UPlayerGameplayAbility::GetAbilityRemainingTimeByTag(FGameplayTag CooldownTag,
                                                          float& TotalTime,
                                                          float& RemainingTime)
{
	check(CooldownTag.IsValid());

	FGameplayEffectQuery CooldownQuery = FGameplayEffectQuery::MakeQuery_MatchAnyOwningTags(
		CooldownTag.GetSingleTagContainer());
	TArray<TPair<float, float>> RemainingTimeAndDuration = GetAbilitySystemComponentFromActorInfo()->
		GetActiveEffectsTimeRemainingAndDuration(CooldownQuery);

	if (!RemainingTimeAndDuration.IsEmpty())
	{
		RemainingTime = RemainingTimeAndDuration[0].Key;
		TotalTime = RemainingTimeAndDuration[0].Value;
	}

	return RemainingTime > 0.f;
}

FGameplayEffectSpecHandle UPlayerGameplayAbility::MakePlayerDamageEffectSpecHandle(
	TSubclassOf<UGameplayEffect> EffectClass, float WeaponBaseDamage, FGameplayTag AttackTypeTag,
	int32 CombatCount)
{
	check(EffectClass);

	FGameplayEffectContextHandle EffectContextHandle = GetPlayerAbilitySystemComponent()->MakeEffectContext();
	EffectContextHandle.SetAbility(this);
	EffectContextHandle.AddSourceObject(GetAvatarActorFromActorInfo());
	EffectContextHandle.AddInstigator(GetAvatarActorFromActorInfo(), GetAvatarActorFromActorInfo());

	FGameplayEffectSpecHandle EffectSpecHandle =
		GetPlayerAbilitySystemComponent()->MakeOutgoingSpec(EffectClass, GetAbilityLevel(), EffectContextHandle);

	//动态设置游戏效果的数值参数
	EffectSpecHandle.Data->
	                 SetSetByCallerMagnitude(WarriorGameplayTags::Shared_SetByCaller_BaseDamage, WeaponBaseDamage);

	if (AttackTypeTag.IsValid())
	{
		EffectSpecHandle.Data->SetSetByCallerMagnitude(AttackTypeTag,CombatCount);
	}

	return EffectSpecHandle;
}

void UPlayerGameplayAbility::ApplyGameplayEffectSpecHandleToHitResults(const FGameplayEffectSpecHandle& SpecHandle,
                                                                       const TArray<FHitResult>& HitResults)
{
	if (HitResults.IsEmpty())
	{
		return;
	}
	APawn* OwningPawn = CastChecked<APawn>(GetAvatarActorFromActorInfo());
	for (const FHitResult& HitResult : HitResults)
	{
		if (APawn* HitPawn = Cast<APawn>(HitResult.GetActor()))
		{
			if (UWarriorFunctionLibrary::IsTargetPawnHostile(OwningPawn, HitPawn))
			{
				FActiveGameplayEffectHandle ActiveGameplayEffectHandle = Native_ApplyEffectSpecHandleToTarget(
					HitPawn, SpecHandle);
				if (ActiveGameplayEffectHandle.WasSuccessfullyApplied())
				{
					FGameplayEventData EventData;
					EventData.Instigator = OwningPawn;
					EventData.Target = HitPawn;

					UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
						HitPawn,
						WarriorGameplayTags::Shared_Event_HitReact,
						EventData);
				}
			}
		}
	}
}
