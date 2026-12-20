// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SubStateBase.h"
#include "NormalState.generated.h"

/**
 * 默认移动控制阶段，点击移动角色
 */
UCLASS()
class CRPG_API UNormalState : public USubStateBase
{
	GENERATED_BODY()

public:
	virtual bool IsTriggeringDetect() override;
	virtual void MouseTriggeringAction() override;
	virtual void MouseBeginClickAction() override;
	virtual void MouseEndClickAction() override;
	virtual void MouseCancelClickAction() override;
};
