// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimInstance/Player/PlayerLinkedAnimLayer.h"
#include "AnimInstance/Player/PlayerAnimInstance.h"

UPlayerAnimInstance* UPlayerLinkedAnimLayer::GetPlayerAnimInstance() const
{
	return Cast<UPlayerAnimInstance>(GetOwningComponent()->GetAnimInstance());
} 