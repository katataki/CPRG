// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <functional>

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UniversalToggle.generated.h"

class UTextBlock;
class UButton;
/**
 * 
 */
UCLASS()
class CRPG_API UUniversalToggle : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(BlueprintReadOnly,meta= (BindWidget))
	TObjectPtr<UButton> Btn;
	
	UPROPERTY(BlueprintReadOnly,meta= (BindWidget))
	TObjectPtr<UTextBlock> BtnText;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,meta= (BindWidget))
	FText TextContent;
	
	//回调函数
	std::function<void(UUniversalToggle*)> CallBack;
	
public:
	UPROPERTY(BlueprintReadOnly)
	bool bIsSelected;
	
protected:
	virtual void NativePreConstruct();
	
	
	virtual void NativeOnInitialized();

	public:	
	virtual void InitCallback(const std::function<void(UUniversalToggle*)> InCallback = nullptr);
	virtual void SetText(const FString& Text);
	void SetSelected(const bool Selected);
	
protected:
	UFUNCTION(BlueprintCallable,BlueprintImplementableEvent)
	void OnSelectBP();
	
	UFUNCTION()
	virtual void OnClickAction(); 
};
