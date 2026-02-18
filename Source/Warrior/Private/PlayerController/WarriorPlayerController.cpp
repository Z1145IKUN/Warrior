// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerController/WarriorPlayerController.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "DataAsset/Input/DataAsset_InputConfig.h"
#include "EnhancedInputSubsystems.h"
#include "WarriorGameplayTags.h"
#include "Character/PlayerCharacter.h"
#include "Component/AbilitySystem/WarriorAbilitySystemComponent.h"
#include "Component/Input/WarriorEnhancedInputComponent.h"

AWarriorPlayerController::AWarriorPlayerController()
{
	PlayerTeamId = FGenericTeamId(0);
}

FGenericTeamId AWarriorPlayerController::GetGenericTeamId() const
{
	return PlayerTeamId;
}

void AWarriorPlayerController::BeginPlay()
{
	Super::BeginPlay();
	check(InputConfig);

	UEnhancedInputLocalPlayerSubsystem* LocalPlayerSubsystem = ULocalPlayer::GetSubsystem
		<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	
	check(LocalPlayerSubsystem);

	LocalPlayerSubsystem->AddMappingContext(InputConfig->InputMappingContext, 0);

	PlayerCharacter = CastChecked<APlayerCharacter>(GetCharacter());
}

void AWarriorPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UWarriorEnhancedInputComponent* WarriorEnhancedInputComponent = CastChecked<UWarriorEnhancedInputComponent>(
		InputComponent);

	WarriorEnhancedInputComponent->BindNativeInputAction(InputConfig, WarriorGameplayTags::InputTag_Move,
	                                                     ETriggerEvent::Triggered, this, &ThisClass::Move);
	WarriorEnhancedInputComponent->BindNativeInputAction(InputConfig, WarriorGameplayTags::InputTag_Look,
	                                                     ETriggerEvent::Triggered, this, &ThisClass::Look);

	WarriorEnhancedInputComponent->BindNativeAbilityInputAction(InputConfig, this, &ThisClass::AbilityInputPresses,
	                                                            &AWarriorPlayerController::AbilityInputReleased);

	WarriorEnhancedInputComponent->BindNativeInputAction(InputConfig, WarriorGameplayTags::InputTag_SwitchTarget,
	                                                     ETriggerEvent::Triggered, this,
	                                                     &ThisClass::SwitchTargetTriggered);
	WarriorEnhancedInputComponent->BindNativeInputAction(InputConfig, WarriorGameplayTags::InputTag_SwitchTarget,
	                                                     ETriggerEvent::Completed, this,
	                                                     &ThisClass::SwitchTargetCompleted);

	WarriorEnhancedInputComponent->BindNativeInputAction(InputConfig, WarriorGameplayTags::InputTag_PickUp_Stone,
	                                                     ETriggerEvent::Started, this,
	                                                     &ThisClass::PickUpStoneStarted);
}

void AWarriorPlayerController::AddWeaponMappingContext(UInputMappingContext* MappingContext,int32 Priority)
{

	check(MappingContext);
	
	UEnhancedInputLocalPlayerSubsystem* LocalPlayerSubsystem = ULocalPlayer::GetSubsystem
		<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	
	check(LocalPlayerSubsystem);

	LocalPlayerSubsystem->AddMappingContext(MappingContext, Priority);
	
}

void AWarriorPlayerController::Move(const FInputActionValue& Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();
	const FRotator Rotation = GetControlRotation();
	const FRotator YawRotation(0.f, Rotation.Yaw, 0.f);

	const FVector ForwardDirection = YawRotation.RotateVector(FVector::ForwardVector);
	const FVector RightDirection = YawRotation.RotateVector(FVector::RightVector);

	if (PlayerCharacter)
	{
		PlayerCharacter->AddMovementInput(ForwardDirection, MovementVector.Y);
		PlayerCharacter->AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AWarriorPlayerController::Look(const FInputActionValue& Value)
{
	const FVector2D LookDirection = Value.Get<FVector2D>();

	if (PlayerCharacter)
	{
		if (LookDirection.X != 0.f)
		{
			AddYawInput(LookDirection.X);
		}
		if (LookDirection.Y != 0.f)
		{
			AddPitchInput(LookDirection.Y);
		}
	}
}

void AWarriorPlayerController::SwitchTargetTriggered(const FInputActionValue& Value)
{
	SwitchDirection = Value.Get<FVector2D>();
}

void AWarriorPlayerController::SwitchTargetCompleted(const FInputActionValue& Value)
{
	FGameplayEventData EventData;

	if (SwitchDirection.X >= SwitchingThreshold)
	{
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
			PlayerCharacter,
			WarriorGameplayTags::Player_Event_SwitchTarget_Right,
			EventData);
	}
	if (SwitchDirection.X <= -SwitchingThreshold)
	{
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
			PlayerCharacter,
			WarriorGameplayTags::Player_Event_SwitchTarget_Left,
			EventData);
	}
}

void AWarriorPlayerController::AbilityInputPresses(FGameplayTag InputTag)
{
	check(InputTag.IsValid());
	
	PlayerCharacter->GetPlayerASC()->OnAbilityInputPressed(InputTag);
}

void AWarriorPlayerController::AbilityInputReleased(FGameplayTag InputTag)
{
	PlayerCharacter->GetPlayerASC()->OnAbilityInputReleased(InputTag);
}

void AWarriorPlayerController::PickUpStoneStarted(const FInputActionValue& Value)
{
	FGameplayEventData EventData;
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
		PlayerCharacter,
		WarriorGameplayTags::Player_Event_ConsumeStone,
		EventData);
}
