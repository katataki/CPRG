// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Inventory/DropArea.h"

#include "Function/GlobalFunc.h"
#include "Subsystem/InventorySystem.h"
#include "UI/GameUI.h"
#include "UI/UIBase.h"
#include "UI/Inventory/ContainerUI.h"
#include "UI/Inventory/InventoryUI.h"

void UDropArea::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	if (auto System = UGlobalFunc::GetSubsystem<UInventorySystem>() )
	{
		System->OnDragDelegate.AddUObject(this,&UDropArea::OnItemDrop);
	}
	SetVisibility(ESlateVisibility::Hidden);
}

void UDropArea::OnItemDrop(const bool bIsDragging)
{
	UE_LOG(LogTemp, Warning, TEXT("切换DeopArea :%d"),bIsDragging);
	SetVisibility(bIsDragging ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
}

void UDropArea::NativeDestruct()
{
	Super::NativeDestruct();
	if (auto System = UGlobalFunc::GetSubsystem<UInventorySystem>() )
	{
		System->OnDragDelegate.RemoveAll(this);
	}
}

void UDropArea::HandleOnDrop(UInventorySlot* DropItem) const
{
	//如果是在同一界面拖到不做处理
	if (ParentUI != DropItem->GetParentUI() )
	{
		//拖到容器(存储)
		if (ParentUI->IsA<UContainerUI>())
		{
			UE_LOG(LogTemp, Warning, TEXT("背包->容器：%d个%s"),DropItem->GetNum(),*DropItem->GetData()->GetInfoData().Name);
			DropItem->DoStore();
		}
		//拖到背包
		else if (ParentUI->IsA<UInventoryUI>() )
		{
			UE_LOG(LogTemp, Warning, TEXT("容器->背包：%d个%s"),DropItem->GetNum(),*DropItem->GetData()->GetInfoData().Name);
			DropItem->DoAcquire();
		}
		//拖到游戏主界面（丢弃）
		else if (ParentUI->IsA<UGameUI>() )
		{
			UE_LOG(LogTemp, Warning, TEXT("丢弃：%d个%s"),DropItem->GetNum(),*DropItem->GetData()->GetInfoData().Name);
			DropItem->DoDiscard();
		}
	}
	//else
	{
		DropItem->SetIconDragStatus(false);
	}
}
