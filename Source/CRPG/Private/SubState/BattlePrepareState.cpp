// Fill out your copyright notice in the Description page of Project Settings.


#include "SubState/BattlePrepareState.h"

#include "Function/GlobalFunc.h"
#include "Subsystem/UISystem.h"
#include "UI/GameUI.h"

void UBattlePrepareState::StateInit(ACRPGPlayerController* ControllerRef)
{
	Super::StateInit(ControllerRef);
	UGlobalFunc::GetSubsystem<UUISystem>()->GetUI<UGameUI>()->ShowBattleStartBtn(true);
}

void UBattlePrepareState::StateEnd()
{
	Super::StateEnd();
	UGlobalFunc::GetSubsystem<UUISystem>()->GetUI<UGameUI>()->ShowBattleStartBtn(false);
}
