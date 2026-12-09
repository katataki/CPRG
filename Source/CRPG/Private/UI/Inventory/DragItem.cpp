// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Inventory/DragItem.h"

#include "Components/Image.h"
#include "Item/ItemObject.h"

void UDragItem::SetContent(const UItemObject* Item)
{
	if (!Item)
	{
		return;
	}
	Icon->SetBrushFromTexture(Item->GetItemData()->Icon);
}
