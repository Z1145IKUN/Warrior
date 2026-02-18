// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Component/AbilitySystem/GameplayAbility/PlayerGameplayAbility.h"
#include "GA_Player_PickUp.generated.h"

class APickUpStoneBase;
/**
 * 
 */
UCLASS()
class WARRIOR_API UGA_Player_PickUp : public UPlayerGameplayAbility
{
	GENERATED_BODY()

public:
	//Begin Gameplay Ability Interface
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	                             const FGameplayAbilityActorInfo* ActorInfo,
	                             const FGameplayAbilityActivationInfo ActivationInfo,
	                             const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle,
	                        const FGameplayAbilityActorInfo* ActorInfo,
	                        const FGameplayAbilityActivationInfo ActivationInfo,
	                        bool bReplicateEndAbility,
	                        bool bWasCancelled) override;
	//End Gameplay Ability Interface

	UFUNCTION(BlueprintCallable)
	void CollectStone();

	UPROPERTY(EditDefaultsOnly)
	float BoxTraceDistance = 50.f;

	UPROPERTY(EditDefaultsOnly)
	FVector BoxTraceSize = FVector(100.f);

	UPROPERTY(EditDefaultsOnly)
	TArray<TEnumAsByte<EObjectTypeQuery>> StoneTraceChannel;

	UPROPERTY(EditDefaultsOnly)
	bool bDrawDebugShape = false;

	UPROPERTY()
	TArray<TObjectPtr<APickUpStoneBase>> CollectStones;

	UFUNCTION(BlueprintCallable)
	void ConsumeStone();
};
