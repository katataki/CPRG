#pragma once


#include "CoreMinimal.h"
#include "GlobalEnum.generated.h"

UENUM()
enum class EItemType:uint8
{
	All = 0		UMETA(DisplayName = "全部"),
	Consumable  UMETA(DisplayName = "消耗品"),
	Weapon		UMETA(DisplayName = "武器"),
	Armor		UMETA(DisplayName = "护甲"),
	Prop		UMETA(DisplayName = "道具"),
	Collection  UMETA(DisplayName = "收集品"),
	Quest		UMETA(DisplayName = "任务道具"),
	Mundane		UMETA(DisplayName = "杂物"),
};
ENUM_RANGE_BY_FIRST_AND_LAST(EItemType,EItemType::All,EItemType::Mundane)
//声明枚举范围，方便之后遍历
UENUM()
enum class EItemQuality:uint8
{
	Poor = 0 UMETA(DisplayName = "劣等"),
	Common  UMETA(DisplayName = "普通"),
	Good  UMETA(DisplayName = "优良"),
	Epic  UMETA(DisplayName = "史诗"),
	Legendary  UMETA(DisplayName = "传说"),
};

//游戏状态
UENUM(BlueprintType)
enum class EGameStateType: uint8
{
	Normal			UMETA(DisplayName = "常规"),
	Scenario		UMETA(DisplayName = "剧情"),
	
	BattlePrepare	UMETA(DisplayName = "战斗准备"),
	PlayerBattle	UMETA(DisplayName = "玩家行动"),
	AIBattle		UMETA(DisplayName = "AI行动"),
	BattleEnd		UMETA(DisplayName = "战斗结束")
};
