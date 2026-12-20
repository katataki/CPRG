// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CRPGPlayerController.h"
#include "CRPGStateBase.h"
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
	
	static ACRPGPlayerController* GetController()
	{
		//静态变量，仅第一次会初始化，之后会保留数据，作为缓存
		static TWeakObjectPtr<ACRPGPlayerController> CachedController;
		
		if (CachedController.IsValid())
		{
			return CachedController.Get();
		}
		
		if (!GEngine || !GEngine->GameViewport)
			return nullptr;
		
		const auto World = GEngine->GameViewport->GetWorld();
		if (World == nullptr)
			return nullptr;
		
		ACRPGPlayerController* PlayerController = Cast<ACRPGPlayerController>(World->GetFirstPlayerController());	
		CachedController = PlayerController;
		return PlayerController;
	}
	//获取GameState
	UFUNCTION(BlueprintCallable, Category = "GlobalFunc")
	static ACRPGStateBase* GetGameState()
	{
		//静态变量，仅第一次会初始化，之后会保留数据，作为缓存
		static TWeakObjectPtr<ACRPGStateBase> CachedGameState;
		
		if (CachedGameState.IsValid())
		{
			return CachedGameState.Get();
		}
		
		if (!GEngine || !GEngine->GameViewport)
			return nullptr;
		
		const auto World = GEngine->GameViewport->GetWorld();
		if (World == nullptr)
			return nullptr;
		
		ACRPGStateBase* GameState = Cast<ACRPGStateBase>(UGameplayStatics::GetGameState(World));	
		CachedGameState = GameState;
		return GameState;
	}
	//修改当前游戏子状态类型
	UFUNCTION(BlueprintCallable, Category = "GlobalFunc")
	static void SetGameStateType(const EGameStateType Type)
	{
		if (const auto GameState = GetGameState();IsValid(GameState))
		{
			GameState->SetGameStateType(Type);
		}
	}
	//获取当前游戏子状态类型
	UFUNCTION(BlueprintCallable, Category = "GlobalFunc")
	static EGameStateType GetGameStateType()
	{
		if (const auto GameState = GetGameState();IsValid(GameState))
		{
			return GameState->GetCurGameStateType();
		}
		return EGameStateType::Normal;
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
