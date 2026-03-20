// Fill out your copyright notice in the Description page of Project Settings.


#include "AttackAssetManager.h"
#include "GameplayTagsManager.h"
#include "AttackGameTags.h"
#include "AbilitySystemGlobals.h"
UAttackAssetManager& UAttackAssetManager::Get()
{
	check(GEngine);
	UAttackAssetManager* AttackAssetManager = Cast<UAttackAssetManager>(GEngine->AssetManager);
	return *AttackAssetManager;

}

void UAttackAssetManager::StartInitialLoading()
{
	Super::StartInitialLoading();
	FAttackGameTags::InitializeNativeGameplayTags();

	UAbilitySystemGlobals::Get().InitGlobalData();
}
