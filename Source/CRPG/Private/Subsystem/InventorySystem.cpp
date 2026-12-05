// Fill out your copyright notice in the Description page of Project Settings.


#include "Subsystem/InventorySystem.h"

#include "Data/ItemDataStruct.h"
#include "Item/ItemObject.h"

void UInventorySystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	ItemDataTable = LoadObject<UDataTable>(nullptr,TEXT("/Game/Data/ItemDataTable"));
	
	if (IsValid(ItemDataTable))
	{
		UE_LOG(LogTemp, Warning, TEXT("物品配置表加载成功！"));
	}
}

FItemData* UInventorySystem::FindItemDataFromDataTable(const int32 ItemID) const
{
	if (IsValid(ItemDataTable))
	{
		FItemData* ItemData = ItemDataTable->FindRow<FItemData>(FName(FString::FromInt(ItemID)),TEXT(""));
		return ItemData;
	}
	return nullptr;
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
				UE_LOG(LogTemp, Warning, TEXT("获取道具：%s"),*Item->GetItemData().Name);
			}
		}
	}
	
	return AllItems;
}

bool UInventorySystem::AddItems(const int32 ItemID, const int32 Num, const bool bAutoBroadCast)
{
	const auto ItemData = FindItemDataFromDataTable(ItemID);
	if (ItemData == nullptr)
		return false;
	
	EItemType ItemType = ItemData->ItemType;
	int32 MaxStack = ItemData->MaxStack;
	//原来有这个分类栏
	FTypeItemHolder* Holder = Inventory.Find(ItemType);
	if (!Holder)
	{
		//取引用
		Holder = &Inventory.Add(ItemType, FTypeItemHolder());
	}
	
	//取引用，不是拿复制
	auto &Items = Holder->Items;
	
	TArray<TObjectPtr<UItemObject>> SameTypeItems;
	int32 SameTypeItemNum=0;
	for (TObjectPtr<UItemObject> ItemObject : Items)
	{
		if (ItemObject && ItemObject->GetID() == ItemID)
		{
			SameTypeItems.Add(ItemObject);
			SameTypeItemNum += ItemObject->Num;
		}
	}
	
	int32 TotalNum =  SameTypeItemNum + Num;
	//有，进行堆叠分拆，先清空原来的再重新分配堆叠
	if (!SameTypeItems.IsEmpty())
	{
		for (UItemObject* SameTypeItem : SameTypeItems)
		{
			Items.Remove(SameTypeItem);
		}
	}
	//根据最大堆叠计算能拆几段堆
	while (TotalNum > 0)
	{
		UItemObject* NewItem = NewObject<UItemObject>(this);
		NewItem->Initialize(ItemID,*ItemData);
		
		int32 AddNum = FMath::Min(TotalNum, MaxStack);
		NewItem->Num = AddNum;
		TotalNum -= AddNum;
		
		Items.Add(NewItem);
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
	const auto ItemData = FindItemDataFromDataTable(ItemID);
	if (ItemData == nullptr)
		return SameTypeItems;
	
	EItemType ItemType = ItemData->ItemType;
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

UItemObject* UInventorySystem::CreateItem(const int32 ItemID)
{
	const auto ItemData = FindItemDataFromDataTable(ItemID);
	if (ItemData == nullptr)
		return nullptr;
	
	const EItemType ItemType = ItemData->ItemType;
	if (ItemType == EItemType::All)
	{
		UE_LOG(LogTemp, Warning, TEXT("物品类型异常！ItemID:%d"),ItemID);
		return nullptr;
	}
	UItemObject* NewItem = NewObject<UItemObject>(this);
	NewItem->Initialize(ItemID,*ItemData);
	return NewItem;
}

void UInventorySystem::DoItemChangedBroadcast() const
{
	if (OnItemChangedDelegate.IsBound())
	{
		OnItemChangedDelegate.Broadcast(0);
	}
}
