// Fill out your copyright notice in the Description page of Project Settings.


#include "SubState/NormalState.h"

#include "CRPGPlayerController.h"

bool UNormalState::IsTriggeringDetect()
{
	return true;
	//return Super::IsTriggeringDetect();
}

void UNormalState::MouseTriggeringAction()
{
	if (IsValid(Controller))
	{
		Controller->DoInputMove();
	}
	else
	{
		Super::MouseTriggeringAction();
	}
}

void UNormalState::MouseBeginClickAction()
{
	Super::MouseBeginClickAction();
}

void UNormalState::MouseEndClickAction()
{
	if (IsValid(Controller))
	{
		Controller->DoSimpleMove();
	}
	else
	{
		Super::MouseEndClickAction();
	}
	//Super::MouseEndClickAction();
}

void UNormalState::MouseCancelClickAction()
{
	Super::MouseCancelClickAction();
}
