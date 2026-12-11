// Fill out your copyright notice in the Description page of Project Settings.


#include "Subsystem/InventorySystem.h"

#include "Data/ItemDataStruct.h"
#include "Function/GlobalFunc.h"
#include "Item/ItemObject.h"
#include "Subsystem/DataSystem.h"

void UInventorySystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	//跳过加载数据表，通过Luban加载数据
	// ItemDataTable = LoadObject<UDataTable>(nullptr,TEXT("/Game/Data/ItemDataTable"));
	//
	// if (IsValid(ItemDataTable))
	// {
	// 	UE_LOG(LogTemp, Warning, TEXT("物品配置表加载成功！"));
	// }
}




EItemType UInventorySystem::GetItemType(const int32 ItemID) const
{
	const auto ItemTable = UGlobalFunc::GetSubsystem<UDataSystem>()->GetTbItemData(ItemID);
	if (ItemTable)
	{
		return static_cast<EItemType>(ItemTable->itemData->type);
	}
	return EItemType::All;
}

TArray<UItemObject*> UInventorySystem::GetAllItems(EItemType ItemType)
{
	TArray<UItemObject*> AllItems;

	for (TTuple<EItemType, FTypeItemHolder> KV : Inventory) 
	{
		if (KV.Key == ItemType ||ItemType == EItemType::All)
		{
			for (const auto& Item : KV.Value.Items)
			{
				AllItems.Add(Item);
				//UE_LOG(LogTemp, Warning, TEXT("获取道具：%s"),*Item->GetItemData()->Name);
			}
		}
	}
	
	return AllItems;
}

bool UInventorySystem::AddItems(const int32 ItemID, const int32 Num, const bool bAutoBroadCast)
{
	
	
	EItemType ItemType = GetItemType(ItemID);
	if (ItemType == EItemType::All)
	{
		UE_LOG(LogTemp, Warning, TEXT("新增物品类型异常为ALL,物品ID为%d"),ItemID);
		return false;
	}
	//原来有这个分类栏
	FTypeItemHolder* Holder = Inventory.Find(ItemType);
	if (!Holder)
	{
		//取引用
		Holder = &Inventory.Add(ItemType, FTypeItemHolder());
	}
	
	//取引用，不是拿复制
	auto &Items = Holder->Items;
	
	TObjectPtr<UItemObject> SameTypeItem;
	
	for (const auto& ItemObject : Items)
	{
		if (ItemObject && ItemObject->GetID() == ItemID)
		{
			SameTypeItem = ItemObject;
			break;
		}
	}
	//找不到，就新增Item
	if (!IsValid(SameTypeItem))
	{
		if (Num <= 0)
		{
			//如果数量为非正数，没必要创建新Item
			return false;
		}
		SameTypeItem = CreateItem(ItemID,Num);
		Items.Add(SameTypeItem);
	}
	else
	{
		int32 SameTypeItemNum = SameTypeItem->Num + Num;
		SameTypeItem->Num = SameTypeItemNum;
		if (SameTypeItemNum <= 0)
		{
			Items.Remove(SameTypeItem);
		}
	}
	
	if (bAutoBroadCast)
	{
		//……
		if (OnItemChangedDelegate.IsBound())
		{
			OnItemChangedDelegate.Broadcast(ItemID);
		}
	}
	return true;
}

TArray<UItemObject*> UInventorySystem::GetItems(const int32 ItemID) const
{
	TArray<UItemObject*> SameTypeItems;
	
	EItemType ItemType = GetItemType(ItemID);
	if (!Inventory.Contains(ItemType))
	{
		return SameTypeItems;
	}
	//原来有这个分类栏
	
	auto Items = Inventory.FindRef(ItemType).Items;
	for (auto ItemObject : Items)
	{
		if (ItemObject->GetID() == ItemID)
		{
			SameTypeItems.Add(ItemObject);
		}
	}
	return SameTypeItems;
}

int32 UInventorySystem::GetItemNum(const int32 ItemID) const
{
	int32 TotalNum = 0;
	auto Items = GetItems(ItemID);
	for (auto Item : Items)
	{
		TotalNum += Item->Num;
	}
	return TotalNum;
}

UItemObject* UInventorySystem::CreateItem(const int32 ItemID,const int32 InNum)
{
	if (InNum<=0)
	{
		UE_LOG(LogTemp, Warning, TEXT("CreateItem异常，移除道具时，不需要创建新ItemObject!"));
	}
	const EItemType ItemType = GetItemType(ItemID);
	if (ItemType == EItemType::All)
	{
		UE_LOG(LogTemp, Warning, TEXT("物品类型异常！ItemID:%d"),ItemID);
		return nullptr;
	}
	UItemObject* NewItem = NewObject<UItemObject>(this);
	NewItem->Initialize(ItemID,InNum);
	return NewItem;
}

void UInventorySystem::CollectItem(const int32 ItemID, const int32 Num)
{
	AddItems(ItemID,Num,true);
	BroadcastItemCollect(ItemID,Num);//这个广播是告诉容器有东西过来
}

void UInventorySystem::RemoveItem(const int32 ItemID, const int32 Num)
{
	AddItems(ItemID,-Num,true);
}

void UInventorySystem::BroadcastItemChanged() const
{
	if (OnItemChangedDelegate.IsBound())
	{
		OnItemChangedDelegate.Broadcast(0);
	}
}

void UInventorySystem::BroadcastItemCollect(const int32 ItemID, const int32 Num) const
{
	if (OnItemCollectDelegate.IsBound())
	{
		OnItemCollectDelegate.Broadcast(ItemID,Num);
	}
		
}


void UInventorySystem::BroadcastOnDragStatus(const bool bIsDragging) const
{
	if (OnDragDelegate.IsBound())
	{
		OnDragDelegate.Broadcast(bIsDragging);
	}
}
