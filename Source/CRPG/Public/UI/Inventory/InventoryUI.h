// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "Components/Button.h"
#include "UI/UIBase.h"
#include "Subsystem/InventorySystem.h"
#include "InventoryUI.generated.h"

class UDropArea;
class UUniversalToggle;
class UItemTypeToggle;
class UWrapBox;
class UInventorySlot;
/**
 * 
 */
UCLASS()
class CRPG_API UInventoryUI : public UUIBase
{
	GENERATED_BODY()
protected:
	//道具槽UI类配置，只在类默认值配置
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UItemTypeToggle> UItemTypeToggleClass;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWrapBox> ItemTypePanel;
	
	UPROPERTY()
	TMap<EItemType,TObjectPtr<UItemTypeToggle>> ItemTypeMap;
	
	void OnToggleSelected(const UUniversalToggle* SelectedToggle);
protected:
	//道具槽UI类配置，只在类默认值配置
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UInventorySlot> UInventoryItemClass;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDropArea> DropArea;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWrapBox> InventoryPanel;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CloseBtn;
	
	//道具槽UI对象
	UPROPERTY()
	TArray<TObjectPtr<UInventorySlot>> SlotItems;
		
	EItemType CurType;
protected:	
	virtual void NativeOnInitialized() override;
	virtual void NativePreConstruct() override;
	virtual void BindDelegates() override;
	virtual void UnbindDelegates() override;

public:

	UFUNCTION()
	virtual void DoLoad() override;
	void DoUnload();
	void RefreshData();
	UFUNCTION()
	void OnRefreshInventory(int32 ItemID);
	void AddSlot();
	void RemoveSlot(UInventorySlot * ItemSlot);

protected:
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
		UDragDropOperation* InOperation) override;
};
