// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "AttackGameplayAbility.generated.h"

/*
    Input / Event
          ↓
    TryActivateAbility()
          ↓
    CanActivateAbility()  (检查是否能用)
          ↓
    CallActivateAbility()
          ↓
    ActivateAbility()     ← 你自己写逻辑
          ↓
    CommitAbility()       (扣蓝 / 开CD)
          ↓
    EndAbility()          (技能结束)
 */
UCLASS()
class ATTACKPROJECT_API UAttackGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
public:
	UPROPERTY(EditDefaultsOnly, Category = "Input");
	FGameplayTag StartupInputTag;
};
