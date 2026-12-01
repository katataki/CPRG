// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/GameUI.h"

#include "Function/GlobalFunc.h"
#include "Subsystem/UISystem.h"
#include "UI/Inventory/InventoryUI.h"

class UUISystem;

void UGameUI::NativeOnInitialized()
{
	Super::NativeOnInitialized();
}

void UGameUI::BindDelegates()
{
	Super::BindDelegates();
	InventoryBtn->OnClicked.AddDynamic(this,&UGameUI::ToggleInventoryUI);
	UE_LOG(LogTemp, Warning, TEXT("绑定按下"));
}

void UGameUI::UnbindDelegates()
{
	Super::UnbindDelegates();
	InventoryBtn->OnClicked.Clear();
}

void UGameUI::ToggleInventoryUI()
{
	UE_LOG(LogTemp, Warning, TEXT("触发"));
	UGlobalFunc::GetSubsystem<UUISystem>()->ToggleUI<UInventoryUI>();
}
