// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SubStateBase.generated.h"

class ACRPGPlayerController;
/**
 * 
 */
UCLASS()
class CRPG_API USubStateBase : public UObject
{
	GENERATED_BODY()

protected:
	UPROPERTY()
	TObjectPtr<ACRPGPlayerController> Controller;
	
public:
	//初始化
	virtual void StateInit(ACRPGPlayerController* ControllerRef);
	//结束状态
	virtual void StateEnd();
	
	//是否检测按住鼠标行为
	virtual bool IsTriggeringDetect();
	//鼠标按住行为
	virtual void MouseTriggeringAction();
	//鼠标开始点击行为
	virtual void MouseBeginClickAction();
	//鼠标结束点击行为
	virtual void MouseEndClickAction();
	//鼠标取消点击行为
	virtual void MouseCancelClickAction();
	
};
