// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AnimInstance/CharacterAnimInstance.h"
#include "PlayerAnimInstance.generated.h"

class APlayerCharacter;
/**
 * 
 */
UCLASS()
class WARRIOR_API UPlayerAnimInstance : public UCharacterAnimInstance
{
	GENERATED_BODY()
public:
	virtual void NativeInitializeAnimation() override;
	
	virtual void NativeThreadSafeUpdateAnimation(float DeltaTime) override;

private:
	UPROPERTY(BlueprintReadOnly,VisibleDefaultsOnly,Category="AnimData|Player",meta=(AllowPrivateAccess=true))
	TObjectPtr<APlayerCharacter> OwningPlayerCharacter;
	
	UPROPERTY(BlueprintReadOnly,VisibleDefaultsOnly,Category="AnimData|Player",meta=(AllowPrivateAccess=true))
	bool bShouldEnterRelaxState;

	UPROPERTY(EditDefaultsOnly,BlueprintReadWrite,Category="AnimData|Player",meta=(AllowPrivateAccess=true))
	float bShouldEnterRelaxTime = 5.f;

	float HasSpentTime;
};
