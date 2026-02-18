// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WarriorUserWidgetBase.generated.h"

class UEnemyUIComponent;
class UPlayerUIComponent;
/**
 * 
 */
UCLASS()
class WARRIOR_API UWarriorUserWidgetBase : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintImplementableEvent)
	void OnPlayerUIComponentInitialized(UPlayerUIComponent* OwningPlayerUIComponent);

	UFUNCTION(BlueprintImplementableEvent)
	void OnEnemyUIComponentInitialized(UEnemyUIComponent* EnemyUIComponent);
	

public:
	UFUNCTION(BlueprintCallable)
	void InitEnemyCreatedWidget(AActor* OwningEnemyCharacter);
};
