// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/GameUI.h"

#include "Function/GlobalFunc.h"
#include "Subsystem/UISystem.h"
#include "UI/Inventory/DropArea.h"
#include "UI/Inventory/InventoryUI.h"
#include "UI/Inventory/ItemDragDropOperation.h"

class UUISystem;

void UGameUI::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	DropArea->SetParentUI(this);
	DropArea->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	StartBtn->SetVisibility(ESlateVisibility::Collapsed);
}
void UGameUI::NativeConstruct()
{
	Super::NativeConstruct();
	if (IsValid(DropArea))
	{
		DropArea->SetParentUI(this);
	}
}
void UGameUI::BindDelegates()
{
	Super::BindDelegates();
	InventoryBtn->OnClicked.AddDynamic(this,&UGameUI::ToggleInventoryUI);
	StartBtn->OnClicked.AddDynamic(this,&UGameUI::BattleStart);
	//UE_LOG(LogTemp, Warning, TEXT("绑定按下"));
	UGlobalFunc::GetSubsystem<UInventorySystem>()->OnDragDelegate.AddUObject(this,&UGameUI::OnItemDrop);
	
}

void UGameUI::UnbindDelegates()
{
	Super::UnbindDelegates();
	InventoryBtn->OnClicked.Clear();
	StartBtn->OnClicked.Clear();
	//UGlobalFunc::GetSubsystem<UInventorySystem>()->OnDragDelegate.RemoveAll(this);
}



void UGameUI::ToggleInventoryUI()
{
	UE_LOG(LogTemp, Warning, TEXT("触发"));
	UGlobalFunc::GetSubsystem<UUISystem>()->ToggleUI<UInventoryUI>();
}

void UGameUI::BattleStart()
{
	StartBtn->SetVisibility(ESlateVisibility::HitTestInvisible);
}

void UGameUI::OnItemDrop(const bool bIsDragging)
{
	// //当检测到物品拖拽时，设置DropArea可见，避免影响
	// if (bIsDragging)
	// {
	// 	DropArea->SetVisibility(ESlateVisibility::Visible);
	// }
	// else
	// {
	// 	DropArea->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	// }
}

void UGameUI::ShowBattleStartBtn(const bool bIsShow)
{
	StartBtn->SetVisibility(bIsShow ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
}

bool UGameUI::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
                           UDragDropOperation* InOperation)
{
	const auto DragDropOperation = Cast<UItemDragDropOperation>(InOperation);
	if (IsValid(DragDropOperation))
	{
		//托放点是否在DropDrea占据的几何空间上
		if (DropArea->GetCachedGeometry().IsUnderLocation(InDragDropEvent.GetScreenSpacePosition()))
		{
			DropArea->HandleOnDrop(DragDropOperation->InventorySlot);
			return true;
		}
	}
	return false;
}
