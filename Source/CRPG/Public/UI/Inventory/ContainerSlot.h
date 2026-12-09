// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/Inventory/InventorySlot.h"
#include "ContainerSlot.generated.h"

/**
 * 
 */
UCLASS()
class CRPG_API UContainerSlot : public UInventorySlot
{
private:
	GENERATED_BODY()
public:
	virtual void DoAutoAction() override;
	virtual void DoAcquire() override;
	virtual void DoStore() override;
	virtual void DoDiscard() override;


};
