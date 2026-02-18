// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/AbilitySystem/GEExecCalc/GEExecCalc_DamageTaken.h"
#include "Component/AbilitySystem/WarriorAttributeSet.h"
#include "WarriorGameplayTags.h"

//Define attribute capture rules
struct FWarriorDamageCapture
{
	DECLARE_ATTRIBUTE_CAPTUREDEF(AttackPower)
	DECLARE_ATTRIBUTE_CAPTUREDEF(DefensePower)
	DECLARE_ATTRIBUTE_CAPTUREDEF(DamageTaken)

	FWarriorDamageCapture()
	{
		/***
		 * UWarriorAttributeSet：属性所在的类（角色属性集）
		 * AttackPower：要捕获的属性名（如攻击力）
		 * Source：从效果施加者（攻击方）捕获。
		 * false：不捕获快照（获取实时值）。
		 */
		DEFINE_ATTRIBUTE_CAPTUREDEF(UWarriorAttributeSet, AttackPower, Source, false)
		DEFINE_ATTRIBUTE_CAPTUREDEF(UWarriorAttributeSet, DefensePower, Target, false)
		DEFINE_ATTRIBUTE_CAPTUREDEF(UWarriorAttributeSet, DamageTaken, Target, false)
	}
};

//单例模式获取捕获配置
static const FWarriorDamageCapture& GetWarriorDamageCapture()
{
	//静态变量确保唯一实例，首次调用时构造 FWarriorDamageCapture，后续直接返回引用
	static FWarriorDamageCapture warriorDamageCapture;
	return warriorDamageCapture;
}

UGEExecCalc_DamageTaken::UGEExecCalc_DamageTaken()
{
	//将攻击力/防御力的捕获定义添加到列表。
	RelevantAttributesToCapture.Add(GetWarriorDamageCapture().AttackPowerDef);
	RelevantAttributesToCapture.Add(GetWarriorDamageCapture().DefensePowerDef);
	RelevantAttributesToCapture.Add(GetWarriorDamageCapture().DamageTakenDef);
}

void UGEExecCalc_DamageTaken::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams,
                                                     FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	//返回当前正在处理的GameplayEffect规格实例
	const FGameplayEffectSpec& EffectSpec = ExecutionParams.GetOwningSpec();

	FAggregatorEvaluateParameters EvaluateParams;
	EvaluateParams.SourceTags = EffectSpec.CapturedSourceTags.GetAggregatedTags();
	EvaluateParams.TargetTags = EffectSpec.CapturedTargetTags.GetAggregatedTags();

	float SourceAttackPower = 0.f;
	//获取攻击者的攻击力
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(GetWarriorDamageCapture().AttackPowerDef, EvaluateParams,
	                                                           SourceAttackPower);


	float WeaponBaseDamage = 0.f;
	int32 LightAttackCombatCount = 0;
	int32 HeavyAttackCombatCount = 0;
	for (const TPair<FGameplayTag, float>& TagMagnitude : EffectSpec.SetByCallerTagMagnitudes)
	{
		if (TagMagnitude.Key.MatchesTagExact(WarriorGameplayTags::Shared_SetByCaller_BaseDamage))
		{
			WeaponBaseDamage = TagMagnitude.Value;
		}

		if (TagMagnitude.Key.MatchesTagExact(WarriorGameplayTags::Player_SetByCaller_AttackType_Light))
		{
			LightAttackCombatCount = TagMagnitude.Value;
		}

		if (TagMagnitude.Key.MatchesTagExact(WarriorGameplayTags::Player_SetByCaller_AttackType_Heavy))
		{
			HeavyAttackCombatCount = TagMagnitude.Value;
		}
	}

	float TargetDefensePower = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(GetWarriorDamageCapture().DefensePowerDef,
	                                                           EvaluateParams, TargetDefensePower);

	if (LightAttackCombatCount != 0)
	{
		const float DamageIncreasePercentLight = (LightAttackCombatCount - 1) * 0.05 + 1.f;
		WeaponBaseDamage *= DamageIncreasePercentLight;
	}

	if (HeavyAttackCombatCount != 0)
	{
		const float DamageIncreasePercentHeavy = (HeavyAttackCombatCount - 1) * 0.15 + 1.f;
		WeaponBaseDamage *= DamageIncreasePercentHeavy;
	}

	const float FinalDamage = WeaponBaseDamage * SourceAttackPower / TargetDefensePower;

	if (FinalDamage > 0.f)
	{
		//AddOutputModifier 方法将计算结果应用到目标对象
		OutExecutionOutput.AddOutputModifier(
			FGameplayModifierEvaluatedData(
				GetWarriorDamageCapture().DamageTakenProperty,
				EGameplayModOp::Override,
				FinalDamage)
		);
	}
}
