// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/AttributeMenuWidgetController.h"
#include "AttackGameTags.h"
#include "GamePlay/AttributeSet/AttackAttributeSet.h"
#include "GamePlay/AbilitySystem/AttackAbilitySystemComponent.h"
void UAttributeMenuWidgetController::BroadcastInitialValues()
{
	
	UAttackAttributeSet* AS = CastChecked<UAttackAttributeSet>(AttributeSet);
	check(AttributeInfo);

	/*
	建立映射表：GameplayTag → 获取 Attribute 的函数指针，代码更加的精简
	*/
	for (auto& pair : AS->TagtoFunctionPtr) {
		FAttackAttributeInfo Info = AttributeInfo->FindAttributeInfoForTag(pair.Key);
		Info.AttributeValue = pair.Value().GetNumericValue(AS);
		OnAttributeInfoChanged.Broadcast(Info);
	}
	/*
	建立GameplayTag->GameplayAttribute得到映射
	1.FAttributeSignature->GameplayAttribute的函数委托
	2.在AttributeSet里面建立一个TMap<FGameplayTag, FAttributeSignature> TagtoAttributes;
	*/
	//for (auto& pair : AS->TagtoAttributes) {
	//	FAttackAttributeInfo Info = AttributeInfo->FindAttributeInfoForTag(pair.Key);
	//	Info.AttributeValue = pair.Value.Execute().GetNumericValue(AS);
	//	OnAttributeInfoChanged.Broadcast(Info);
	//}
	/*
	一个一个往里面加入（不推荐比较麻烦）
	*/
	//FAttackAttributeInfo Info = AttributeInfo->FindAttributeInfoForTag(FAttackGameTags::Get().Attribute_Primary_Strength);
	//Info.AttributeValue = AS->GetStrength();
	//OnAttributeInfoChanged.Broadcast(Info);
}

void UAttributeMenuWidgetController::BindCallbacksToDependencies()
{
	const UAttackAttributeSet* AS = CastChecked<UAttackAttributeSet>(AttributeSet);
	
	for (auto& pair : AS->TagtoFunctionPtr) {
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(pair.Value()).AddLambda(
			[this,pair,AS](const FOnAttributeChangeData& Data) 
			{
				FAttackAttributeInfo Info = AttributeInfo->FindAttributeInfoForTag(pair.Key);
				Info.AttributeValue = pair.Value().GetNumericValue(AS);
				OnAttributeInfoChanged.Broadcast(Info);
			}
		);

	}
}

void UAttributeMenuWidgetController::AddAttributeInfo(TSubclassOf<UGameplayEffect> GamePlayEffectClass)
{
	UAttackAbilitySystemComponent *AttackAbilitySystemComponent=Cast<UAttackAbilitySystemComponent>(AbilitySystemComponent);
	if (AttackAbilitySystemComponent) {
		AttackAbilitySystemComponent->ServerApplyGameplayEffectToSelf(GamePlayEffectClass);
	}
}
