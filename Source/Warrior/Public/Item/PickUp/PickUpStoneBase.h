// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Item/PickUp/PickUpBase.h"
#include "PickUpStoneBase.generated.h"

class UGameplayEffect;
class UWarriorAbilitySystemComponent;
/**
 * 
 */
UCLASS()
class WARRIOR_API APickUpStoneBase : public APickUpBase
{
	GENERATED_BODY()
public:
	void Consume(UWarriorAbilitySystemComponent* AbilitySystemComponent,int32 ApplyLevel);

protected:
	virtual void OnPickUpCollisionSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent,
	                                                 AActor* OtherActor,
	                                                 UPrimitiveComponent* OtherComp,
	                                                 int32 OtherBodyIndex,
	                                                 bool bFromSweep,
	                                                 const FHitResult& SweepResult) override;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> StoneGameplayEffectClass;

	UFUNCTION(BlueprintImplementableEvent)
	void OnStoneConsumed();
};
