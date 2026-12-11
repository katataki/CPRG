// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InventorySlot.generated.h"

class UDragItem;
class UUIBase;
class UItemObject;
class UTextBlock;
class UImage;
/**
 * 
 */
UCLASS()
class CRPG_API UInventorySlot : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditDefaultsOnly,meta=(DisplayName="拖拽UI类"))
	TSubclassOf<UUserWidget> DragItemClass;
	
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> Icon;
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> NumText;
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> NameText;
	
	UPROPERTY()
	TObjectPtr<UItemObject> Data;
	UPROPERTY()
	uint8 Num;
	
	UPROPERTY()
	TObjectPtr<UUIBase> ParentUI;
protected:
	bool bIsDrag = false;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	
	virtual FReply
	NativeOnMouseButtonDoubleClick(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	
	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent,
		UDragDropOperation*& OutOperation) override;
	
	//处理拖拽取消
	UFUNCTION()
	void HandleOnDragCanceled(UDragDropOperation* Operation);
	//处理拖拽完成
	UFUNCTION()
	void HandleOnDragged(UDragDropOperation* Operation);
public:
	//双击自动（容器到背包）/（到装备栏）
	virtual void DoAutoAction();
	//获得（到背包）
	virtual void DoAcquire();
	//存储（到容器）
	virtual void DoStore();
	//丢弃
	virtual void DoDiscard();
	//设置图标的拖拽状态
	void SetIconDragStatus(const bool bIsStatus) const;
public:
	virtual void RefreshData(UItemObject* InItem);
	virtual void RefreshData(UItemObject* InItem, uint8 InNum);
	FORCEINLINE UItemObject* GetData()const {return Data.Get();}
	FORCEINLINE uint8 GetNum()const {return Num;}
	FORCEINLINE void SetParentUI(UUIBase* InParent){ ParentUI = InParent;}
	FORCEINLINE UUIBase* GetParentUI(){return ParentUI;}
};
