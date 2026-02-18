// Fill out your copyright notice in the Description page of Project Settings.


#include "Widget/WarriorUserWidgetBase.h"

#include "Component/UI/PlayerUIComponent.h"
#include "Interface/PawnUIInterface.h"

void UWarriorUserWidgetBase::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IPawnUIInterface* PawnUIInterface = Cast<IPawnUIInterface>(GetOwningPlayerPawn()))
	{
		if (UPlayerUIComponent* PlayerUIComponent = PawnUIInterface->GetPlayerUIComponent())
		{
			OnPlayerUIComponentInitialized(PlayerUIComponent);
		}
	}
}

void UWarriorUserWidgetBase::InitEnemyCreatedWidget(AActor* OwningEnemyCharacter)
{
	if (IPawnUIInterface* PawnUIInterface = Cast<IPawnUIInterface>(OwningEnemyCharacter))
	{
		UEnemyUIComponent* EnemyUIComponent = PawnUIInterface->GetEnemyUIComponent();

		check(EnemyUIComponent)
		if (EnemyUIComponent)
		{
			OnEnemyUIComponentInitialized(EnemyUIComponent);
		}
	}
}
