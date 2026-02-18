// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "AbilityTask_WaitSpawnEnemies.generated.h"

class AEnemyCharacter;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FWaitSpawnEnemiedDeletage, const TArray<AEnemyCharacter*>&, SpawndEnemies);

/**
 * 
 */
UCLASS()
class WARRIOR_API UAbilityTask_WaitSpawnEnemies : public UAbilityTask
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="AbilityTask",
		meta=(DisplayName="Wait GameplayEvent And Spawn Enemies",
			HidePin="OwningGameplayAbility",
			DefaultToSelf="OwningGameplayAbility",
			BlueprintInternalUseOnly="true",
			SpawnNum ="1",
			RandomSpawnRadius="200"))
	static UAbilityTask_WaitSpawnEnemies* WaitSpawnEnemies(
		UGameplayAbility* OwningGameplayAbility,
		FGameplayTag EventTag,
		TSoftClassPtr<AEnemyCharacter> EnemyClassToSpawn,
		int32 SpawnNum,
		const FVector& SpawnLocation,
		float RandomSpawnRadius,
		const FRotator& SpawnRoration);

	UPROPERTY(BlueprintAssignable)
	FWaitSpawnEnemiedDeletage OnSpawnEnemiesFinished;

	UPROPERTY(BlueprintAssignable)
	FWaitSpawnEnemiedDeletage DidNotSpawn;

	//Begin UGameplayTask Interface
	virtual void OnDestroy(bool bInOwnerFinished) override;
	virtual void Activate() override;
	//End UGameplayTask Interface

private:
	FGameplayTag CachedEventTag;
	TSoftClassPtr<AEnemyCharacter> CachedEnemyClassToSpawn;
	int32 CachedSpawnNum;
	float CachedRandomSpawnRadius;
	FRotator CachedSpawnRoration;
	FVector CachedSpawnLocation;

	FDelegateHandle DelegateHandle;

	void OnGameplayEventReceived(const FGameplayEventData* Data);
	void OnEnemyClassLoaded();
};
