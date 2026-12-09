// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Inventory/InventoryUI.h"

#include "Components/Button.h"
#include "Components/WrapBox.h"
#include "Function/GlobalFunc.h"
#include "UI/Inventory/InventorySlot.h"
#include "Subsystem/InventorySystem.h"
#include "UI/Inventory/DropArea.h"
#include "UI/Inventory/ItemDragDropOperation.h"
#include "UI/Inventory/ItemTypeToggle.h"

void UInventoryUI::OnToggleSelected(const UUniversalToggle* SelectedToggle)
{
	//同步当前状态和表现状态
	const auto Toggle = Cast<UItemTypeToggle>(SelectedToggle);
	if (!IsValid(Toggle))
	{
		return;
	}
	if ( Toggle->GetItemType() == CurType)
	{
		return;
	}
	ItemTypeMap[CurType]->SetSelected(false);
	CurType = Toggle->GetItemType();
	ItemTypeMap[CurType]->SetSelected(true);
	
	RefreshData();
}

void UInventoryUI::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	DropArea->SetParentUI(this);
	//绑定页面切换
	
}

void UInventoryUI::NativePreConstruct()
{
	Super::NativePreConstruct();
	
	//清空标签选项原有子项
	ItemTypePanel->ClearChildren();
	
	for (const EItemType ItemType:TEnumRange<EItemType>()	)
	{
		const auto Toggle = CreateWidget<UItemTypeToggle>(this,UItemTypeToggleClass);
		Toggle->RefreshData(ItemType);
		Toggle->InitCallback([this](const UUniversalToggle* InToggle)
		{
			OnToggleSelected(InToggle);
		});
		ItemTypePanel->AddChild(Toggle);
		ItemTypeMap.Add(ItemType,Toggle);
	}
	ItemTypePanel->SetInnerSlotPadding(FVector2D(10,5));
	
	CurType = EItemType::All;
	//更新初始页签显示状态
	for (TTuple<EItemType, TObjectPtr<UItemTypeToggle>> kv : ItemTypeMap)
	{
		kv.Value->SetSelected(kv.Key == CurType);
	}
}

void UInventoryUI::BindDelegates()
{
	Super::BindDelegates();
	if (IsValid(CloseBtn))
	{
		CloseBtn->OnClicked.AddDynamic(this, &UInventoryUI::DoCloseAction);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("[InventoryUI] CloseBtn 绑定失败，请检查 Widget 蓝图控件命名"));
	}

	if (auto* InvSys = UGlobalFunc::GetSubsystem<UInventorySystem>())
	{
		InvSys->OnItemChangedDelegate.AddDynamic(this, &UInventoryUI::OnRefreshInventory);
	}
}

void UInventoryUI::UnbindDelegates()
{
	Super::UnbindDelegates();
	//解除按退出键事件绑定
	CloseBtn->OnClicked.Clear();
	//道具刷新绑定页面刷新
	UGlobalFunc::GetSubsystem<UInventorySystem>()->OnItemChangedDelegate.RemoveDynamic(this,&UInventoryUI::OnRefreshInventory);
}

void UInventoryUI::DoLoad()
{
	Super::DoLoad();
	RefreshData();
}

void UInventoryUI::DoUnload()
{
	Super::DoUnload();
}

void UInventoryUI::RefreshData()
{
	auto Items = UGlobalFunc::GetSubsystem<UInventorySystem>()->GetAllItems(CurType);
	//更新UI,比要显示的对象多就新建，少就删除多余的
	
	uint8 Index = 0;
	for (TObjectPtr<UItemObject> Item : Items)
	{
		if (Item->GetItemData()->bIsStackable)
		{
			uint8 MaxStack = Item->GetItemData()->MaxStack;
			if (MaxStack <= 0)
			{
				UE_LOG(LogTemp, Warning, TEXT("最大堆叠异常，背包的道具%s的最大堆叠为%d"),*Item->GetItemData()->Name,Item->GetItemData()->MaxStack);
				continue;
			}
			int32 RemainingNum = Item->Num;
			const uint8 Mod = RemainingNum % MaxStack  ;
			//有余数就再加1个
			//uint8 SlotNeed = RemainingNum / MaxStack + ( Mod != 0 ? 1 : 0);
			if (RemainingNum <= 0)
			{
				UE_LOG(LogTemp, Warning, TEXT("空对象，清除"));
				continue;
			}
			//增加当前数据同ID物品槽位UI
			while (RemainingNum > 0)
			{
				const uint8 ShowNum = RemainingNum > MaxStack ? MaxStack : Mod;
				RemainingNum -= ShowNum;
				if (!SlotItems.IsValidIndex(Index))
				{
					AddSlot();
				}
				SlotItems[Index++]->RefreshData(Item,ShowNum);
			}
		}
		else
		{
			//不可堆叠就是有一个加一个槽
			for (uint8 i = 0; i<Item->Num; i++)
			{
				if (!SlotItems.IsValidIndex(Index))
				{
					AddSlot();
				}
				SlotItems[Index++]->RefreshData(Item,1);
			}
		}
	}
	//UE_LOG(LogTemp, Warning, TEXT("当前槽数：%d"),Index);
	//没用上的槽，清空，到最少20个
	int32 NeedNum = FMath::Max<int32>(Index,20);
	int32 SlotNum = SlotItems.Num();
	TArray<TObjectPtr<UInventorySlot>> RemoveSlots;
	for (uint8 i = Index; i < FMath::Max<int32>(NeedNum,SlotNum); i++)
	{
		
		if (i >= NeedNum)
		{
			RemoveSlots.Add(SlotItems[i]);
		}
		else
		{
			if (SlotItems.IsValidIndex(i))
			{
				SlotItems[i]->RefreshData(nullptr);
			}
			else
			{
				AddSlot();
			}
		}
	}
	for (TObjectPtr<UInventorySlot> InventorySlot : RemoveSlots)
	{
		RemoveSlot(InventorySlot);
	}
}

void UInventoryUI::OnRefreshInventory(const int32 ItemID)
{
	UE_LOG(LogTemp, Warning, TEXT("背包数据刷新了"));
	RefreshData();
}

void UInventoryUI::AddSlot()
{
	const auto ItemSlot = CreateWidget<UInventorySlot>(this,UInventoryItemClass);
	InventoryPanel->AddChild(ItemSlot);
	//UE_LOG(LogTemp, Warning, TEXT("当前槽位数 %d"),InventoryPanel->GetChildrenCount());
	ItemSlot->RefreshData(nullptr);
	ItemSlot->SetParentUI(this);
	SlotItems.Add(ItemSlot); 
}

void UInventoryUI::RemoveSlot(UInventorySlot * ItemSlot)
{
	ItemSlot->RemoveFromParent();
	SlotItems.Remove(ItemSlot); 
}

bool UInventoryUI::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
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
