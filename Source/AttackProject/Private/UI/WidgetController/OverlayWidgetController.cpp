// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/OverlayWidgetController.h"
#include "GamePlay/AttributeSet/AttackAttributeSet.h"
#include "GamePlay/AbilitySystem/AttackAbilitySystemComponent.h"
#include "AbilitySystemComponent.h"
void UOverlayWidgetController::BroadcastInitialValues()
{
	UAttackAttributeSet* AttackAttributeSet = Cast<UAttackAttributeSet>(AttributeSet);
	if(AttackAttributeSet) {
		OnHealthChanged.Broadcast(AttackAttributeSet->GetHealth());
		OnMaxHealthChanged.Broadcast(AttackAttributeSet->GetMaxHealth());
		OnManaChanged.Broadcast(AttackAttributeSet->GetMana());
		OnMaxManaChanged.Broadcast(AttackAttributeSet->GetMaxMana());
	}
	

}

void UOverlayWidgetController::BindCallbacksToDependencies()
{
	const UAttackAttributeSet* AttackAttributeSet = Cast<UAttackAttributeSet>(AttributeSet);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
		AttackAttributeSet->GetHealthAttribute()).AddUObject(this, &UOverlayWidgetController::HealthChanged);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
		AttackAttributeSet->GetMaxHealthAttribute()).AddUObject(this, &UOverlayWidgetController::MaxHealthChanged);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
		AttackAttributeSet->GetManaAttribute()).AddUObject(this, &UOverlayWidgetController::ManaChanged);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
		AttackAttributeSet->GetMaxManaAttribute()).AddUObject(this, &UOverlayWidgetController::MaxManaChanged);
	//接收AbilitySystemComponent的EffectAssetTags传过来的AssetTags
	Cast<UAttackAbilitySystemComponent>(AbilitySystemComponent)->EffectAssetTags.AddLambda(
		[this](const FGameplayTagContainer& AssestTags) {
			for (const FGameplayTag &Tag : AssestTags) {
				/*const FString Msg = FString::Printf(TEXT("GE  Tag: %s"), *Tag.ToString());*/
				FGameplayTag MessageTag = FGameplayTag::RequestGameplayTag(FName("Message"));
				if (Tag.MatchesTag(MessageTag)) {
					FUIWidgetTableRow* Row = GetDataTableRowByTag<FUIWidgetTableRow>(MessageWidgetDataTable, Tag);
					//向UI广播Row数据，UI接收后生成对应的Widget
					OnUIWidgetRow.Broadcast(*Row);
				}
				

				/*GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, Msg);*/
			}
		}
	);
}

void UOverlayWidgetController::HealthChanged(const FOnAttributeChangeData &Data) const
{
	OnHealthChanged.Broadcast(Data.NewValue);
}

void UOverlayWidgetController::MaxHealthChanged(const FOnAttributeChangeData &Data) const
{
	OnMaxHealthChanged.Broadcast(Data.NewValue);
}

void UOverlayWidgetController::ManaChanged(const FOnAttributeChangeData& Data) const
{
	OnManaChanged.Broadcast(Data.NewValue);
}

void UOverlayWidgetController::MaxManaChanged(const FOnAttributeChangeData& Data) const
{
	OnMaxManaChanged.Broadcast(Data.NewValue);
}
