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
	if (!IsValid(Toggle))
	{
		return;
	}
	if ( Toggle->GetItemType() == CurType)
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
	
}

void UInventoryUI::NativePreConstruct()
{
	Super::NativePreConstruct();
	//清空标签选项原有子项
	ItemTypePanel->ClearChildren();
	
	for (const EItemType ItemType:TEnumRange<EItemType>()	)
	{
		const auto Toggle = CreateWidget<UItemTypeToggle>(this,UItemTypeToggleClass);
		Toggle->RefreshData(ItemType);
		Toggle->InitCallback([this](const UUniversalToggle* InToggle)
		{
			OnToggleSelected(InToggle);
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
	if (IsValid(CloseBtn))
	{
		CloseBtn->OnClicked.AddDynamic(this, &UInventoryUI::DoCloseAction);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("[InventoryUI] CloseBtn 绑定失败，请检查 Widget 蓝图控件命名"));
	}

	if (auto* InvSys = UGlobalFunc::GetSubsystem<UInventorySystem>())
	{
		InvSys->OnItemChangedDelegate.AddDynamic(this, &UInventoryUI::OnRefreshInventory);
	}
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
	//更新UI,比要显示的对象多就新建，少就删除多余的
	int32 ShowNum = FMath::Max(ItemNum,20);
	const int32 Delta = SlotNum - ItemNum;

	//有多余槽UI，删去
	for (int i = 0; i < Delta; ++i)
	{
		//原来的末尾是SlotNum-1,从这开始多了Delta个槽位
		RemoveSlot(SlotItems[SlotNum-1-i]);
	}
	
	for (int i = 0; i < ShowNum; ++i)
	{
		if (!SlotItems.IsValidIndex(i))
		{
			//缺插槽，就新建
			AddSlot();
		}
		if (Items.IsValidIndex(i))
		{
			SlotItems[i]->RefreshData(Items[i]);
		}
		else
		{
			SlotItems[i]->RefreshData(nullptr);
		}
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

void UInventoryUI::RemoveSlot(UInventorySlot * ItemSlot)
{
	ItemSlot->RemoveFromParent();
	SlotItems.Remove(ItemSlot); 
}
