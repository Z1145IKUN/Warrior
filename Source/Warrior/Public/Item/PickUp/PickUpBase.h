// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PickUpBase.generated.h"

class USphereComponent;

UCLASS()
class WARRIOR_API APickUpBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APickUpBase();

protected:
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="PickUp Interaction")
	TObjectPtr<USphereComponent> PickUpCollisionSphere;

	UFUNCTION()
	virtual void OnPickUpCollisionSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent,
	                                                 AActor* OtherActor,
	                                                 UPrimitiveComponent* OtherComp,
	                                                 int32 OtherBodyIndex,
	                                                 bool bFromSweep,
	                                                 const FHitResult& SweepResult);
	

};
