// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InventorySlot.generated.h"

class UUIBase;
class UItemObject;
class UTextBlock;
class UImage;
/**
 * 
 */
UCLASS()
class CRPG_API UInventorySlot : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> Icon;
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> NumText;
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> NameText;
	
	UPROPERTY()
	TObjectPtr<UItemObject> Data;
	
	UPROPERTY()
	TObjectPtr<UUIBase> ParentUI;
	
public:
	virtual void RefreshData(UItemObject* InItem);
	
	FORCEINLINE UItemObject* GetData() {return Data.Get();}
	FORCEINLINE void SetParentUI(UUIBase* InParent){ ParentUI = InParent;}
	FORCEINLINE UUIBase* GetParentUI(){return ParentUI;}
};
