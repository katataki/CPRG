// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InventorySlot.h"
#include "UI/UIBase.h"
#include "ContainerUI.generated.h"

class UButton;
class AItemContainer;
class UWrapBox;

/**
 * 
 */
UCLASS()
class CRPG_API UContainerUI : public UUIBase
{


private:
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UInventorySlot> UContainerItemClass;
	
	//父级面板
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWrapBox> ContainerPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CloseBtn;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CollectAllBtn;
	
	//对应道具包
	UPROPERTY()
	TObjectPtr<AItemContainer> ItemContainer;
	
	//道具槽UI列表
	UPROPERTY()
	TArray<TObjectPtr<UInventorySlot>> SlotItems;
protected:
	virtual void NativeOnInitialized() override;
	virtual void BindDelegates() override;
	virtual void UnbindDelegates() override;

public:
	//道具容器初始化UI
	UFUNCTION(BlueprintCallable)
	void ShowItems(AItemContainer* Container);
	
	virtual void DoUnload() override;
	virtual void DoCloseAction() override;
	
protected:
	
	UFUNCTION()
	void CollectItem(const int32 ItemID,const int32 Num);
	
	UFUNCTION()
	void CollectAll();
private:
	void AddSlot();
	void RemoveSlot(UInventorySlot *InSlot);
};
