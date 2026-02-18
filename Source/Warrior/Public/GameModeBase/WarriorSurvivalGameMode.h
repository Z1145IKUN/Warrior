// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameModeBase/WarriorGameModeBase.h"
#include "WarriorSurvivalGameMode.generated.h"

class AEnemyCharacter;

UENUM(BlueprintType)
enum class EWarriorSurvivalGameModeState : uint8
{
	WaitSpawnNewWave,
	SpawningNewWave,
	InProgress,
	WaveCompleted,
	AllWavesDone,
	PlayerDied
};

USTRUCT(BlueprintType)
struct FWarriorEnemyWaveSpawnerInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	TSoftClassPtr<AEnemyCharacter> SoftEnemyClassToSpawn;

	UPROPERTY(EditAnywhere)
	int32 MinPerSpawnCount = 1;

	UPROPERTY(EditAnywhere)
	int32 MaxPerSpawnCount = 3;
};

USTRUCT(BlueprintType)
struct FWarriorEnemyWaveSpawnerTableRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	TArray<FWarriorEnemyWaveSpawnerInfo> EnemyWaveSpawnerDefinitions;

	UPROPERTY(EditAnywhere)
	int32 TotalEnemyToSpawnThisWave;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSurvivalGameModeStateChangedDelegate, EWarriorSurvivalGameModeState,
                                            CurrentGameState);

/**
 * 
 */
UCLASS()
class WARRIOR_API AWarriorSurvivalGameMode : public AWarriorGameModeBase
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

	virtual void Tick(float DeltaTime) override;

	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;

private:
	/**
	 * Here is the Function
	 */
	void SetCurrentSurvivalGameModeState(EWarriorSurvivalGameModeState State);
	
	bool HasFinishAllWaves() const;
	
	void PerLoadNextWaveEnemies();
	
	FWarriorEnemyWaveSpawnerTableRow* GetCurrentWaveSpawnerTableRow() const;
	
	int32 TrySpawnWaveEnemies();

	bool ShouldKeepSpawnedEnemies() const;

	UFUNCTION()
	void OnEnemyDestroyed(AActor* DestroyedActor);

	/**
	 * Here is the Property
	 */
	//当前游戏模式状态
	UPROPERTY()
	EWarriorSurvivalGameModeState CurrentSurvivalGameModeState;

	//委托 当游戏模式状态改变时触发
	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FOnSurvivalGameModeStateChangedDelegate OnSurvivalGameModeStateChanged;

	//敌人的生成信息数据表
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="WaveDefinition", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UDataTable> EnemyWaveSpawnerDataTable;

	//总共生成敌人的波数
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category="WaveDefinition", meta=(AllowPrivateAccess="true"))
	int32 TotalWaveToSpawn;

	//临时变量，记录时间改变
	UPROPERTY()
	float TimePassedSinceStart;

	//生成新一波敌人等待的时间
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="WaveDefinition", meta=(AllowPrivateAccess="true"))
	float SpawnNewWaveWaitTime = 5.f;

	//生成敌人前的延时时间
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="WaveDefinition", meta=(AllowPrivateAccess="true"))
	float SpawnEnemyDelayTime = 2.f;

	//这一波敌人完成的等待时间
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="WaveDefinition", meta=(AllowPrivateAccess="true"))
	float WaveCompleteWaitTime = 10.f;

	//当前的波数
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category="WaveDefinition", meta=(AllowPrivateAccess="true"))
	int32 CurrentWaveCount = 1;

	//异步加载敌人类的Map，将加载好的EnemyClass存起来
	UPROPERTY()
	TMap<TSoftClassPtr<AEnemyCharacter>,UClass*> PerLoadEnemiesClassMap;

	//当前总共生成的敌人数量,会被击败而减少
	UPROPERTY()
	int32 CurrentSpawnedEnemiesCount = 0;

	//这一波总共生成的敌人数量
	UPROPERTY()
	int32 TotalSpawnedEnemiesThisWaveCounter = 0;

	//TargetPoint 敌人生成点
	UPROPERTY()
	TArray<AActor*> TargetPoints;

public:
	UFUNCTION(BlueprintCallable)
	void RegisterSpawnedEnemies(const TArray<AEnemyCharacter*>& EnemiesToRegister);
};
