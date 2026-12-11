// Fill out your copyright notice in the Description page of Project Settings.


#include "Subsystem/DataSystem.h"

#include "asio/detail/socket_ops.hpp"

void UDataSystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	//【项目名】/Content/
	const std::string Path = TCHAR_TO_UTF8(*FPaths::ProjectContentDir());
	const bool bLoadSucced = GlobalTables.load([Path](luban::ByteBuf& ByteBuf, const std::string& Basic_String)
	{
		return ByteBuf.loadFromFile(Path + "Data/LubanGenerated/" + Basic_String + ".bytes");
	});
	if (!bLoadSucced)
	{
		UE_LOG(LogTemp, Warning, TEXT("== 数据表加载成功 =="));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("== 数据表加载失败 =="));
	}
}
	
	
