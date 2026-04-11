// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "UI/Widget/AttackUserWidget.h"
#include "Engine/DataTable.h"

#include "AttackAbilitySystemComponent.generated.h"
DECLARE_MULTICAST_DELEGATE_OneParam(FEffectAssetTags,const FGameplayTagContainer&)
/**
 * 
 */

struct FStartupAbilityData;
UCLASS()
class ATTACKPROJECT_API UAttackAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
public:
	void AbilityActorInfoSet();
	FEffectAssetTags EffectAssetTags;
	UFUNCTION(Server, Reliable)
	void ServerApplyGameplayEffectToSelf( TSubclassOf<UGameplayEffect> GameplayEffectClass);
	void AddCharacterAbiilties(const TArray<FStartupAbilityData>& StartupAbilities);
	void AbilityInputTagHeld(const FGameplayTag& InputTag);
	void AbilityInputTagReleased(const FGameplayTag& InputTag);
protected:
	UFUNCTION(Client,Reliable)
	/*
	网络 RPC（Remote Procedure Call） 的一种声明方式，用来表示：这个函数由服务器调用，在客户端执行，并且保证一定会送达。
	*/
	void ClientEffectApplied(UAbilitySystemComponent* AbilitySystemComponent, const FGameplayEffectSpec& EffectSpec, FActiveGameplayEffectHandle EffectHandle);
};
