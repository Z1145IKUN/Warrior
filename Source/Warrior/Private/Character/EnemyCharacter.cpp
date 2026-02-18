// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/EnemyCharacter.h"

#include "WarriorFunctionLibrary.h"
#include "Component/Combat/EnemyCombatComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/AssetManager.h"
#include "DataAsset/StartUp/DataAsset_EnemyStartUp.h"
#include "Component/UI/EnemyUIComponent.h"
#include "Components/BoxComponent.h"
#include "Components/WidgetComponent.h"
#include "GameModeBase/WarriorGameModeBase.h"
#include "Widget/WarriorUserWidgetBase.h"

AEnemyCharacter::AEnemyCharacter()
{
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bUseControllerDesiredRotation = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 180.f, 0.f);
	GetCharacterMovement()->MaxWalkSpeed = 300.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 1000.f;

	EnemyCombatComponent = CreateDefaultSubobject<UEnemyCombatComponent>("EnemyCombatComponent");
	
	EnemyUIComponent = CreateDefaultSubobject<UEnemyUIComponent>("EnemyUIComponent");

	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>("WidgetComponent");
	WidgetComponent->SetupAttachment(GetMesh());

	LeftHandBoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("LeftHandBoxCollision"));
	LeftHandBoxCollision->SetupAttachment(GetMesh());
	LeftHandBoxCollision->SetCollisionEnabled(ECollisionEnabled::Type::NoCollision);
	LeftHandBoxCollision->OnComponentBeginOverlap.AddUniqueDynamic(this,&ThisClass::OnBodyCollisionBoxBeginOverlap);

	RightHandBoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("RightHandBoxCollision"));
	RightHandBoxCollision->SetupAttachment(GetMesh());
	RightHandBoxCollision->SetCollisionEnabled(ECollisionEnabled::Type::NoCollision);
	RightHandBoxCollision->OnComponentBeginOverlap.AddUniqueDynamic(this,&ThisClass::OnBodyCollisionBoxBeginOverlap);
}

UPawnCombatComponent* AEnemyCharacter::GetPawnCombatComponent() const
{
	return EnemyCombatComponent;
}

UPawnUIComponent* AEnemyCharacter::GetPawnUIComponent() const
{
	return EnemyUIComponent;
}

UEnemyUIComponent* AEnemyCharacter::GetEnemyUIComponent() const
{
	return EnemyUIComponent;
}

void AEnemyCharacter::OnBodyCollisionBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (APawn* HitPawn = Cast<APawn>(OtherActor))
	{
		if (UWarriorFunctionLibrary::IsTargetPawnHostile(this, HitPawn))
		{
			EnemyCombatComponent->OnHitTargetActor(HitPawn);
		}
	}
}

void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (UWarriorUserWidgetBase* UserWidget = Cast<UWarriorUserWidgetBase>(WidgetComponent->GetUserWidgetObject()))
	{
		UserWidget->InitEnemyCreatedWidget(this);
	}
	
}

void AEnemyCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	InitEnemyStartUpData();
}

#if WITH_EDITOR
void AEnemyCharacter::PostEditChangeProperty(struct FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	if (PropertyChangedEvent.GetMemberPropertyName() == GET_MEMBER_NAME_CHECKED(
		ThisClass, LeftHandCollisionBoxAttachBoneName))
	{
		LeftHandBoxCollision->AttachToComponent(GetMesh(),
		                                        FAttachmentTransformRules::SnapToTargetNotIncludingScale,
		                                        LeftHandCollisionBoxAttachBoneName);
	}

	if (PropertyChangedEvent.GetMemberPropertyName() == GET_MEMBER_NAME_CHECKED(
		ThisClass, RightHandCollisionBoxAttachBoneName))
	{
		RightHandBoxCollision->AttachToComponent(GetMesh(),
												FAttachmentTransformRules::SnapToTargetNotIncludingScale,
												RightHandCollisionBoxAttachBoneName);
	}
}
#endif

void AEnemyCharacter::InitEnemyStartUpData()
{
	if (StartUpDataAsset.IsNull())
	{
		return;
	}

	int32 AbilityApplyLevel = 1;
	if (AWarriorGameModeBase* BaseGameMode = GetWorld()->GetAuthGameMode<AWarriorGameModeBase>())
	{
		switch (BaseGameMode->GetGameDifficulty())
		{
		case EWarriorDifficulty::Easy:
			AbilityApplyLevel = 1;
			break;
		case EWarriorDifficulty::Normal:
			AbilityApplyLevel = 2;
			break;
		case EWarriorDifficulty::Hard:
			AbilityApplyLevel = 3;
			break;
		case EWarriorDifficulty::VeryHard:
			AbilityApplyLevel = 4;
			break;
		default:
			break;
		}
	}
	
	UAssetManager::GetStreamableManager().RequestAsyncLoad(
		StartUpDataAsset.ToSoftObjectPath(),
		FStreamableDelegate::CreateLambda(
			[this,AbilityApplyLevel]()
			{
				if (UDataAsset_StartUpBase* LoadedData = StartUpDataAsset.Get())
				{
					LoadedData->GiveToAbilitySystemComponent(AbilitySystemComponent, AbilityApplyLevel);
				}
			}
		)
	);
}
