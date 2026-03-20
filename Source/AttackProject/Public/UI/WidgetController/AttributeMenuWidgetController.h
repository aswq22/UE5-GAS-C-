// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/WidgetController/AttackWidgetController.h"
#include "Data/AttributeInfo.h"
#include "AttributeMenuWidgetController.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAttributeInfoSignature, const FAttackAttributeInfo&, Info);
/**
 * 
 */
class UGameplayEffect;
UCLASS(BlueprintType, Blueprintable)
class ATTACKPROJECT_API UAttributeMenuWidgetController : public UAttackWidgetController
{
	GENERATED_BODY()
public:

	virtual void BroadcastInitialValues() override;
	virtual void BindCallbacksToDependencies() override;
	UPROPERTY(BlueprintAssignable, Category = "GAS|Attribute")
	FAttributeInfoSignature OnAttributeInfoChanged;
protected:
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAttributeInfo> AttributeInfo;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GAS|Attribute Effect")
	TSubclassOf<UGameplayEffect> StrengthGameplayEffectClass;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GAS|Attribute Effect")
	TSubclassOf<UGameplayEffect> IntelligenceGameplayEffectClass;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GAS|Attribute Effect")
	TSubclassOf<UGameplayEffect> ReslienceGameplayEffectClass;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GAS|Attribute Effect")
	TSubclassOf<UGameplayEffect> VigorGameplayEffectClass;
	UFUNCTION(BlueprintCallable)
	void AddAttributeInfo(TSubclassOf<UGameplayEffect> GamePlayEffectClass);
	
};
