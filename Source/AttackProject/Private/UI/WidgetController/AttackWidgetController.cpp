// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WidgetController/AttackWidgetController.h"
#include "GameplayEffectTypes.h"
void UAttackWidgetController::SetWidgetController(const FWidgetControllerParams WCParams)
{
	PlayerController = WCParams.PlayerController;
	PlayerState = WCParams.PlayerState;
	AbilitySystemComponent = WCParams.AbilitySystemComponent;
	AttributeSet = WCParams.AttributeSet;
}

void UAttackWidgetController::BroadcastInitialValues()
{
}

void UAttackWidgetController::BindCallbacksToDependencies()
{
}



