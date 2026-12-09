// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Data/ItemDataStruct.h"
#include "UObject/Object.h"
#include "ItemObject.generated.h"

/**
 * 
 */
UCLASS()
class CRPG_API UItemObject : public UObject
{
	GENERATED_BODY()
	
protected:
	int32 ID;
	//物品信息
	const FItemData* Data;
public:
	int32 Num;
	
	UFUNCTION(BlueprintCallable,Category="背包系统")
	FORCEINLINE int32 GetID() const{return ID;}
	
	UFUNCTION(BlueprintPure,Category="背包系统")
	bool GetItemDataBP(FItemData& OutData) const
	{
		if (!Data)
		{
			return false; // 失败，OutData 保持蓝图默认值（安全的空结构体）
		}
		OutData = *Data; // 成功，拷贝数据
		return true;
	}
	
	FORCEINLINE const FItemData* GetItemData() const{return Data;}
	
	bool operator==(const UItemObject* OtherItem) const
	{
		return this->GetID() ==OtherItem->GetID();
	}
	virtual void Initialize(const int32 InItemID,const int32 InNum = 1);
};
