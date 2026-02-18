 // Fill out your copyright notice in the Description page of Project Settings.


#include "WarriorFunctionLibrary.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Component/AbilitySystem/WarriorAbilitySystemComponent.h"
#include "Interface/PawnCombatInterface.h"
#include "Component/Combat/PawnCombatComponent.h"
#include "GenericTeamAgentInterface.h"
#include "ScalableFloat.h"
#include "WarriorGameplayTags.h"
#include "GameInstance/WarriorGameInstance.h"
#include "Kismet/KismetMathLibrary.h"
#include "WarriorTypes/WarriorCountDownAction.h"
#include "Kismet/GameplayStatics.h"
#include "SaveGame/WarriorSaveGame.h"

 UWarriorAbilitySystemComponent* UWarriorFunctionLibrary::Native_GetWarriorAbilitySystemComponentFromActor(AActor* Actor)
{
	check(Actor);

	return CastChecked<UWarriorAbilitySystemComponent>
	(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Actor));
}

void UWarriorFunctionLibrary::AddGameplayTagToActor(AActor* Actor, FGameplayTag Tag)
{
	UWarriorAbilitySystemComponent* ASC = Native_GetWarriorAbilitySystemComponentFromActor(Actor);

	if (!ASC->HasMatchingGameplayTag(Tag))
	{
		ASC->AddLooseGameplayTag(Tag);
	}
}

void UWarriorFunctionLibrary::RemoveGameplayTagFromActor(AActor* Actor, FGameplayTag Tag)
{
	UWarriorAbilitySystemComponent* ASC = Native_GetWarriorAbilitySystemComponentFromActor(Actor);

	if (ASC->HasMatchingGameplayTag(Tag))
	{
		ASC->RemoveLooseGameplayTag(Tag);
	}
}

bool UWarriorFunctionLibrary::Native_DoesActorHasGameplayTag(AActor* Actor, FGameplayTag Tag)
{
	UWarriorAbilitySystemComponent* ASC = Native_GetWarriorAbilitySystemComponentFromActor(Actor);

	return ASC->HasMatchingGameplayTag(Tag);
}

void UWarriorFunctionLibrary::DoesActorHasGameplayTag(AActor* Actor, FGameplayTag Tag, EWarriorConfirmType& ConfirmType)
{
	ConfirmType = Native_DoesActorHasGameplayTag(Actor, Tag) ? EWarriorConfirmType::Yes : EWarriorConfirmType::No; 
}

UPawnCombatComponent* UWarriorFunctionLibrary::Native_GetPawnCombatComponentFromActor(AActor* Actor)
{
	check(Actor);

	if (IPawnCombatInterface* Interface = Cast<IPawnCombatInterface>(Actor))
	{
		return Interface->GetPawnCombatComponent();
	}
	return nullptr;
}

UPawnCombatComponent* UWarriorFunctionLibrary::GetPawnCombatComponentFromActor(AActor* Actor,EWarriorValidType& ValidType)
{
	UPawnCombatComponent* CombatComponent = Native_GetPawnCombatComponentFromActor(Actor);

	ValidType = CombatComponent? EWarriorValidType::Valid : EWarriorValidType::Invalid;

	return CombatComponent;
}

bool UWarriorFunctionLibrary::IsTargetPawnHostile(APawn* QueryPawn, APawn* TargetPawn)
{
	check(QueryPawn&&TargetPawn);
	
	IGenericTeamAgentInterface* QueryTeamAgent = Cast<IGenericTeamAgentInterface>(QueryPawn->GetController());
	IGenericTeamAgentInterface* TargetTeamAgent = Cast<IGenericTeamAgentInterface>(TargetPawn->GetController());

	if (QueryTeamAgent && TargetTeamAgent)
	{
		return QueryTeamAgent->GetGenericTeamId() != TargetTeamAgent->GetGenericTeamId();
	}
	return false;
}

float UWarriorFunctionLibrary::GetScalableFloatAtLevel(const FScalableFloat& ScalableFloat, int32 Level)
{
	return ScalableFloat.GetValueAtLevel(Level);
}

FGameplayTag UWarriorFunctionLibrary::ComputeHitReactDirectionTag(AActor* AttackActor, AActor* VictimActor,
                                                                  float& OutAngle)
{
	check(AttackActor&&VictimActor);

	const FVector VictimForward = VictimActor->GetActorForwardVector();
	const FVector VictimToAttackNormalized = (AttackActor->GetActorLocation() - VictimActor->GetActorLocation()).
		GetSafeNormal();
	
	//计算两个向量之间的点积结果，这两个向量都单位化了
	const float DotResult = FVector::DotProduct(VictimForward, VictimToAttackNormalized);
	//将点积结果转换为实际角度（单位：度）,反余弦函数
	OutAngle = UKismetMathLibrary::DegAcos(DotResult);
	//计算两个向量 VictimForward 和 VictimToAttackNormalized 的叉积。
	const FVector CrossResult = FVector::CrossProduct(VictimForward,VictimToAttackNormalized);

	if (CrossResult.Z < 0.f)
	{
		OutAngle = -OutAngle;	
	}

	if (OutAngle >= -45.f && OutAngle <= 45.f)
	{
		return WarriorGameplayTags::Shared_Status_HitReact_Front;
	}
	else if (OutAngle < -45.f && OutAngle >= -135.f)
	{
		return WarriorGameplayTags::Shared_Status_HitReact_Left;
	}
	else if (OutAngle < -135.f || OutAngle > 135.f)
	{
		return WarriorGameplayTags::Shared_Status_HitReact_Back;
	}
	else if (OutAngle > 45.f && OutAngle <= 135.f)
	{
		return WarriorGameplayTags::Shared_Status_HitReact_Right;
	}
	return WarriorGameplayTags::Shared_Status_HitReact_Front;
}

