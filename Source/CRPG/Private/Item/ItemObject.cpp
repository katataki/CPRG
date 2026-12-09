// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/ItemObject.h"

#include "Function/GlobalFunc.h"
#include "Subsystem/InventorySystem.h"



void UItemObject::Initialize(const int32 InItemID, const int32 InNum)
{
	const auto InItemData = UGlobalFunc::GetSubsystem<UInventorySystem>()->FindItemDataFromDataTable(InItemID);
	ID = InItemID;
	Num = InNum;
	Data = InItemData;
}
