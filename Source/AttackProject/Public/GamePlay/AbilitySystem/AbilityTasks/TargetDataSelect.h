// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "GameplayTagContainer.h"
#include "TargetDataSelect.generated.h"


/**
 * 
 */
struct FGameplayAbilityTargetDataHandle;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSelectTargetDataSignature, const FGameplayAbilityTargetDataHandle&, DataHandle);


UCLASS()
class ATTACKPROJECT_API UTargetDataSelect : public UAbilityTask
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, Category = "GameplayTask", meta = (HidePin = "OwningAbility", DefaultToSelf = "OwningAbility", BlueprintInteralUseOnly = "true"))
	static UTargetDataSelect* CreateTargetDataSelect(UGameplayAbility* OwningAbility);
	UPROPERTY(BlueprintAssignable)
	FSelectTargetDataSignature ValidData;

private:
	virtual void Activate() override;
	void SendSelectData();
	void OnTargetReplicatedCallback(const FGameplayAbilityTargetDataHandle& DataHandle, FGameplayTag ActivationTag);
};
