// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/ItemObject.h"

#include "Function/GlobalFunc.h"
#include "Subsystem/DataSystem.h"
#include "Subsystem/InventorySystem.h"



void UItemObject::Initialize(const int32 InItemID, const int32 InNum)
{
	//const auto InItemData = UGlobalFunc::GetSubsystem<UInventorySystem>()->FindItemDataFromDataTable(InItemID);
	const auto TbItemData = UGlobalFunc::GetSubsystem<UDataSystem>()->GetTbItemData(InItemID);
	if (!TbItemData)
	{
		ID = 0;
		Num = 0;
		InfoData = FInfoData();
		Data = FItemData();
		
	}
	else
	{
		ID = InItemID;
		Num = InNum;
		InfoData =  FInfoData(TbItemData->baiscinfo);
		Data = FItemData(TbItemData->itemData);
	}
}
