// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimInstance/AnimInstanceBase.h"
#include "WarriorFunctionLibrary.h"

bool UAnimInstanceBase::DoesOwnerHaveTag(FGameplayTag Tag) const
{
	if (APawn* OwningPawn = TryGetPawnOwner())
	{
		return UWarriorFunctionLibrary::Native_DoesActorHasGameplayTag(OwningPawn,Tag);
	}
	return false;
}
