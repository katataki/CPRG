// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Inventory/ItemTypeToggle.h"

#include "CRPG.h"

void UItemTypeToggle::RefreshData(const EItemType InItemType)
{
	ItemType=InItemType;
	SetText(ItemTypeName[static_cast<uint8>(InItemType)]);
}
