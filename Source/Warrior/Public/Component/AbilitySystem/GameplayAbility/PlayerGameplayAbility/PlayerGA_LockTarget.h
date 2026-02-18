// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Component/AbilitySystem/GameplayAbility/PlayerGameplayAbility.h"
#include "PlayerGA_LockTarget.generated.h"

class UWarriorUserWidgetBase;
class UInputMappingContext;
/**
 * 
 */
UCLASS()
class WARRIOR_API UPlayerGA_LockTarget : public UPlayerGameplayAbility
{
	GENERATED_BODY()

protected:
	//UGameplayAbility Interface
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	                             const FGameplayAbilityActorInfo* ActorInfo,
	                             const FGameplayAbilityActivationInfo ActivationInfo,
	                             const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle,
	                        const FGameplayAbilityActorInfo* ActorInfo,
	                        const FGameplayAbilityActivationInfo ActivationInfo,
	                        bool bReplicateEndAbility,
	                        bool bWasCancelled) override;

	UFUNCTION(BlueprintCallable)
	void SwitchTarget(const FGameplayTag& SwitchDirectionTag);
	
private:

	UPROPERTY(EditDefaultsOnly,Category="LockTarget")
	float TraceDistance = 1000.f;

	UPROPERTY(EditDefaultsOnly,Category="LockTarget")
	FVector TraceBoxSize  = FVector(2000.f,2000.f,2000.f);

	UPROPERTY(EditDefaultsOnly,Category="LockTarget")
	TArray<TEnumAsByte<EObjectTypeQuery>> BoxTraceChannel;

	UPROPERTY(EditDefaultsOnly,Category="LockTarget")
	bool bShowPersistentDebugShape = false;

	UPROPERTY()
	TArray<AActor*> AvailableActorToLock;

	UPROPERTY()
	AActor* CurrentLockActor;

	UPROPERTY(EditDefaultsOnly,Category="LockTarget")
	TSubclassOf<UWarriorUserWidgetBase> LockTargetWidgetClass;

	UPROPERTY()
	TObjectPtr<UWarriorUserWidgetBase> DrawnLockTargetWidget;

	UPROPERTY()
	FVector2D LockTargetWidgetSize = FVector2D::ZeroVector;

	UPROPERTY(EditDefaultsOnly,Category="LockTarget")
	float LockTargetRotationInterpSpeed = 5.f;

	UPROPERTY()
	float CachedMaxWalkSpeed = 0.f;

	UPROPERTY(EditDefaultsOnly,Category="LockTarget")
	float LockTargetMaxWalkSpeed = 100.f;

	UPROPERTY(EditDefaultsOnly,Category="LockTarget")
	TObjectPtr<UInputMappingContext> SwitchTargetMappingContext;

	UPROPERTY(EditDefaultsOnly,Category="LockTarget")
	float LockTargetCameraOffsetDistance = 20.f;
	
	void TryLockTarget();
	void GetAvailableActorToLock();
	void CancelLockTargetAbility();
	void ClearUp();
	AActor* GetNearestActorFromAvailableActors(const TArray<AActor*>& AvailableActors);
	void GetAvailableActorsAroundTarget(TArray<AActor*>& LeftActors,TArray<AActor*>& RightActors);
	void DrawLockTargetWidget();
	void SetLockTargetWidgetPosition();
	
	UFUNCTION(BlueprintCallable)
	void OnLockTargetTick(float DeltaTime);

	void InitLockTargetMovement();
	void ResetLockTargetMovement();

	void InitLockTargetMappingContext();
	void ResetLockTargetMappingContext();
	
};