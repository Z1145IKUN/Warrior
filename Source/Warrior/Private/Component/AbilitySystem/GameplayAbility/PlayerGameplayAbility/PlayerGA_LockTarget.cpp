// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/AbilitySystem/GameplayAbility/PlayerGameplayAbility/PlayerGA_LockTarget.h"

#include "EnhancedInputSubsystems.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Character/PlayerCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Widget/WarriorUserWidgetBase.h"
#include "PlayerController/WarriorPlayerController.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Blueprint/WidgetTree.h"
#include "Components/SizeBox.h"
#include "WarriorFunctionLibrary.h"
#include "WarriorGameplayTags.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"

void UPlayerGA_LockTarget::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                           const FGameplayAbilityActorInfo* ActorInfo,
                                           const FGameplayAbilityActivationInfo ActivationInfo,
                                           const FGameplayEventData* TriggerEventData)
{
	TryLockTarget();
	InitLockTargetMovement();
	InitLockTargetMappingContext();

	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

void UPlayerGA_LockTarget::EndAbility(const FGameplayAbilitySpecHandle Handle,
                                      const FGameplayAbilityActorInfo* ActorInfo,
                                      const FGameplayAbilityActivationInfo ActivationInfo,
                                      bool bReplicateEndAbility, bool bWasCancelled)
{
	ResetLockTargetMovement();
	ResetLockTargetMappingContext();
	ClearUp();
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UPlayerGA_LockTarget::TryLockTarget()
{
	GetAvailableActorToLock();

	if (AvailableActorToLock.IsEmpty())
	{
		CancelLockTargetAbility();
	}
	CurrentLockActor = GetNearestActorFromAvailableActors(AvailableActorToLock);

	if (CurrentLockActor)
	{
		DrawLockTargetWidget();
		SetLockTargetWidgetPosition();
	}
	else
	{
		CancelLockTargetAbility();
	}
}

void UPlayerGA_LockTarget::GetAvailableActorToLock()
{
	AvailableActorToLock.Empty();

	TArray<FHitResult> HitResults;

	UKismetSystemLibrary::BoxTraceMultiForObjects(
		GetPlayerCharacterFromActorInfo(),
		GetPlayerCharacterFromActorInfo()->GetActorLocation(),
		GetPlayerCharacterFromActorInfo()->GetActorLocation() + GetPlayerCharacterFromActorInfo()->
		GetActorForwardVector() * TraceDistance,
		TraceBoxSize / 2.f,
		GetPlayerCharacterFromActorInfo()->GetActorForwardVector().ToOrientationRotator(),
		BoxTraceChannel,
		false,
		TArray<AActor*>(),
		bShowPersistentDebugShape ? EDrawDebugTrace::Persistent : EDrawDebugTrace::None,
		HitResults,
		true
	);

	for (const FHitResult& HitResult : HitResults)
	{
		if (AActor* HitActor = HitResult.GetActor())
		{
			if (HitActor != GetPlayerCharacterFromActorInfo())
			{
				AvailableActorToLock.AddUnique(HitActor);
			}
		}
	}
}

void UPlayerGA_LockTarget::CancelLockTargetAbility()
{
	CancelAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), true);
}

void UPlayerGA_LockTarget::ClearUp()
{
	AvailableActorToLock.Empty();
	CurrentLockActor = nullptr;
	if (DrawnLockTargetWidget)
	{
		DrawnLockTargetWidget->RemoveFromParent();
	}
	DrawnLockTargetWidget = nullptr;

	LockTargetWidgetSize = FVector2D::ZeroVector;

	CachedMaxWalkSpeed = 0.f;
}

AActor* UPlayerGA_LockTarget::GetNearestActorFromAvailableActors(const TArray<AActor*>& AvailableActors)
{
	float NearestDistance = 0.f;
	return UGameplayStatics::FindNearestActor(GetPlayerCharacterFromActorInfo()->GetActorLocation(),
	                                          AvailableActors,
	                                          NearestDistance);
}

void UPlayerGA_LockTarget::GetAvailableActorsAroundTarget(TArray<AActor*>& LeftActors, TArray<AActor*>& RightActors)
{
	if (!CurrentLockActor || AvailableActorToLock.IsEmpty())
	{
		CancelLockTargetAbility();
		return;
	}
	const FVector PlayerLocation = GetPlayerCharacterFromActorInfo()->GetActorLocation();
	const FVector PlayerToCurrentNormalized = (CurrentLockActor->GetActorLocation() - PlayerLocation).GetSafeNormal();

	for (AActor* AvailableActor : AvailableActorToLock)
	{
		if (!AvailableActor || AvailableActor == CurrentLockActor) continue;

		const FVector PlayerToAvailableNormalized = (AvailableActor->GetActorLocation() - PlayerLocation).
			GetSafeNormal();

		const FVector CrossResult = FVector::CrossProduct(PlayerToCurrentNormalized, PlayerToAvailableNormalized);

		if (CrossResult.Z > 0.f)
		{
			RightActors.AddUnique(AvailableActor);
		}
		else
		{
			LeftActors.AddUnique(AvailableActor);
		}
	}
}

void UPlayerGA_LockTarget::DrawLockTargetWidget()
{
	if (!DrawnLockTargetWidget)
	{
		check(LockTargetWidgetClass);
		DrawnLockTargetWidget = CreateWidget<UWarriorUserWidgetBase>(GetPlayerControllerFromActorInfo(),
		                                                             LockTargetWidgetClass);
		check(DrawnLockTargetWidget);
		DrawnLockTargetWidget->AddToViewport();
	}
}

