// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimInstance/Player/PlayerAnimInstance.h"

#include "Character/PlayerCharacter.h"

void UPlayerAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	if (OwningCharacter)
	{
		OwningPlayerCharacter = Cast<APlayerCharacter>(OwningCharacter);
	}
}

void UPlayerAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaTime)
{
	Super::NativeThreadSafeUpdateAnimation(DeltaTime);

	if (bHasAcceleration)
	{
		HasSpentTime = 0.f;
		bShouldEnterRelaxState = false;
	}
	else
	{
		HasSpentTime += DeltaTime;
		if (HasSpentTime >= bShouldEnterRelaxTime)
		{
			bShouldEnterRelaxState = true;
		}
	}
	
}
