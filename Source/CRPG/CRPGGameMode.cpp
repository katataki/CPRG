// Copyright Epic Games, Inc. All Rights Reserved.

#include "CRPGGameMode.h"

#include "Subsystem/UISystem.h"
#include "UI/GameUI.h"

ACRPGGameMode::ACRPGGameMode()
{
	// stub
}

void ACRPGGameMode::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Warning, TEXT("ACRPGGameMode::BeginPlay() Load GameUI"));
	GEngine->GameViewport->GetWorld()->GetGameInstance()->GetSubsystem<UUISystem>()->LoadUI<UGameUI>();
	
}