bool UWarriorFunctionLibrary::IsValidBlock(AActor* AttackActor, AActor* VictimActor)
{
	check(AttackActor && VictimActor);
	const float DotResult = FVector::DotProduct(AttackActor->GetActorForwardVector(), VictimActor->GetActorForwardVector());
	return DotResult < -0.5;
}

 bool UWarriorFunctionLibrary::ApplyGameplayEffectSpecHandleToTargetActor(AActor* InInstigator, AActor* VictimActor,
	 const FGameplayEffectSpecHandle& InEffectSpecHandle)
 {
	UWarriorAbilitySystemComponent* InstigatorACS = Native_GetWarriorAbilitySystemComponentFromActor(InInstigator);
	UWarriorAbilitySystemComponent* VictimASC = Native_GetWarriorAbilitySystemComponentFromActor(VictimActor);

	FActiveGameplayEffectHandle ActiveGameplayEffectHandle = InstigatorACS->ApplyGameplayEffectSpecToTarget(
		*InEffectSpecHandle.Data,
		VictimASC);

	return ActiveGameplayEffectHandle.WasSuccessfullyApplied();
 }

 void UWarriorFunctionLibrary::CountDown(const UObject* WorldContextObject,
                                         float TotalTime,
                                         float UpdateInterval,
                                         float& OutRemainingTime,
                                         EWarriorCountDownActionInput CountDownActionInput,
                                         UPARAM(DisplayName="Output")EWarriorCountDownActionOutput& CountDownActionOutput,
                                         FLatentActionInfo LatentActionInfo)
 {
	UWorld* World = nullptr;
	if (GEngine)
	{
		World = GEngine->GetWorldFromContextObject(WorldContextObject,EGetWorldErrorMode::LogAndReturnNull);
	}

	if (!World)
	{
		return;
	}

	FLatentActionManager& LatentActionManager = World->GetLatentActionManager();
	FWarriorCountDownAction* FoundAction = LatentActionManager.FindExistingAction<FWarriorCountDownAction>(
		LatentActionInfo.CallbackTarget, LatentActionInfo.UUID);

 	if (CountDownActionInput==EWarriorCountDownActionInput::Start)
 	{
	    if (!FoundAction)
	    {
		    LatentActionManager.AddNewAction(
			    LatentActionInfo.CallbackTarget,
			    LatentActionInfo.UUID,
			    new FWarriorCountDownAction(TotalTime, UpdateInterval, OutRemainingTime, CountDownActionOutput,
			                                LatentActionInfo));
	    }
 	}

 	if (CountDownActionInput==EWarriorCountDownActionInput::Cancel)
 	{
 		if (FoundAction)
 		{
 			FoundAction->CancelAction();
 		}
 	}
 }

 UWarriorGameInstance* UWarriorFunctionLibrary::GetWarriorGameInstance(const UObject* WorldContextObject)
 {
 	if (GEngine)
 	{
 		if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
 		{
 			return World->GetGameInstance<UWarriorGameInstance>();
 		}
 	}
 	return nullptr;
 }

 void UWarriorFunctionLibrary::ToggleInputMode(const UObject* WorldContextObject, EWarriorInputMode InputMode)
 {
 	APlayerController* PlayerController = nullptr;

 	if (GEngine)
 	{
 		if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
 		{
 			PlayerController = World->GetFirstPlayerController();
 		}
 	}

 	if (!PlayerController)
 	{
 		return;
 	}

    FInputModeGameOnly InputModeGameOnly;
    FInputModeUIOnly InputModeUIOnly;
    switch (InputMode)
    {
    case EWarriorInputMode::GameOnly:
	    PlayerController->SetInputMode(InputModeGameOnly);
	    PlayerController->bShowMouseCursor = false;
	    break;
    case EWarriorInputMode::UIOnly:
	    PlayerController->SetInputMode(InputModeUIOnly);
	    PlayerController->bShowMouseCursor = true;
    default:
	    break;
    }
 }

 void UWarriorFunctionLibrary::SaveCurrentGameDifficulty(EWarriorDifficulty GameDifficulty)
 {
	 USaveGame* SaveGameObject = UGameplayStatics::CreateSaveGameObject(UWarriorSaveGame::StaticClass());

	 if (UWarriorSaveGame* WarriorSaveGameObject = Cast<UWarriorSaveGame>(SaveGameObject))
	 {
		 WarriorSaveGameObject->SavedCurrentDifficulty = GameDifficulty;

		 const bool bWasSaved = UGameplayStatics::SaveGameToSlot(WarriorSaveGameObject,
		                                                         WarriorGameplayTags::GameData_SaveGame_Slot_1.GetTag().
		                                                         ToString(),
		                                                         0);
	 }
 }

 bool UWarriorFunctionLibrary::TryLoadSaveGameDifficulty(EWarriorDifficulty& SavedGameDifficulty)
 {
	 if (UGameplayStatics::DoesSaveGameExist(WarriorGameplayTags::GameData_SaveGame_Slot_1.GetTag().ToString(),
	                                         0))
	 {
		 USaveGame* SaveGameObject = UGameplayStatics::LoadGameFromSlot(
			 WarriorGameplayTags::GameData_SaveGame_Slot_1.GetTag().ToString(),
			 0);

		 if (UWarriorSaveGame* WarriorSaveGameObject = Cast<UWarriorSaveGame>(SaveGameObject))
		 {
			 SavedGameDifficulty = WarriorSaveGameObject->SavedCurrentDifficulty;

			 return true;
		 }
	 }
	 return false;
 }
