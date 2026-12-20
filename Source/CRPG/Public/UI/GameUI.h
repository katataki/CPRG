// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Button.h"
#include "UI/UIBase.h"
#include "GameUI.generated.h"

class UDropArea;
/**
 * 
 */
UCLASS()
class CRPG_API UGameUI : public UUIBase
{
	GENERATED_BODY()

	//背包按钮
	//meta= (Bindwidget)表示，这个按钮指针对应让UI层级里叫做InventoryBtn的按钮控件
	UPROPERTY(meta= (Bindwidget))
	TObjectPtr<UButton> InventoryBtn;
	UPROPERTY(meta= (Bindwidget))
	TObjectPtr<UButton> StartBtn;
	UPROPERTY(meta= (Bindwidget))
	TObjectPtr<UDropArea> DropArea;
protected:
	virtual void NativeOnInitialized() override;
	virtual void BindDelegates() override;
	virtual void UnbindDelegates() override;
	virtual void NativeConstruct() override;

	//委托绑定可识别UFunction的函数
	UFUNCTION()
	void ToggleInventoryUI();
	UFUNCTION()
	void BattleStart();
	
	UFUNCTION()
	void OnItemDrop(const bool bIsDragging);
	
public:
	void ShowBattleStartBtn(const bool bIsShow);
	
protected:
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
		UDragDropOperation* InOperation) override;
};
