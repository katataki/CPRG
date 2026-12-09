// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UIBase.generated.h"

/**
 * 
 */
UCLASS()
class CRPG_API UUIBase : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	
	//正在显示
	bool bIsShow;
	
	
	//关闭到销毁的定时器的回调委托
	FTimerDelegate CloseTimerDelegate;
	//关闭到销毁的定时器的句柄
	FTimerHandle CloseTimerHandle;
public:
	//已经关闭（关闭（隐藏）一段时间后才真正销毁，避免快速关闭打开重新生成）
	bool bIsClose;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="配置", DisplayName = "排序")
	int32 ZOrder = 0;
	//聚焦到UI
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="配置", DisplayName = "是否仅UI模式操纵模式")
	bool bIsUIOnlyMode;
protected:
	//初始化，创建UI时执行一次
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;
	
	//绑定委托，创建UI时执行一次
	virtual void BindDelegates();
	//解绑委托，销毁UI时执行一次
	virtual void UnbindDelegates();
	
public:

	//载入，打开UI时调用，用于刷新界面
	virtual void DoLoad();
	//卸载，关闭UI时调用，用于清除数据
	virtual void DoUnload();

	//关闭UI行为（点击关闭按钮或其他方式触发调这里）
	UFUNCTION()
	virtual void DoCloseAction();
	
	//关闭，先隐藏，设置定时器去真正销毁UI
	virtual void DoClose(const float CloseTime = 5.f);
	
	//定时器绑定的事件，真正销毁UI
	void CloseEvent();
	
	//切换显示隐藏
	void Toggle();
};
