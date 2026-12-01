// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Universal/UniversalToggle.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"

void UUniversalToggle::NativePreConstruct()
{
	Super::NativePreConstruct();
	if (!TextContent.IsEmpty())
	{
		BtnText->SetText(TextContent);
	}
}

void UUniversalToggle::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	Btn->OnClicked.AddDynamic(this,&UUniversalToggle::OnClickAction);
}

void UUniversalToggle::InitCallback(const std::function<void(UUniversalToggle*)> InCallback)
{
	CallBack = InCallback;
}

void UUniversalToggle::SetText(const FString& Text)
{
	BtnText->SetText(FText::FromString(Text));
}

void UUniversalToggle::SetSelected(const bool Selected)
{
	bIsSelected = Selected;
	OnSelectBP();
}

void UUniversalToggle::OnClickAction()
{
	UE_LOG(LogTemp, Warning, TEXT("点击按钮%s"),*TextContent.ToString());
	if (CallBack != nullptr)
	{
		CallBack(this);
	}
}
