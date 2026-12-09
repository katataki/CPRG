// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/ItemContainer.h"

#include "Function/GlobalFunc.h"
#include "Subsystem/InventorySystem.h"

// Sets default values
AItemContainer::AItemContainer()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	//Mesh挂在Root组件下
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	Mesh->SetupAttachment(Root);

}

// Called when the game starts or when spawned
void AItemContainer::BeginPlay()
{
	Super::BeginPlay();
	//从只存Id和数量的Pack里解析出具体的对象Item，方便接入Inventory系统
	for (FItemPack Pack : ItemPack)
	{
		UItemObject* Item = UGlobalFunc::GetSubsystem<UInventorySystem>()->CreateItem(Pack.ItemID, Pack.Num);
		if (IsValid(Item))
		{
			
			ContainedItems.Add(Item);
		}
	}
}

// Called every frame
void AItemContainer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AItemContainer::AddItem(const int32 ItemID, const int32 Num)
{
	UItemObject* CurItem = nullptr;
	for (TObjectPtr<UItemObject>& ContainedItem : ContainedItems)
	{
		if (ContainedItem->GetID() == ItemID)
		{
			CurItem = ContainedItem;
			break;
		}
	}
	
	if (!CurItem)
	{
		CurItem = NewObject<UItemObject>(this);
		CurItem->Initialize(ItemID,Num);
		ContainedItems.Add(CurItem);
	}
	else
	{
		CurItem->Num += Num;
		if (CurItem->Num <= 0)
		{
			ContainedItems.Remove(CurItem);
		}
	}
}

void AItemContainer::RemoveItem(const int32 ItemID, const int32 Num)
{
	AddItem(ItemID, -Num);
}

void AItemContainer::RemoveAll()
{
	if (ContainedItems.Num() > 0)
	{
		for (const auto Item : ContainedItems)
		{
			UGlobalFunc::GetSubsystem<UInventorySystem>()->AddItems(Item->GetID(), Item->Num,false);
		}
		ContainedItems.Empty();
		UGlobalFunc::GetSubsystem<UInventorySystem>()->BroadcastItemChanged();
	}
}

