// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/AssetManager.h"
#include "AttackAssetManager.generated.h"

/**
 * 
 */
UCLASS()
class ATTACKPROJECT_API UAttackAssetManager : public UAssetManager
{
	GENERATED_BODY()
public:
	static  UAttackAssetManager& Get();
protected:
	virtual void StartInitialLoading() override;
};
