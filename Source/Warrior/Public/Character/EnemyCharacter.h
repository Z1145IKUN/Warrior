// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/BaseCharacter.h"
#include "EnemyCharacter.generated.h"

class UEnemyUIComponent;
class UEnemyCombatComponent;
class UWidgetComponent;
class UBoxComponent;

/**
 * 
 */
UCLASS()
class WARRIOR_API AEnemyCharacter : public ABaseCharacter
{
	GENERATED_BODY()

public:
	AEnemyCharacter();

	/***
	 * IPawnCombatInterface
	 */
	virtual UPawnCombatComponent* GetPawnCombatComponent() const override;

	/***
	 * IPawnUIInterface
	 */
	virtual UPawnUIComponent* GetPawnUIComponent() const override;
	virtual UEnemyUIComponent* GetEnemyUIComponent() const override;
	
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat")
	TObjectPtr<UEnemyCombatComponent> EnemyCombatComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat")
	TObjectPtr<UBoxComponent> LeftHandBoxCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat")
	TObjectPtr<UBoxComponent> RightHandBoxCollision;

	UPROPERTY(EditDefaultsOnly,Category="Combat")
	FName LeftHandCollisionBoxAttachBoneName;

	UPROPERTY(EditDefaultsOnly,Category="Combat")
	FName RightHandCollisionBoxAttachBoneName;

	UFUNCTION()
	virtual void OnBodyCollisionBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent,
	                                            AActor* OtherActor,
	                                            UPrimitiveComponent* OtherComp,
	                                            int32 OtherBodyIndex,
	                                            bool bFromSweep,
	                                            const FHitResult& SweepResult);

	virtual void BeginPlay() override;
	
	/***
	 * APawn Interface
	 * Ability system component is Initialize in PossessedBy 
	 */
	virtual void PossessedBy(AController* NewController) override;

#if WITH_EDITOR
	/***
	 * begin UObject Interface
	 */
	virtual void PostEditChangeProperty(struct FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="UI")
	TObjectPtr<UEnemyUIComponent> EnemyUIComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="UI")
	TObjectPtr<UWidgetComponent> WidgetComponent;

private:
	void InitEnemyStartUpData();

public:
	FORCEINLINE UEnemyCombatComponent* GetEnemyCombatComponent() const { return EnemyCombatComponent; };
	FORCEINLINE UBoxComponent* GetLeftHandBoxComponent() const { return LeftHandBoxCollision; };
	FORCEINLINE UBoxComponent* GetRightHandBoxComponent() const { return RightHandBoxCollision; };
};
