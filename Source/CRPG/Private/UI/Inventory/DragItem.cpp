// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Inventory/DragItem.h"

#include "Components/Image.h"
#include "Function/GlobalFunc.h"
#include "Item/ItemObject.h"

void UDragItem::SetContent(const UItemObject* Item)
{
	if (!Item)
	{
		return;
	}
	
	const auto IconResource =  UGlobalFunc::GetCachedIcon(Item->GetInfoData().Icon);;
	if (IconResource)
	{
		Icon->SetBrushFromTexture(IconResource);
		Icon->SetVisibility(ESlateVisibility::Visible);
	}
	
}
