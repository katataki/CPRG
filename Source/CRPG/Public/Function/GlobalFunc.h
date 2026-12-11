// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "GlobalFunc.generated.h"

/**
 * 
 */
UCLASS()
class CRPG_API UGlobalFunc : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:	
	template<typename TargetClass = UGameInstanceSubsystem>
	static TargetClass* GetSubsystem()
	{
		//静态变量，仅第一次会初始化，之后会保留数据，作为缓存
		static TWeakObjectPtr<TargetClass> CachedSubsystem;
		
		if (CachedSubsystem.IsValid())
		{
			//UE_LOG(LogTemp, Warning, TEXT("此Subsystem有缓存: %s"),*CachedSubsystem->GetClass()->GetName());
			return CachedSubsystem.Get();
		}
		
		if (!GEngine || !GEngine->GameViewport)
			return nullptr;
		
		const auto World = GEngine->GameViewport->GetWorld();
		if (World == nullptr)
			return nullptr;
		const auto Gameinstance = World->GetGameInstance();
		if (Gameinstance == nullptr)
			return nullptr;
		
		TargetClass* Subsystem = Gameinstance->GetSubsystem<TargetClass>();	
		CachedSubsystem = Subsystem;
		return Subsystem;
	}
	
	
	//获取缓存图标
	static UTexture2D* GetCachedIcon(const FString& IconName)
	{
		static TMap<FString, UTexture2D*> CachedIcons;
		
		if (!CachedIcons.Contains(IconName))
		{	
			const auto IconResourse = LoadObject<UTexture2D>(nullptr,*IconName);
			if (IsValid(IconResourse))
			{
				CachedIcons.Add(IconName, IconResourse);
				return IconResourse;
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("加载纹理失败，图片路径为%s"),*IconName);
				// const auto DefaultIconResourse = LoadObject<UTexture2D>(nullptr,TEXT("/Engine/EngineResources/AICON-Green.AICON-Green"));
				// if (IsValid(DefaultIconResourse))
				// {	
				// 	return DefaultIconResourse;
				// }
				// else
				// {
				// 	return nullptr;
				// }
			}
				
		}
		return CachedIcons[IconName];
	}
};
