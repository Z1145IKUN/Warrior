// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WarriorTypes/WarriorEnumTypes.h"

class FWarriorCountDownAction:public FPendingLatentAction
{
public:
	FWarriorCountDownAction(float InTotalCountTime,
	                        float InUpdateInterval,
	                        float& InOutRemainingTime,
	                        EWarriorCountDownActionOutput& InCountDownActionOutput,
	                        const FLatentActionInfo& InLatentActionInfo):
		bNeedToCancel(false),
		TotalCountDownTime(InTotalCountTime),
		UpdateInterval(InUpdateInterval),
		OutRemainingTime(InOutRemainingTime),
		CountDownActionOutput(InCountDownActionOutput),
		ExecuteFunctionName(InLatentActionInfo.ExecutionFunction),
		OutputLink(InLatentActionInfo.Linkage),
		CallBackTarget(InLatentActionInfo.CallbackTarget),
		ElapsedInterval(0.f),
		ElapsedTimeSinceStart(0.f)
	{
	}

	void CancelAction();

	virtual void UpdateOperation(FLatentResponse& Response) override;

private:
	bool bNeedToCancel;
	float TotalCountDownTime;
	float UpdateInterval;
	float& OutRemainingTime;
	EWarriorCountDownActionOutput& CountDownActionOutput;
	FName ExecuteFunctionName;
	int32 OutputLink;
	FWeakObjectPtr CallBackTarget;
	float ElapsedInterval;
	float ElapsedTimeSinceStart;
};
