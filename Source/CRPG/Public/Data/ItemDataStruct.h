#pragma once


#include "CoreMinimal.h"
#include "GlobalEnum.h"
#include "Luban/CommonMacros.h"
#include "Luban/Generated/schema.h"
#include "ItemDataStruct.generated.h"

enum class EItemQuality : uint8;

USTRUCT(BlueprintType)
struct FItemData: public FTableRowBase
{
	GENERATED_BODY()
	
	// UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "物品", DisplayName = "名称")
	// FString Name;
	//
	// UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "物品", DisplayName = "描述")
	// FString Description;
	//
	// UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "物品", DisplayName = "图标")
	// TObjectPtr<UTexture2D> Icon;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "物品", DisplayName = "类型")
	EItemType ItemType;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "物品", DisplayName = "品质")
	EItemQuality ItemQuality;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "物品", DisplayName = "重量")
	float Weight;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "物品", DisplayName = "买入价")
	float BuyPrice;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "物品", DisplayName = "卖出价")
	float SellPrice;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "物品", DisplayName = "可堆叠")
	bool bIsStackable;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "物品", DisplayName = "最大堆叠数量")
	int32 MaxStack;
	// :Name("?")
	// ,Description("?")
	// ,Icon(nullptr)
	//,
	FItemData():
	ItemType(EItemType::All)
	,ItemQuality(EItemQuality::Poor)
	,Weight(0)
	,BuyPrice(0)
	,SellPrice(0)
	,bIsStackable(false)
	,MaxStack(0)
	{}
	
	//外部调用
	explicit FItemData(const luban::SharedPtr<cfg::Item::ItemData>& TableData)
		:ItemType(static_cast<EItemType>(TableData->type))
		,ItemQuality(static_cast<EItemQuality>(TableData->quality))
		,Weight(TableData->weight)
		,BuyPrice(TableData->buy)
		,SellPrice(TableData->sell)
		,bIsStackable(TableData->stackable)
		,MaxStack(TableData->maxStack)
		{};
};

//物品包
USTRUCT(BlueprintType)
struct FItemPack
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "物品包", DisplayName = "ID")
	int32 ItemID;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "物品包", DisplayName = "ID")
	int32 Num;
	
	FItemPack()
	:ItemID(0)
	,Num(0)
	{}
};


