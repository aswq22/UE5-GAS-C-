// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "InputAction.h"
#include "AttackInputConfig.generated.h"

USTRUCT(BlueprintType)
struct FAttackInputAction
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	const UInputAction* InputAction=nullptr;

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag InputTag = FGameplayTag();

};
/**
 * 
 */
UCLASS()
class ATTACKPROJECT_API UAttackInputConfig : public UDataAsset
{
	GENERATED_BODY()
public:
	const UInputAction* FindInputActionForTag(const FGameplayTag& InputTag,bool bLogNotFound=false) const;
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	TArray<FAttackInputAction> AbilityInputActions;
};
