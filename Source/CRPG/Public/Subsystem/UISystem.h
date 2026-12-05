// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UI/UIBase.h"
#include "UISystem.generated.h"

/**
 * 
 */
UCLASS()
class CRPG_API UUISystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

protected:
	UPROPERTY()
	TArray<TObjectPtr<UUIBase>> UIList;
	
public:
	//通过类在列表里找到UI,没有可用的就创建新的
	template<typename WidgetT = UUIBase>
	WidgetT * LoadUI()
	{
		//UI的类名
		const FString WidgetName = WidgetT::StaticClass()->GetName();
		
		//如果列表里有可用的，刷新再拿来用
		if (WidgetT* InListUI = GetUI<WidgetT>(); IsValid(InListUI))
		{
			UE_LOG(LogTemp, Warning, TEXT("UI列表中有: %s"), *WidgetName);
			//如果已经关闭了，但还没销毁
			if (InListUI->bIsClose)
			{
				UE_LOG(LogTemp, Warning, TEXT("UI被关闭但未销毁，重新启用: %s"), *WidgetName);
				//重新加载
				InListUI->DoLoad();
			}
			return InListUI;
		}
		//否则，需要再创建一个
		
		//const FString WidgetPath = WidgetT::StaticClass()->GetPathName();
		UE_LOG(LogTemp, Warning, TEXT("重新创建一份UI: %s"), *WidgetName);
		//UI类的路径,这个教程是强行规定一个C++UI基类对应一个WBP_开头的蓝图类，之后通过基类找蓝图类用
		const FString Path = FString::Printf(TEXT("/Script/Engine.Blueprint'/Game/Widget/WBP_%s.WBP_%s_C'"),*WidgetName,*WidgetName);
		UClass* WidgetClass = LoadClass<UUIBase>(nullptr,*Path);
		if (WidgetClass)
		{
			if (WidgetT* UI= Cast<WidgetT>(CreateWidget<UUserWidget>(GetWorld(),WidgetClass)))
			{
				//UI加到视口上
				UI->AddToViewport(UI->ZOrder);
				//加载UI（刷新数据）
				UI->DoLoad();
				//新UI进列表
				UIList.Add(UI);
				//UI->OnNativeDestruct.AddUObject(this,&RemovefromList);
				return UI;
			}
		}
		
		return nullptr;
	}
	
	//通过类在列表里找到UI
	template<typename WidgetT = UUIBase>
	WidgetT * GetUI()
	{
		// UClass* ParentClass = GetParentNativeClass(WidgetT::StaticClass());
		// const TObjectPtr<UUIBase>* FoundUIClass = UIList.FindByPredicate([ParentClass](const UUIBase* UI)
		// {
		// 		return GetParentNativeClass(UI->GetClass()) == ParentClass;
		// });
		// if (FoundUIClass)
		// {
		// 	WidgetT*UI = Cast<WidgetT>(*FoundUIClass);
		// 	return UI;
		// }
		
		for (auto UI : UIList)
		{
			//找到蓝图类是C++类的子类的那个UI,这个教程里是一一对应的
			UE_LOG(LogTemp, Warning, TEXT("%s"),*UI->GetClass()->GetName());
			if (UI->GetClass()->IsChildOf(WidgetT::StaticClass()))
			{
				WidgetT* Widget = static_cast<WidgetT*>(UI);
				return Widget;
			}
		}
		return nullptr;
	}
	
	//切换UI显示/隐藏
	template<typename WidgetT = UUIBase> 
	void ToggleUI()
	{
		if (WidgetT* UI= GetUI<WidgetT>(); IsValid(UI))
		{
			UI->Toggle();
		}
		else
		{
			LoadUI<WidgetT>();
		}
	}
	
	//UI隐藏
	template<typename WidgetT = UUIBase> 
	void CloseUI()
	{
		if (WidgetT* UI= GetUI<WidgetT>(); IsValid(UI))
		{
			if (!UI->bIsClose)
			{
				UI->DoClose();
			}
		}
	}
	
	void RemovefromList(UUIBase * ToRemoveUI)
	{
		UIList.Remove(ToRemoveUI);
	}
	
	
	/*蓝图可调用函数*/
	UFUNCTION(BlueprintCallable)
	UUIBase* LoadUI(const TSubclassOf<UUIBase> UIClass)
	{
		if (!UIClass)
			return nullptr;
		
		//如果列表里有可用的，刷新再拿来用
		if (UUIBase* InListUI = GetUI(UIClass); IsValid(InListUI))
		{
			//如果已经关闭了，但还没销毁
			if (InListUI->bIsClose)
			{
				//重新加载
				InListUI->DoLoad();
			}
			return InListUI;
		}
		//否则，需要再创建一个
		UClass* TargetClass = UIClass.Get();
		//UI的类名
		const FString WidgetName = TargetClass->GetName();

		if (UUIBase* UI= Cast<UUIBase>(CreateWidget<UUserWidget>(GetWorld(),TargetClass)))
		{
			//UI加到视口上
			UI->AddToViewport(UI->ZOrder);
			//加载UI（刷新数据）
			UI->DoLoad();
			//新UI进列表
			UIList.Add(UI);
			//UI->OnNativeDestruct.AddUObject(this,&RemovefromList);
			return UI;
		}
		
		
		return nullptr;
	}
	
	/*蓝图可调用函数*/
	UFUNCTION(BlueprintCallable)
	UUIBase* GetUI(const TSubclassOf<UUIBase> UIClass)
	{
		if (!UIClass)
		{
			return nullptr;
		}
		//Get()从模板类对象UIClass里获取类指针
		UClass* TargetClass = UIClass.Get();
		
		for (auto UI : UIList)
		{	
			if (!IsValid(UI))
			{
				continue;
			}
			if (UI->GetClass()->IsChildOf(TargetClass))
			{
				return UI;
			}
		}
		return nullptr;
	}

	//UI隐藏
	UFUNCTION(BlueprintCallable)
	void CloseUI(const TSubclassOf<UUIBase> UIClass)
	{
		if (UUIBase* UI= GetUI(UIClass); IsValid(UI))
		{
			if (!UI->bIsClose)
			{
				UI->DoClose();
			}
		}
	}
	
	UFUNCTION(BlueprintCallable)
	void ToggleUI(const TSubclassOf<UUIBase> UIClass)
	{
		if (UUIBase* UI= GetUI(UIClass); IsValid(UI))
		{
			UI->Toggle();
		}
		else
		{
			LoadUI(UIClass);
		}
	}
};
