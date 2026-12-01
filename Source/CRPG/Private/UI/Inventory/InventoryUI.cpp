// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Inventory/InventoryUI.h"

#include "Components/Button.h"
#include "Components/WrapBox.h"
#include "Function/GlobalFunc.h"
#include "UI/Inventory/InventorySlot.h"
#include "Subsystem/InventorySystem.h"
#include "UI/Inventory/ItemTypeToggle.h"

void UInventoryUI::OnToggleSelected(const UUniversalToggle* SelectedToggle)
{
	//同步当前状态和表现状态
	const auto Toggle = Cast<UItemTypeToggle>(SelectedToggle);
	if (Toggle->GetItemType()==CurType)
	{
		return;
	}
	ItemTypeMap[CurType]->SetSelected(false);
	CurType = Toggle->GetItemType();
	ItemTypeMap[CurType]->SetSelected(true);
	
	RefreshData();
}

void UInventoryUI::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	//绑定页面切换
	for (const EItemType ItemType:TEnumRange<EItemType>()	)
	{
		const auto Toggle = CreateWidget<UItemTypeToggle>(this,UItemTypeToggleClass);
		Toggle->RefreshData(ItemType);
		Toggle->InitCallback([&](const UUniversalToggle* Toggle)
		{
			OnToggleSelected(Toggle);
		});
		ItemTypePanel->AddChild(Toggle);
		ItemTypeMap.Add(ItemType,Toggle);
	}
	ItemTypePanel->SetInnerSlotPadding(FVector2D(10,5));
	
	CurType = EItemType::All;
	//更新初始页签显示状态
	for (TTuple<EItemType, TObjectPtr<UItemTypeToggle>> kv : ItemTypeMap)
	{
		kv.Value->SetSelected(kv.Key == CurType);
	}
}

void UInventoryUI::BindDelegates()
{
	Super::BindDelegates();
	//绑定按退出键事件
	CloseBtn->OnClicked.AddDynamic(this,&UInventoryUI::DoCloseAction);
	//道具刷新绑定页面刷新
	UGlobalFunc::GetSubsystem<UInventorySystem>()->OnItemChangedDelegate.AddDynamic(this,&UInventoryUI::OnRefreshInventory);
}

void UInventoryUI::UnbindDelegates()
{
	Super::UnbindDelegates();
	//解除按退出键事件绑定
	CloseBtn->OnClicked.Clear();
	//道具刷新绑定页面刷新
	UGlobalFunc::GetSubsystem<UInventorySystem>()->OnItemChangedDelegate.RemoveDynamic(this,&UInventoryUI::OnRefreshInventory);
}

void UInventoryUI::DoLoad()
{
	Super::DoLoad();
	RefreshData();
}

void UInventoryUI::DoUnload()
{
	Super::DoUnload();
}

void UInventoryUI::RefreshData()
{
	auto Items = UGlobalFunc::GetSubsystem<UInventorySystem>()->GetAllItems(CurType);
	const int32 SlotNum = SlotItems.Num();
	const int32 ItemNum = Items.Num();
	const int32 Delta = SlotNum - ItemNum;

	//有多余槽位，删去
	for (int i = 0; i < Delta; ++i)
	{
		//原来的末尾是SlotNum-1,从这开始多了Delta个槽位
		SlotItems.RemoveAt(SlotNum-1-i);
	}
	//更新UI,比要显示的对象对就新建，少就删除多余的
	for (int i = 0; i < ItemNum; ++i)
	{
		if (!SlotItems.IsValidIndex(i))
		{
			//缺插槽，就新建
			AddSlot();
		}
		SlotItems[i]->RefreshData(Items[i]);
	}
}

void UInventoryUI::OnRefreshInventory(const int32 ItemID)
{
	UE_LOG(LogTemp, Warning, TEXT("背包数据刷新了"));
	RefreshData();
}

void UInventoryUI::AddSlot()
{
	const auto ItemSlot = CreateWidget<UInventorySlot>(this,UInventoryItemClass);
	InventoryPanel->AddChild(ItemSlot);
	UE_LOG(LogTemp, Warning, TEXT("当前槽位数 %d"),InventoryPanel->GetChildrenCount());
	ItemSlot->RefreshData(nullptr);
	ItemSlot->SetParentUI(this);
	SlotItems.Add(ItemSlot); 
}
