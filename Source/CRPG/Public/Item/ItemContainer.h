// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemObject.h"
#include "GameFramework/Actor.h"
#include "ItemContainer.generated.h"

struct FItemPack;

UCLASS()
class CRPG_API AItemContainer : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AItemContainer();
protected:
	UPROPERTY(EditDefaultsOnly,BlueprintReadWrite)
	TObjectPtr<USceneComponent> Root;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> Mesh;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="配置",DisplayName= "物品包")
	TArray<FItemPack> ItemPack;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="配置",DisplayName= "物品列表")
	TArray<TObjectPtr<UItemObject>> ContainedItems;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	FORCEINLINE TArray<TObjectPtr<UItemObject>> GetContainedItems() { return ContainedItems; }
	
	void AddItem(const int32 ItemID, const int32 Num);
	void RemoveItem(const int32 ItemID, const int32 Num);
	void RemoveAll();
};
