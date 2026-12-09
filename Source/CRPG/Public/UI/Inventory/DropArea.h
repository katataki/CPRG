// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "Blueprint/UserWidget.h"
#include "DropArea.generated.h"

class UUIBase;
class UInventorySlot;
/**
 * 
 */
UCLASS()
class CRPG_API UDropArea : public UUserWidget
{
	GENERATED_BODY()
	
	protected:
	UPROPERTY()
	TObjectPtr<UUIBase> ParentUI;
	virtual void NativeOnInitialized() override;
	
	UFUNCTION()
	void OnItemDrop(const bool bIsDragging);
	virtual void NativeDestruct() override;

public:
	void HandleOnDrop(UInventorySlot* DropItem) const;
	FORCEINLINE void SetParentUI(UUIBase* Parent) { ParentUI = Parent; }
};
