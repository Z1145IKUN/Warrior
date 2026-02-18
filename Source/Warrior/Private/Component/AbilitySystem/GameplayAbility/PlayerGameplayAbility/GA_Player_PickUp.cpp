// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/AbilitySystem/GameplayAbility/PlayerGameplayAbility/GA_Player_PickUp.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Character/PlayerCharacter.h"
#include "Component/UI/PlayerUIComponent.h"
#include "Item/PickUp/PickUpStoneBase.h"

void UGA_Player_PickUp::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                        const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                        const FGameplayEventData* TriggerEventData)
{
	GetPlayerUIComponentFromActorInfo()->OnStoneInteracted.Broadcast(true);
	
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

void UGA_Player_PickUp::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	GetPlayerUIComponentFromActorInfo()->OnStoneInteracted.Broadcast(false);
	
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UGA_Player_PickUp::CollectStone()
{
	CollectStones.Empty();
	TArray<FHitResult> HitResults;

	UKismetSystemLibrary::BoxTraceMultiForObjects(
		GetPlayerCharacterFromActorInfo(),
		GetPlayerCharacterFromActorInfo()->GetActorLocation(),
		GetPlayerCharacterFromActorInfo()->GetActorLocation() + -GetPlayerCharacterFromActorInfo()->
															GetActorUpVector() * BoxTraceDistance,
		BoxTraceSize / 2.f,
		(-GetPlayerCharacterFromActorInfo()->GetActorForwardVector()).ToOrientationRotator(),
		StoneTraceChannel,
		false,
		TArray<AActor*>(),
		bDrawDebugShape ? EDrawDebugTrace::ForOneFrame : EDrawDebugTrace::None,
		HitResults,
		true
	);

	for (const FHitResult& Hit : HitResults)
	{
		if (APickUpStoneBase* Stone = Cast<APickUpStoneBase>(Hit.GetActor()))
		{
			CollectStones.AddUnique(Stone);
		}
	}

	if (CollectStones.IsEmpty())
	{
		CancelAbility(GetCurrentAbilitySpecHandle(),GetCurrentActorInfo(),GetCurrentActivationInfo(),true);
	}
}

void UGA_Player_PickUp::ConsumeStone()
{
	if (CollectStones.IsEmpty())
	{
		CancelAbility(GetCurrentAbilitySpecHandle(),GetCurrentActorInfo(),GetCurrentActivationInfo(),true);
		return;
	}

	for (APickUpStoneBase* Stone : CollectStones)
	{
		if (Stone)
		{
			Stone->Consume(GetWarriorAbilitySystemComponentFromActorInfo(),GetAbilityLevel());
		}
	}
}