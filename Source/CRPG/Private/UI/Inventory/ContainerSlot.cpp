// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Inventory/ContainerSlot.h"

#include "Function/GlobalFunc.h"
#include "Subsystem/InventorySystem.h"

void UContainerSlot::DoAutoAction()
{
	//双击进包
	DoAcquire();
}

void UContainerSlot::DoAcquire()
{
	//到背包
	UGlobalFunc::GetSubsystem<UInventorySystem>()->CollectItem(Data->GetID(),Num);
	//Super::DoAcquire();
}

void UContainerSlot::DoStore()
{
	//Super::DoStore();
}

void UContainerSlot::DoDiscard()
{
	//Super::DoDiscard();
}
