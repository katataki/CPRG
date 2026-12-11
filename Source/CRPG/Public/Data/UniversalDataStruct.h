#pragma once

#include "CoreMinimal.h"
#include "Luban/Generated/schema.h"
#include "UniversalDataStruct.generated.h"

USTRUCT(BlueprintType)
struct FInfoData: public FTableRowBase
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "物品", DisplayName = "名称")
	FString Name;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "物品", DisplayName = "描述")
	FString Description;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "物品", DisplayName = "图标")
	FString Icon;
	
	

	FInfoData()
	:Name("?")
	,Description("?")
	,Icon("")
	{}
	
	//外部调用
	explicit FInfoData(const luban::SharedPtr<cfg::Uni::BasicInfo>& TableData)
	:Name(UTF8_TO_TCHAR(TableData->name.c_str()))
	,Description(UTF8_TO_TCHAR(TableData->des.c_str()))
	,Icon(UTF8_TO_TCHAR(TableData->icon.c_str()))
	{};
	
	static FInfoData Set(const FInfoData& Data)
	{
		FInfoData Result;
		Result.Name = Data.Name;
		Result.Description = Data.Description;
		Result.Icon = Data.Icon;
		return Result;
	}
};