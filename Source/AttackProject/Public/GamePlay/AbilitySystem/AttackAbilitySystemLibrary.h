// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "AttackAbilitySystemLibrary.generated.h"

/**
 * 
 */
class UOverlayWidgetController;
class UAttributeMenuWidgetController;
UCLASS()
class ATTACKPROJECT_API UAttackAbilitySystemLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintPure, Category = "AttackAbilitySystemLibrry|Widget Controller")
	static  UOverlayWidgetController* GetOverlayWidgetController(const UObject* WorldContextObject);
	UFUNCTION(BlueprintPure, Category = "AttackAbilitySystemLibrry|Widget Controller")
	static  UAttributeMenuWidgetController* GetAttributeMenuWidgetController(const UObject* WorldContextObject);
};
