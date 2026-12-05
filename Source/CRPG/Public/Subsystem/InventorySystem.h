// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Item/ItemObject.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "InventorySystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FItemChangeSignature, const int32, ItemID);
class UDataTable;
enum class EItemType : uint8;

USTRUCT()
struct FTypeItemHolder
{
	GENERATED_BODY()
	
	UPROPERTY()
	TArray<UItemObject*> Items;
	
};
/**
 * 
 */
UCLASS()
class CRPG_API UInventorySystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
protected:
	UPROPERTY()
	TObjectPtr<UDataTable> ItemDataTable;
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
		
	//在数据表里查找对应物品信息
	FItemData* FindItemDataFromDataTable(const int32 ItemID)const;
	
	UPROPERTY(BlueprintAssignable)
	FItemChangeSignature OnItemChangedDelegate;
	
protected:
	//背包容器
	UPROPERTY()	
	TMap<EItemType,FTypeItemHolder> Inventory;
	

public:
	UFUNCTION(BlueprintCallable,Category="背包系统")
	TArray<UItemObject*> GetAllItems(EItemType ItemType = EItemType::All);
	
	//背包添加物品,负数就是减少
	UFUNCTION(BlueprintCallable,Category="背包系统")
	bool AddItems(const int32 ItemID,const int32 Num = 1,const bool bAutoBroadCast= true);
	
	//在背包里找指定ID对应的某类物品
	UFUNCTION(BlueprintCallable,Category="背包系统")
	TArray<UItemObject*> GetItems(const int32 ItemID) const;

	//背包里找指定ID对应的某类物品的总数
	UFUNCTION(BlueprintCallable,Category="背包系统")
	int32 GetItemNum(const int32 ItemID) const;

	//UFUNCTION(BlueprintCallable,Category="背包系统")
	UItemObject* CreateItem(const int32 ItemID);
	
	//背包里找指定ID对应的某类物品的总数
	UFUNCTION(BlueprintCallable,Category="背包系统")
	void DoItemChangedBroadcast() const;
};
