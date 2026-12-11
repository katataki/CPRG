// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Luban/CfgBean.h"
#include "Luban/Generated/schema.h"
#include "DataSystem.generated.h"

/**
 * 
 */
UCLASS()
class CRPG_API UDataSystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
protected:
	cfg::Tables GlobalTables;

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	FORCEINLINE cfg::Tables GetGlobalTables(){return GlobalTables;}
	//cfg::Item::ItemTable是数据表行数据类型
	//cfg::Tables里读取所有配置的表类型和demo::Tbitem的表;这里变量名为item.TbItem的Item::ItemTable类型的表行数据
	FORCEINLINE std::shared_ptr<cfg::Item::ItemTable> GetTbItemData(const int32 ItemID){return GetGlobalTables().CRPGItem.get(ItemID);}
};
