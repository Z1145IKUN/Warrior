// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/AbilitySystem/AbilityTask/AbilityTask_WaitSpawnEnemies.h"
#include "Engine/AssetManager.h"
#include "AbilitySystemComponent.h"
#include "Character/EnemyCharacter.h"
#include "NavigationSystem.h"

// 工厂函数：创建任务实例
UAbilityTask_WaitSpawnEnemies* UAbilityTask_WaitSpawnEnemies::WaitSpawnEnemies(
    UGameplayAbility* OwningGameplayAbility,   // 持有此任务的能力
    FGameplayTag EventTag,                     // 触发生成的事件标签
    TSoftClassPtr<AEnemyCharacter> EnemyClassToSpawn,  // 异步加载的敌人类
    int32 SpawnNum,                            // 生成数量
    const FVector& SpawnLocation,               // 生成中心点
    float RandomSpawnRadius,                   // 随机生成半径
    const FRotator& SpawnRoration)              // 初始朝向
{
    // 创建任务实例 (NewAbilityTask是GAS框架的模板函数)
    UAbilityTask_WaitSpawnEnemies* Node = NewAbilityTask<UAbilityTask_WaitSpawnEnemies>(OwningGameplayAbility);
    
    // 缓存参数到任务实例
    Node->CachedEventTag = EventTag;
    Node->CachedEnemyClassToSpawn = EnemyClassToSpawn;
    Node->CachedSpawnLocation = SpawnLocation;
    Node->CachedRandomSpawnRadius = RandomSpawnRadius;
    Node->CachedSpawnRoration = SpawnRoration;
    Node->CachedSpawnNum = SpawnNum;
    
    return Node;
}

// 任务激活时绑定事件监听
void UAbilityTask_WaitSpawnEnemies::Activate()
{
    // 查找GAS事件委托映射表 (GenericGameplayEventCallbacks)
    FGameplayEventMulticastDelegate& Delegate = AbilitySystemComponent->GenericGameplayEventCallbacks.FindOrAdd(CachedEventTag);
    
    // 绑定事件回调 (GAS委托系统)
    DelegateHandle = Delegate.AddUObject(this, &ThisClass::OnGameplayEventReceived);
}

// 事件触发时加载敌人类
void UAbilityTask_WaitSpawnEnemies::OnGameplayEventReceived(const FGameplayEventData* Data)
{
    if (ensure(!CachedEnemyClassToSpawn.IsNull()))  // 验证资源指针有效性
    {
        // 异步资源加载 (使用虚幻的流式加载系统)
        UAssetManager::Get().GetStreamableManager().RequestAsyncLoad(
            CachedEnemyClassToSpawn.ToSoftObjectPath(),   // 转换路径
            FStreamableDelegate::CreateUObject(this, &ThisClass::OnEnemyClassLoaded) // 回调绑定
        );
    }
    else  // 资源无效处理
    {
        if (ShouldBroadcastAbilityTaskDelegates())  // GAS委托广播检查
        {
            DidNotSpawn.Broadcast(TArray<AEnemyCharacter*>()); // 空结果广播
        }
        EndTask();  // 终止任务
    }
}

// 资源加载完成回调
void UAbilityTask_WaitSpawnEnemies::OnEnemyClassLoaded()
{
    UClass* LoadedClass = CachedEnemyClassToSpawn.Get();  // 获取实际类对象
    UWorld* World = GetWorld();  // 获取当前关卡世界对象
    
    // 安全检查
    if (!LoadedClass || !World) 
    {
        if (ShouldBroadcastAbilityTaskDelegates()) 
        {
            DidNotSpawn.Broadcast(TArray<AEnemyCharacter*>());
        }
        EndTask();
        return;
    }

    TArray<AEnemyCharacter*> SpawnedEnemies;  // 存储生成结果
    FActorSpawnParameters SpawnParams;         // 生成参数配置
    // 设置碰撞处理规则 (UE的碰撞预设)
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    // 批量生成逻辑
    for (int32 i = 0; i < CachedSpawnNum; i++)
    {
        FVector RandomLocation;
        // 导航寻路获取可行走点 (UNavigationSystemV1)
        UNavigationSystemV1::K2_GetRandomReachablePointInRadius(
            this, 
            CachedSpawnLocation, 
            RandomLocation,
            CachedRandomSpawnRadius
        );
        
        // Z轴偏移避免陷入地面
        RandomLocation += FVector(0.f, 0.f, 150.f);

        // 生成敌人 (UWorld::SpawnActor)
        AEnemyCharacter* SpawnedEnemy = World->SpawnActor<AEnemyCharacter>(
            LoadedClass, 
            RandomLocation, 
            CachedSpawnRoration, 
            SpawnParams
        );

        if (SpawnedEnemy)  // 生成成功时存储
        {
            SpawnedEnemies.Add(SpawnedEnemy);
        }
    }

    // 结果广播
    if (ShouldBroadcastAbilityTaskDelegates()) 
    {
        if (!SpawnedEnemies.IsEmpty()) 
        {
            OnSpawnEnemiesFinished.Broadcast(SpawnedEnemies); // 成功回调
        }
        else 
        {
            DidNotSpawn.Broadcast(TArray<AEnemyCharacter*>()); // 失败回调
        }
    }
    EndTask();  // 结束任务
}

// 任务销毁时清理委托
void UAbilityTask_WaitSpawnEnemies::OnDestroy(bool bInOwnerFinished)
{
    // 查找事件委托表
    FGameplayEventMulticastDelegate& Delegate = AbilitySystemComponent->GenericGameplayEventCallbacks.FindOrAdd(CachedEventTag);
    
    // 移除委托绑定 (避免内存泄漏)
    Delegate.Remove(DelegateHandle);
    
    Super::OnDestroy(bInOwnerFinished);  // 调用父类清理
}

