// Fill out your copyright notice in the Description page of Project Settings.


#include "SubStateBase.h"

void USubStateBase::StateInit(ACRPGPlayerController* ControllerRef)
{
	Controller = ControllerRef;
	
	//输入模式
	FInputModeGameAndUI InputMode;
	//不锁定鼠标在窗口内
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	//不隐藏光标
	InputMode.SetHideCursorDuringCapture(false);
	GetWorld()->GetFirstPlayerController()->SetInputMode(InputMode);
}

void USubStateBase::StateEnd()
{
}

bool USubStateBase::IsTriggeringDetect()
{
	return false;
}

void USubStateBase::MouseTriggeringAction()
{
}

void USubStateBase::MouseBeginClickAction()
{
}

void USubStateBase::MouseEndClickAction()
{
}

void USubStateBase::MouseCancelClickAction()
{
}
