// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AnimInstance/AnimInstanceBase.h"
#include "PlayerLinkedAnimLayer.generated.h"

class UPlayerAnimInstance;
/**
 * 
 */
UCLASS()
class WARRIOR_API UPlayerLinkedAnimLayer : public UAnimInstanceBase
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintPure,meta=(BlueprintThreadSafe))
	UPlayerAnimInstance* GetPlayerAnimInstance() const;
};
