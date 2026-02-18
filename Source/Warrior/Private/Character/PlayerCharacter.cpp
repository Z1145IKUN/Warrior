// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/PlayerCharacter.h"

#include "Camera/CameraComponent.h"
#include "Component/Combat/PlayerCombatComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "DataAsset/StartUp/DataAsset_StartUpBase.h"
#include "GameFramework/SpringArmComponent.h"
#include "Component/UI/PlayerUIComponent.h"
#include "GameModeBase/WarriorGameModeBase.h"

APlayerCharacter::APlayerCharacter()
{
	GetCapsuleComponent()->InitCapsuleSize(42.f,96.f);
	
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	
	SpringArm = CreateDefaultSubobject<USpringArmComponent>("SpringArm");
	SpringArm->SetupAttachment(GetRootComponent());
	SpringArm->TargetArmLength = 400.0f;
	SpringArm->SocketOffset = FVector(0.f,55.f,65.f);
	SpringArm->bUsePawnControlRotation = true;
	
	Camera = CreateDefaultSubobject<UCameraComponent>("Camera");
	Camera->SetupAttachment(SpringArm);
	Camera->bUsePawnControlRotation = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f,500.0f,0.0f);
	GetCharacterMovement()->MaxWalkSpeed = 400.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;

	PlayerCombatComponent = CreateDefaultSubobject<UPlayerCombatComponent>("PlayerCombatComponent");
	
	PlayerUIComponent = CreateDefaultSubobject<UPlayerUIComponent>("PlayerUIComponent");

	
	
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void APlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (!StartUpDataAsset.IsNull())
	{
		if (UDataAsset_StartUpBase* LoadData = StartUpDataAsset.LoadSynchronous())
		{
			int32 AbilityApplyLevel = 1;
			if (AWarriorGameModeBase* BaseGameMode = GetWorld()->GetAuthGameMode<AWarriorGameModeBase>())
			{
				switch (BaseGameMode->GetGameDifficulty())
				{
				case EWarriorDifficulty::Easy:
					AbilityApplyLevel = 4;
					break;
				case EWarriorDifficulty::Normal:
					AbilityApplyLevel = 3;
					break;
				case EWarriorDifficulty::Hard:
					AbilityApplyLevel = 2;
					break;
				case EWarriorDifficulty::VeryHard:
					AbilityApplyLevel = 1;
					break;
				default:
					break;
				}
			}

			LoadData->GiveToAbilitySystemComponent(AbilitySystemComponent, AbilityApplyLevel);
		}
	}
}

UPawnCombatComponent* APlayerCharacter::GetPawnCombatComponent() const
{
	return PlayerCombatComponent;
}

UPawnUIComponent* APlayerCharacter::GetPawnUIComponent() const
{
	return PlayerUIComponent;
}

UPlayerUIComponent* APlayerCharacter::GetPlayerUIComponent() const
{
	return PlayerUIComponent;
}
