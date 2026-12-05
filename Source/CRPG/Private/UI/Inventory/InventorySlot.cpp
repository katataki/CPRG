// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Inventory/InventorySlot.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Item/ItemObject.h"

void UInventorySlot::RefreshData(UItemObject* InItem, uint8 InNum)
{
	Data = InItem;
	Num = InNum;
	if (!Data)
	{
		UE_LOG(LogTemp, Warning, TEXT("空数据"));
		Icon->SetVisibility(ESlateVisibility::Collapsed);
		NumText->SetText(FText::FromString(""));
		NameText->SetText(FText::FromString(""));
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("数据变更：%s"),*Data->GetItemData().Name);
	Icon->SetBrushFromTexture(Data->GetItemData().Icon);
	Icon->SetVisibility(ESlateVisibility::Visible);
	if (Data->GetItemData().bIsStackable)
	{
		NumText->SetText(FText::AsNumber(Data->Num));
	}
	else
	{
		NumText->SetText(FText::FromString(""));
	}
	
	NameText->SetText(FText::FromString(Data->GetItemData().Name));
}

void UInventorySlot::RefreshData(UItemObject* InItem)
{
	if (IsValid(InItem))
	{
		RefreshData(InItem,InItem->Num);
	}
	else
	{
		RefreshData(InItem,0);
	}
	
}
