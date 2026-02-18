// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "WarriorTypes/WarriorEnumTypes.h"
#include "WarriorFunctionLibrary.generated.h"

class UWarriorGameInstance;
struct FGameplayEffectSpecHandle;
struct FScalableFloat;
class UWarriorAbilitySystemComponent;
class UPawnCombatComponent;

/**
 * 
 */
UCLASS()
class WARRIOR_API UWarriorFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	static UWarriorAbilitySystemComponent* Native_GetWarriorAbilitySystemComponentFromActor(AActor* Actor);

	UFUNCTION(BlueprintCallable,Category="WarriorFunctionLibrary")
	static void AddGameplayTagToActor(AActor* Actor,FGameplayTag Tag);

	UFUNCTION(BlueprintCallable,Category="WarriorFunctionLibrary")
	static void RemoveGameplayTagFromActor(AActor* Actor,FGameplayTag Tag);

	static bool Native_DoesActorHasGameplayTag(AActor* Actor,FGameplayTag Tag);

	UFUNCTION(BlueprintCallable,Category="WarriorFunctionLibrary",meta=(ExpandEnumAsExecs= "ConfirmType"))
	static void DoesActorHasGameplayTag(AActor* Actor,FGameplayTag Tag,EWarriorConfirmType& ConfirmType);

	static UPawnCombatComponent* Native_GetPawnCombatComponentFromActor(AActor* Actor);

	UFUNCTION(BlueprintCallable,Category="WarriorFunctionLibrary",meta=(ExpandEnumAsExecs = "ValidType"))
	static UPawnCombatComponent* GetPawnCombatComponentFromActor(AActor* Actor,EWarriorValidType& ValidType);

	UFUNCTION(BlueprintPure,Category="WarriorFunctionLibrary")
	static bool IsTargetPawnHostile(APawn* QueryPawn,APawn* TargetPawn);

	UFUNCTION(BlueprintPure,Category="WarriorFunctionLibrary",meta=(CompactNodeTitle="ScalableFloat At Level"))
	static float GetScalableFloatAtLevel(const FScalableFloat& ScalableFloat,int32 Level = 1);

	UFUNCTION(BlueprintPure,Category="WarriorFunctionLibrary")
	static FGameplayTag ComputeHitReactDirectionTag(AActor* AttackActor,AActor* VictimActor,float& OutAngle);

	UFUNCTION(BlueprintPure,Category="WarriorFunctionLibrary")
	static bool IsValidBlock(AActor* AttackActor,AActor* VictimActor);

	UFUNCTION(BlueprintCallable, Category="WarriorFunctionLibrary")
	static bool ApplyGameplayEffectSpecHandleToTargetActor(AActor* InInstigator,
	                                                       AActor* VictimActor,
	                                                       const FGameplayEffectSpecHandle&
	                                                       InEffectSpecHandle);

	UFUNCTION(BlueprintCallable, Category="WarriorFunctionLibrary",
		meta=(Latent, WorldContext="WorldContextObject",
			LatentInfo="LatentActionInfo",
			ExpandEnumAsExecs="CountDownActionInput|CountDownActionOutput",
			TotalTime ="1.0",
			UpdateInterval="0.1"
		))
	static void CountDown(const UObject* WorldContextObject,
	                      float TotalTime,
	                      float UpdateInterval,
	                      float& OutRemainingTime,
	                      EWarriorCountDownActionInput CountDownActionInput,
	                      UPARAM(DisplayName="Output")EWarriorCountDownActionOutput& CountDownActionOutput,
	                      FLatentActionInfo LatentActionInfo);

	UFUNCTION(BlueprintPure, Category="WarriorFunctionLibrary",meta=(WorldContext="WorldContextObject"))
	static UWarriorGameInstance* GetWarriorGameInstance(const UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category="WarriorFunctionLibrary",meta=(WorldContext="WorldContextObject"))
	static void ToggleInputMode(const UObject* WorldContextObject,EWarriorInputMode InputMode);

	UFUNCTION(BlueprintCallable, Category="WarriorFunctionLibrary")
	static void SaveCurrentGameDifficulty(EWarriorDifficulty GameDifficulty);

	UFUNCTION(BlueprintCallable, Category="WarriorFunctionLibrary")
	static bool TryLoadSaveGameDifficulty(EWarriorDifficulty& SavedGameDifficulty);
};