void UPlayerGA_LockTarget::SetLockTargetWidgetPosition()
{
	if (!DrawnLockTargetWidget || !CurrentLockActor)
	{
		CancelLockTargetAbility();
		return;
	}

	FVector2D ScreenPosition;
	UWidgetLayoutLibrary::ProjectWorldLocationToWidgetPosition(
		GetPlayerControllerFromActorInfo(),
		CurrentLockActor->GetActorLocation(),
		ScreenPosition,
		true
	);

	if (LockTargetWidgetSize == FVector2D::ZeroVector)
	{
		DrawnLockTargetWidget->WidgetTree->ForEachWidget(
			[this](UWidget* FoundWidget)
			{
				if (USizeBox* FoundSizeBox = Cast<USizeBox>(FoundWidget))
				{
					LockTargetWidgetSize.X = FoundSizeBox->GetWidthOverride();
					LockTargetWidgetSize.Y = FoundSizeBox->GetHeightOverride();
				}
			});
	}
	//放中间
	ScreenPosition -= (LockTargetWidgetSize / 2.f);

	DrawnLockTargetWidget->SetPositionInViewport(ScreenPosition, false);
}

void UPlayerGA_LockTarget::OnLockTargetTick(float DeltaTime)
{
	if (!CurrentLockActor ||
		UWarriorFunctionLibrary::Native_DoesActorHasGameplayTag(CurrentLockActor,
		                                                        WarriorGameplayTags::Shared_Status_Dead)
		|| UWarriorFunctionLibrary::Native_DoesActorHasGameplayTag(GetPlayerCharacterFromActorInfo(),
		                                                           WarriorGameplayTags::Shared_Status_Dead))
	{
		CancelLockTargetAbility();
		return;
	}
	SetLockTargetWidgetPosition();

	const bool bShouldOverrideRotation =
		!UWarriorFunctionLibrary::Native_DoesActorHasGameplayTag(GetPlayerCharacterFromActorInfo(),
		                                                         WarriorGameplayTags::Player_Status_Rolling)
		&&
		!UWarriorFunctionLibrary::Native_DoesActorHasGameplayTag(GetPlayerCharacterFromActorInfo(),
		                                                         WarriorGameplayTags::Player_Status_Blocking);

	if (bShouldOverrideRotation)
	{
		FRotator LookAtRot = UKismetMathLibrary::FindLookAtRotation(
			GetPlayerCharacterFromActorInfo()->GetActorLocation(),
			CurrentLockActor->GetActorLocation());
		LookAtRot -=FRotator(LockTargetCameraOffsetDistance,0.f,0.f);

		const FRotator CurrentControllerRot = GetPlayerControllerFromActorInfo()->GetControlRotation();
		const FRotator TargetRot = FMath::RInterpTo(CurrentControllerRot, LookAtRot, DeltaTime,
		                                            LockTargetRotationInterpSpeed);

		GetPlayerControllerFromActorInfo()->SetControlRotation(
			FRotator(TargetRot.Pitch, TargetRot.Yaw, 0.f));
		GetPlayerCharacterFromActorInfo()->SetActorRotation(FRotator(0.f, TargetRot.Yaw, 0.f));
	}
}

void UPlayerGA_LockTarget::InitLockTargetMovement()
{
	CachedMaxWalkSpeed = GetPlayerCharacterFromActorInfo()->GetCharacterMovement()->MaxWalkSpeed;

	GetPlayerCharacterFromActorInfo()->GetCharacterMovement()->MaxWalkSpeed = LockTargetMaxWalkSpeed;
}

void UPlayerGA_LockTarget::ResetLockTargetMovement()
{
	if (CachedMaxWalkSpeed > 0.f)
	{
		GetPlayerCharacterFromActorInfo()->GetCharacterMovement()->MaxWalkSpeed = CachedMaxWalkSpeed;
	}
}

void UPlayerGA_LockTarget::InitLockTargetMappingContext()
{
	check(SwitchTargetMappingContext);

	const ULocalPlayer* LocalPlayer = GetPlayerControllerFromActorInfo()->GetLocalPlayer();

	UEnhancedInputLocalPlayerSubsystem* EnhancedInputLocalPlayerSubsystem = ULocalPlayer::GetSubsystem
		<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);
	check(EnhancedInputLocalPlayerSubsystem);

	EnhancedInputLocalPlayerSubsystem->AddMappingContext(SwitchTargetMappingContext, 2);
}

void UPlayerGA_LockTarget::ResetLockTargetMappingContext()
{
	if (!GetPlayerControllerFromActorInfo())
	{
		return;
	}

	const ULocalPlayer* LocalPlayer = GetPlayerControllerFromActorInfo()->GetLocalPlayer();

	UEnhancedInputLocalPlayerSubsystem* EnhancedInputLocalPlayerSubsystem = ULocalPlayer::GetSubsystem
		<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);
	check(EnhancedInputLocalPlayerSubsystem);

	EnhancedInputLocalPlayerSubsystem->RemoveMappingContext(SwitchTargetMappingContext);
}

void UPlayerGA_LockTarget::SwitchTarget(const FGameplayTag& SwitchDirectionTag)
{
	GetAvailableActorToLock();

	TArray<AActor*> LeftActors;
	TArray<AActor*> RightActors;
	AActor* NewLockTarget = nullptr;
	GetAvailableActorsAroundTarget(LeftActors, RightActors);

	if (SwitchDirectionTag == WarriorGameplayTags::Player_Event_SwitchTarget_Left)
	{
		NewLockTarget = GetNearestActorFromAvailableActors(LeftActors);
	}
	else
	{
		NewLockTarget = GetNearestActorFromAvailableActors(RightActors);
	}

	if (NewLockTarget)
	{
		CurrentLockActor = NewLockTarget;
	}
}
