// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/ItemObject.h"

void UItemObject::Initialize(const int32 InItemID, const FItemData& InItemData)
{
	ID = InItemID;
	Num = InItemData.MaxStack;
	Data = InItemData;
}
