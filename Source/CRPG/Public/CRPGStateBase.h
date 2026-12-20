// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SubStateBase.h"
#include "GameFramework/GameStateBase.h"
#include "Data/GlobalEnum.h"
#include "CRPGStateBase.generated.h"

/**
 * 
 */
UCLASS()
class CRPG_API ACRPGStateBase : public AGameStateBase
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	EGameStateType CurGameStateType = EGameStateType::Normal;
	
	UPROPERTY()
	TObjectPtr<USubStateBase> CurSubState;
public:
	void SetGameStateType(EGameStateType Type);
	
	FORCEINLINE EGameStateType GetCurGameStateType()const {return CurGameStateType;}
	FORCEINLINE USubStateBase* GetSubState()const {return CurSubState;}

protected:
	virtual void BeginPlay() override;
};
