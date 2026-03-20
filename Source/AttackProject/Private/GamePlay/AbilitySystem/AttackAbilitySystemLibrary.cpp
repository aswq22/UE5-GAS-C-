// Fill out your copyright notice in the Description page of Project Settings.


#include "GamePlay/AbilitySystem/AttackAbilitySystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "UI/HUD/AttackHUD.h"
#include "UI/WidgetController/AttackWidgetController.h"
#include "GamePlay/Playerstate/AttackPlayerState.h"
#include "UI/WidgetController/AttributeMenuWidgetController.h"
UOverlayWidgetController* UAttackAbilitySystemLibrary::GetOverlayWidgetController(const UObject* WorldContextObject)
{
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(WorldContextObject,0)) {
		if (AAttackHUD* AttackHUD = Cast<AAttackHUD>(PC->GetHUD())) {
			AAttackPlayerState* PS = PC->GetPlayerState<AAttackPlayerState>();
			UAbilitySystemComponent* ASC = PS->GetAbilitySystemComponent();
			UAttributeSet* AS = PS->GetAttributeSet();
			FWidgetControllerParams WCParams(PC, PS, ASC, AS);
			return AttackHUD->GetOverlayWidgetController(WCParams);
		}
	}
	return nullptr;
}

UAttributeMenuWidgetController* UAttackAbilitySystemLibrary::GetAttributeMenuWidgetController(const UObject* WorldContextObject)
{
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(WorldContextObject, 0)) {
		if (AAttackHUD* AttackHUD = Cast<AAttackHUD>(PC->GetHUD())) {
			AAttackPlayerState* PS = PC->GetPlayerState<AAttackPlayerState>();
			UAbilitySystemComponent* ASC = PS->GetAbilitySystemComponent();
			UAttributeSet* AS = PS->GetAttributeSet();
			FWidgetControllerParams WCParams(PC, PS, ASC, AS);
			return AttackHUD->GetAttributeMenuWidgetController(WCParams);
		}
	}
	return nullptr;
}
