// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GameplayTagContainer.h"
#include "GenericTeamAgentInterface.h"
#include "WarriorPlayerController.generated.h"

class UInputMappingContext;
struct FInputActionValue;
class UDataAsset_InputConfig;
class UInputAction;
class APlayerCharacter;
/**
 * 
 */
UCLASS()
class WARRIOR_API AWarriorPlayerController : public APlayerController,public IGenericTeamAgentInterface
{
	GENERATED_BODY()
public:
	AWarriorPlayerController();

	//Start IGenericTeamAgentInterface
	virtual FGenericTeamId GetGenericTeamId() const override;
	//End IGenericTeamAgentInterface

	UPROPERTY(EditDefaultsOnly, Category="SwitchLockTarget", meta=(UIMin = "0", UIMax ="1"))
	float SwitchingThreshold = 1.f;

protected:
	virtual void BeginPlay() override;

	virtual void SetupInputComponent() override;

private:
	/**
	 * InputConfig
	 */
	UPROPERTY(BlueprintReadWrite,EditDefaultsOnly,Category="Input",meta=(AllowPrivateAccess=true))
	TObjectPtr<UDataAsset_InputConfig> InputConfig;

	/***
	 * PlayerCharacter
	 */
	UPROPERTY()
	TObjectPtr<APlayerCharacter> PlayerCharacter;

	UFUNCTION(BlueprintCallable,meta=(Priority=1))
	void AddWeaponMappingContext(UInputMappingContext* MappingContext,int32 Priority);

	void Move(const FInputActionValue& Value);

	void Look(const FInputActionValue& Value);

	UPROPERTY()
	FVector2D SwitchDirection = FVector2D::ZeroVector;
	void SwitchTargetTriggered(const FInputActionValue& Value);
	void SwitchTargetCompleted(const FInputActionValue& Value);

	void AbilityInputPresses(FGameplayTag InputTag);
	void AbilityInputReleased(FGameplayTag InputTag);

	void PickUpStoneStarted(const FInputActionValue& Value);

	FGenericTeamId PlayerTeamId;
	
};
