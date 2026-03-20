// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Widget/AttackUserWidget.h"

void UAttackUserWidget::SetWidgetController(UObject* InWidgetController)
{
	WidgetController = InWidgetController;
	WidgetControllerSet();
}
