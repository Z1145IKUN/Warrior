// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PawnExtensionComponentBase.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class WARRIOR_API UPawnExtensionComponentBase : public UActorComponent
{
	GENERATED_BODY()

protected:
	/***
	 * GetOwningPawn
	 */
	template<class T>
	T* GetOwningPawn() const;

	APawn* GetOwningPawn() const
	{
		return GetOwningPawn<APawn>();
	}

	/***
	 * Get Owning Controller
	 */
	template<class T>
	AController* GetOwningController() const;
};

template <class T>
T* UPawnExtensionComponentBase::GetOwningPawn() const
{
	static_assert(TPointerIsConvertibleFromTo<T,APawn>::Value,"T must have cast from APawn");
	return CastChecked<T>(GetOwner());
}

template <class T>
AController* UPawnExtensionComponentBase::GetOwningController() const
{
	static_assert(TPointerIsConvertibleFromTo<T,AController>::Value,"T must have cast from AController");
	return GetOwningPawn<APawn>()->GetController<T>();
}
