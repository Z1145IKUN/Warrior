// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayEffectTypes.h"
#include "WarriorProjectileBase.generated.h"

struct FGameplayEventData;
struct FGameplayEffectSpecHandle;
class UBoxComponent;
class UNiagaraComponent;
class UProjectileMovementComponent;
class APlayerCharacter;

UENUM(BlueprintType)
enum class EProjectileDamagePolicy: uint8
{
	OnHit,
	OnBeginOverlap
};

UCLASS()
class WARRIOR_API AWarriorProjectileBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWarriorProjectileBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleDefaultsOnly,BlueprintReadOnly,Category="Projectile")
	TObjectPtr<UBoxComponent> BoxComponent;

	UPROPERTY(VisibleDefaultsOnly,BlueprintReadOnly,Category="Projectile")
	TObjectPtr<UNiagaraComponent> NiagaraComponent;

	UPROPERTY(VisibleDefaultsOnly,BlueprintReadOnly,Category="Projectile")
	TObjectPtr<UProjectileMovementComponent> ProjectileMovementComponent;

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="Projectile")
	EProjectileDamagePolicy DamagePolicy=EProjectileDamagePolicy::OnHit;

	UPROPERTY(BlueprintReadOnly,Category="Projectile",meta=(ExposeOnSpawn = "true"))
	FGameplayEffectSpecHandle ProjectileEffectSpecHandle;
	
	UPROPERTY()
	TObjectPtr<APlayerCharacter> PlayerCharacterRef;

	UFUNCTION()
	virtual void OnProjectileHit(UPrimitiveComponent* HitComponent,
	                             AActor* OtherActor,
	                             UPrimitiveComponent* OtherComp,
	                             FVector NormalImpulse,
	                             const FHitResult& Hit);

	UFUNCTION()
	virtual void OnProjectileBeginOverlap(UPrimitiveComponent* OverlappedComponent,
	                                      AActor* OtherActor,
	                                      UPrimitiveComponent* OtherComp,
	                                      int32 OtherBodyIndex,
	                                      bool bFromSweep,
	                                      const FHitResult& SweepResult);
	
	UFUNCTION(BlueprintImplementableEvent)
	void OnProjectileHitFx(const FVector& HitLocation);

private:
	void HandleApplyProjectileDamage(APawn* InHitPawn,const FGameplayEventData& EventData);

	
	TArray<TObjectPtr<AActor>> OverlappedActors;
};
