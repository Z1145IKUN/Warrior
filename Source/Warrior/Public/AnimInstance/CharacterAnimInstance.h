// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AnimInstance/AnimInstanceBase.h"
#include "CharacterAnimInstance.generated.h"

class ABaseCharacter;
class UCharacterMovementComponent;
/**
 * 
 */
UCLASS()
class WARRIOR_API UCharacterAnimInstance : public UAnimInstanceBase
{
	GENERATED_BODY()

public:
	virtual void NativeInitializeAnimation() override;
	
	virtual void NativeThreadSafeUpdateAnimation(float DeltaTime) override;

protected:
	UPROPERTY(BlueprintReadOnly,VisibleDefaultsOnly,Category="AnimData|Character")
	TObjectPtr<ABaseCharacter> OwningCharacter;

	UPROPERTY(BlueprintReadOnly,VisibleDefaultsOnly,Category="AnimData|Character")
	TObjectPtr<UCharacterMovementComponent> MovementComponent;

	UPROPERTY(BlueprintReadOnly,VisibleDefaultsOnly,Category="AnimData|Character")
	float GroundSpeed;

	UPROPERTY(BlueprintReadOnly,VisibleDefaultsOnly,Category="AnimData|Character")
	bool bHasAcceleration;

	UPROPERTY(BlueprintReadOnly,VisibleDefaultsOnly,Category="AnimData|Character")
	float LocomotionDirection;
};
