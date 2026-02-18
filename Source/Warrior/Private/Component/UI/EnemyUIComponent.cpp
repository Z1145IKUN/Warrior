// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/UI/EnemyUIComponent.h"
#include "Widget/WarriorUserWidgetBase.h"

void UEnemyUIComponent::RegisterEnemyDrawnWidget(UWarriorUserWidgetBase* InWidgetToRegister)
{
	EnemyDrawnWidgets.Add(InWidgetToRegister);
}

void UEnemyUIComponent::RemoveEnemyDrawnWidget()
{
	if (EnemyDrawnWidgets.IsEmpty()) return;

	for (UWarriorUserWidgetBase* DrawnWidget : EnemyDrawnWidgets)
	{
		if (DrawnWidget)
		{
			DrawnWidget->RemoveFromParent();
		}
	}

	EnemyDrawnWidgets.Empty();
}
