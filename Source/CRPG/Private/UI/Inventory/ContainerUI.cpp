// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Inventory/ContainerUI.h"

#include "Components/Button.h"
#include "Components/WrapBox.h"
#include "Function/GlobalFunc.h"
#include "Item/ItemContainer.h"
#include "Subsystem/InventorySystem.h"
#include "UI/Inventory/InventorySlot.h"
#include "UI/Inventory/InventoryUI.h"

void UContainerUI::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	for (uint8 i =0;i < 10; i++)
	{
		AddSlot();
	}
}

void UContainerUI::BindDelegates()
{
	Super::BindDelegates();
	//绑定按钮
	CollectAllBtn->OnClicked.AddDynamic(this,&UContainerUI::CollectAll);
	CloseBtn->OnClicked.AddDynamic(this,&UContainerUI::DoCloseAction);
	//容器库存变化时刷新容器UI
	//UGlobalFunc::GetSubsystem<UInventorySystem>()->OnItemChangedDelegate.AddDynamic(this,&UInventoryUI::OnRefreshInventory);
}

void UContainerUI::UnbindDelegates()
{
	Super::UnbindDelegates();
	CloseBtn->OnClicked.Clear();
	CollectAllBtn->OnClicked.Clear();
}

void UContainerUI::ShowItems(AItemContainer* Container)
{
	ItemContainer = Container;
	const auto ContainerItems = Container->GetContainedItems();
	uint8 Index = 0;
	for (TObjectPtr<UItemObject> Item : ContainerItems)
	{
		if (Item->GetItemData().bIsStackable)
		{
			uint8 MaxStack = Item->GetItemData().MaxStack;
			if (MaxStack <= 0)
			{
				UE_LOG(LogTemp, Warning, TEXT("最大堆叠异常，道具包的道具%s的最大堆叠为%d"),*Item->GetItemData().Name,Item->GetItemData().MaxStack);
				break;
			}
			const uint8 Mod = Item->Num % MaxStack  ;
			//有余数就再加1个
			 uint8 SlotNeed = Item->Num / MaxStack + ( Mod != 0 ? 1 : 0);
			if (Item->Num <= 0)
			{
				UE_LOG(LogTemp, Warning, TEXT("空对象，清除"));
				break;
			}
			for (uint8 i = 0; i < SlotNeed;i++)
			{
				const uint8 ShowNum = SlotNeed >MaxStack ? MaxStack : Mod;
			
				if (!SlotItems.IsValidIndex(Index))
				{
					AddSlot();
				}
				SlotItems[Index++]->RefreshData(Item,ShowNum);
			}
		}
		else
		{
			for (uint8 i=0;i<Item->Num;i++)
			{
				if (!SlotItems.IsValidIndex(Index))
				{
					AddSlot();
				}
				SlotItems[Index++]->RefreshData(Item);
			}
		}
	}
	//没用上的槽，清空，到最少10个
	int32 NeedNum = FMath::Max<int32>(Index,10);
	TArray<TObjectPtr<UInventorySlot>> RemoveSlots;
	for (uint8 i = Index; i < SlotItems.Num(); i++)
	{
		SlotItems[i]->RefreshData(nullptr);
		if (i >= NeedNum)
		{
			RemoveSlots.Add(SlotItems[i]);
		}
	}
	for (TObjectPtr<UInventorySlot> InventorySlot : RemoveSlots)
	{
		RemoveSlot(InventorySlot);
	}
	//没东西，一键收集按钮隐藏掉
	CollectAllBtn->SetVisibility((Index > 0 ? ESlateVisibility::Visible : ESlateVisibility::Collapsed));
}

void UContainerUI::DoUnload()
{
	Super::DoUnload();
	ItemContainer=nullptr;
}

void UContainerUI::DoCloseAction()
{
	Super::DoCloseAction();
}

void UContainerUI::CollectItem(const int32 ItemID, const int32 Num)
{
	if (IsValid(ItemContainer))
	{
		ItemContainer->AddItem(ItemID,-Num);
		ShowItems(ItemContainer);
	}
}

void UContainerUI::CollectAll()
{
	if (IsValid(ItemContainer))
	{
		ItemContainer->RemoveAll();
		ShowItems(ItemContainer);
	}
}

void UContainerUI::AddSlot()
{
	const auto ItemSlot = CreateWidget<UInventorySlot>(this,UContainerItemClass);
	if (!ItemSlot)
	{
		return;
	}
	ContainerPanel->AddChild(ItemSlot);
	ItemSlot->RefreshData(nullptr);
	ItemSlot->SetParentUI(this);
	SlotItems.Add(ItemSlot);
}
void UContainerUI::RemoveSlot(UInventorySlot* InSlot)
{
	InSlot->RemoveFromParent();
	SlotItems.Remove(InSlot);
}
