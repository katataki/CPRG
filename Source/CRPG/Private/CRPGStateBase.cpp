// Fill out your copyright notice in the Description page of Project Settings.


#include "CRPGStateBase.h"

#include "Function/GlobalFunc.h"
#include "SubState/BattlePrepareState.h"
#include "SubState/NormalState.h"

void ACRPGStateBase::SetGameStateType(EGameStateType Type)
{
	if (CurSubState != nullptr)
	{
		//清除之前的子状态
		CurSubState->StateEnd();
		
	}
	else
	{
		switch (Type)
		{
		case EGameStateType::Normal:
		case EGameStateType::Scenario:
		
		case EGameStateType::AIBattle:
		case EGameStateType::PlayerBattle:
		case EGameStateType::BattleEnd:
			CurSubState = NewObject<UNormalState>(this);break;
		case EGameStateType::BattlePrepare:
			CurSubState = NewObject<UBattlePrepareState>(this);break;
			default:break;
		}
		if (IsValid(CurSubState))
		{
			CurSubState->StateInit(UGlobalFunc::GetController());
		}
	}
	
}

void ACRPGStateBase::BeginPlay()
{
	Super::BeginPlay();
	//初始修改子状态为Normal
	SetGameStateType(EGameStateType::Normal);
}
