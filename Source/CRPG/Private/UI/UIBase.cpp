// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/UIBase.h"

#include "EnhancedPlayerInput.h"
#include "Function/GlobalFunc.h"
#include "Subsystem/UISystem.h"

void UUIBase::NativeOnInitialized()
{
	Super::NativeOnInitialized();
}

void UUIBase::NativeConstruct()
{
	Super::NativeConstruct();
	BindDelegates();
}

void UUIBase::BindDelegates()
{
	
}

void UUIBase::UnbindDelegates()
{
}

void UUIBase::DoLoad()
{
	//显示
	bIsClose = false;
	bIsShow	= true;
	SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	//SetVisibility(ESlateVisibility::Visible);
	if (CloseTimerHandle.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(CloseTimerHandle);
		CloseTimerDelegate.Unbind();
		CloseTimerDelegate = nullptr;
	}
	if (bIsUIOnlyMode)
	{
		//输入锁UI
		GetWorld()->GetFirstPlayerController()->SetInputMode(FInputModeUIOnly());
	}
	
}

void UUIBase::DoUnload()
{
	//隐藏
	bIsShow	= false;
	if (bIsUIOnlyMode)
	{//输入模式不锁了
		FInputModeGameAndUI InputMode;
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		InputMode.SetHideCursorDuringCapture(false);
		GetWorld()->GetFirstPlayerController()->SetInputMode(InputMode);
	}
	//TODO:UI数据清理
}

void UUIBase::DoCloseAction()
{
	DoClose();
}

void UUIBase::DoClose(const float CloseTime)
{
	DoUnload();
	//通用的关闭逻辑：隐藏UI,绑定定时销毁
	bIsClose = true;
	SetVisibility(ESlateVisibility::Collapsed);
	CloseTimerDelegate.BindUObject(this,&UUIBase::CloseEvent);
	GetWorld()->GetTimerManager().SetTimer(CloseTimerHandle,CloseTimerDelegate,CloseTime,false);
}


void UUIBase::CloseEvent()
{
	//解绑所有委托
	UnbindDelegates();
	UGlobalFunc::GetSubsystem<UUISystem>()->RemovefromList(this);
	//移除这个控件，等待垃圾回收才会被真正销毁调
	RemoveFromParent();
}

void UUIBase::Toggle()
{
	if (bIsClose)
	{
		DoLoad();
	}
	else
	{
		DoClose();
	}
}



