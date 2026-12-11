// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Inventory/InventorySlot.h"


#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Function/GlobalFunc.h"
#include "Item/ItemObject.h"
#include "Subsystem/InventorySystem.h"
#include "UI/Inventory/DragItem.h"
#include "UI/Inventory/ItemDragDropOperation.h"

void UInventorySlot::RefreshData(UItemObject* InItem, uint8 InNum)
{
	Data = InItem;
	Num = InNum;
	if (!Data)
	{
		//空数据显示
		//UE_LOG(LogTemp, Warning, TEXT("空数据"));
		Icon->SetVisibility(ESlateVisibility::Collapsed);
		NumText->SetText(FText::FromString(""));
		NameText->SetText(FText::FromString(""));
		return;
	}
	//UE_LOG(LogTemp, Warning, TEXT("数据变更：%s"),*Data->GetInfoData().Name);
	 const auto IconResource = UGlobalFunc::GetCachedIcon(Data->GetInfoData().Icon);
	 if (IconResource)
	 {
	 	Icon->SetBrushFromTexture(IconResource);
	 	Icon->SetVisibility(ESlateVisibility::Visible);
	 }
	
	if (Data->GetItemData().bIsStackable)
	{
		NumText->SetText(FText::AsNumber(Num));
	}
	else
	{
		NumText->SetText(FText::FromString(""));
	}
	
	NameText->SetText(FText::FromString(Data->GetInfoData().Name));
	SetIconDragStatus(false);
}

FReply UInventorySlot::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	FReply Reply = Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
	//当前按下的为鼠标左键，处理检测拖拽
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		if (IsValid(Data))
		{
			return Reply.Handled().DetectDrag(TakeWidget(),EKeys::LeftMouseButton);
		}
	}
	//右键处理
	if (InMouseEvent.GetEffectingButton() == EKeys::RightMouseButton)
	{
		return Reply.Handled();
	}
	return Reply.Unhandled();
	
}

FReply UInventorySlot::NativeOnMouseButtonDoubleClick(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	FReply Reply =  Super::NativeOnMouseButtonDoubleClick(InGeometry, InMouseEvent);
	//当前按下的为鼠标左键，执行自动行为
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		if (IsValid(Data))
		{
			DoAutoAction();
			return Reply.Handled();
		}
	}
	return Reply.Unhandled();
}

void UInventorySlot::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent,
	UDragDropOperation*& OutOperation)
{
	Super::NativeOnDragDetected(InGeometry, InMouseEvent, OutOperation);
	const auto DragUI = CreateWidget<UDragItem>(this, DragItemClass);
	DragUI->SetContent(Data);
	
	const auto DragOperation = NewObject<UItemDragDropOperation>(this);
	DragOperation->InventorySlot = this;
	DragOperation->DefaultDragVisual = DragUI;
	DragOperation->Pivot = EDragPivot::CenterCenter;
	//绑定拖拽取消事件
	DragOperation->OnDragCancelled.AddDynamic(this,&UInventorySlot::HandleOnDragCanceled);
	//DragOperation->OnDragged.AddDynamic(this,&UInventorySlot::HandleOnDragged);
	OutOperation = DragOperation;
	SetIconDragStatus(true);
}

void UInventorySlot::HandleOnDragCanceled(UDragDropOperation* Operation)
{
	UE_LOG(LogTemp, Warning, TEXT("拖拽取消"));
	Operation->OnDragCancelled.RemoveDynamic(this,&UInventorySlot::HandleOnDragCanceled);
	//Operation->OnDragged.RemoveDynamic(this,&UInventorySlot::HandleOnDragged);
	SetIconDragStatus(false);
	
	
}

void UInventorySlot::HandleOnDragged(UDragDropOperation* Operation)
{
	// Operation->OnDragCancelled.RemoveDynamic(this,&UInventorySlot::HandleOnDragCanceled);
	// Operation->OnDragged.RemoveDynamic(this,&UInventorySlot::HandleOnDragged);
	// SetIconDragStatus(false);
	
}

void UInventorySlot::DoAutoAction()
{
	//双击，可装备自动装备 
}

void UInventorySlot::DoAcquire()
{
	//背包到背包无意义
}

void UInventorySlot::DoStore()
{
	//存储，把物品从背包拖回容器
	UGlobalFunc::GetSubsystem<UInventorySystem>()->CollectItem(Data->GetID(),-Num);
}

void UInventorySlot::DoDiscard()
{
	//丢弃，从背包减去
	UGlobalFunc::GetSubsystem<UInventorySystem>()->RemoveItem(Data->GetID(),Num);
}

void UInventorySlot::SetIconDragStatus(bool bIsStatus) const
{
	if (!bIsDrag)
	{
		Icon->SetBrushTintColor(FLinearColor::White);
	}
	else
	{
		Icon->SetBrushTintColor(FLinearColor::Gray);
	}
	UGlobalFunc::GetSubsystem<UInventorySystem>()->BroadcastOnDragStatus(bIsStatus);
}

void UInventorySlot::RefreshData(UItemObject* InItem)
{
	if (IsValid(InItem))
	{
		RefreshData(InItem,InItem->Num);
	}
	else
	{
		RefreshData(InItem,0);
	}
	
}
