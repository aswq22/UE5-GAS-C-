// Fill out your copyright notice in the Description page of Project Settings.


#include "GamePlay/AbilitySystem/AttackAbilitySystemLibrary.h"
#include "AbilitySystemComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UI/HUD/AttackHUD.h"
#include "UI/WidgetController/AttackWidgetController.h"
#include "GamePlay/Playerstate/AttackPlayerState.h"
#include "UI/WidgetController/AttributeMenuWidgetController.h"
#include "Game/AttackGameModeBase.h"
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

void UAttackAbilitySystemLibrary::InitializeDefaultAttributes(const UObject* WorldContextObject, ECharacterClass CharacterClass, float Level, UAbilitySystemComponent* ASC)
{
	AAttackGameModeBase* AttackGameMode = Cast<AAttackGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (AttackGameMode==nullptr) return;
	AActor* AvatarActor = ASC->GetAvatarActor();
	UCharaterClassInfo* CharacterClassInfo = AttackGameMode->CharacterClassInfo;
	FCharacterClassDefaultInfo ClassDefaultInfo = CharacterClassInfo->GetClassDefaultInfo(CharacterClass);


	FGameplayEffectContextHandle PrimaryAttributesContextHandle = ASC->MakeEffectContext();
	PrimaryAttributesContextHandle.AddSourceObject(AvatarActor);
	const FGameplayEffectSpecHandle PrimaryAttributesSpecHandle = ASC->MakeOutgoingSpec(ClassDefaultInfo.PrimaryAttributes, Level, PrimaryAttributesContextHandle);
	ASC->ApplyGameplayEffectSpecToSelf(*PrimaryAttributesSpecHandle.Data.Get());

	FGameplayEffectContextHandle SecondaryAttributesContextHandle = ASC->MakeEffectContext();
	SecondaryAttributesContextHandle.AddSourceObject(AvatarActor);
	const FGameplayEffectSpecHandle SecondaryAttributesSpecHandle = ASC->MakeOutgoingSpec(CharacterClassInfo->SecondaryAttributes, Level, SecondaryAttributesContextHandle);
	ASC->ApplyGameplayEffectSpecToSelf(*SecondaryAttributesSpecHandle.Data.Get());

	FGameplayEffectContextHandle VitalAttributesContextHandle = ASC->MakeEffectContext();
	VitalAttributesContextHandle.AddSourceObject(AvatarActor);
	const FGameplayEffectSpecHandle VitalAttributesSpecHandle = ASC->MakeOutgoingSpec(CharacterClassInfo->VitalAttributes, Level, VitalAttributesContextHandle);
	ASC->ApplyGameplayEffectSpecToSelf(*VitalAttributesSpecHandle.Data.Get());
}

void UAttackAbilitySystemLibrary::GiveStartupAbilities(const UObject* WorldContextObject, UAbilitySystemComponent* ASC)
{
	AAttackGameModeBase* AttackGameMode = Cast<AAttackGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (AttackGameMode == nullptr) return;
	UCharaterClassInfo* CharacterClassInfo = AttackGameMode->CharacterClassInfo;
	for (TSubclassOf<UGameplayAbility> AbilityClass : CharacterClassInfo->CommonAbilities)
	{

		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, 1);
		ASC->GiveAbility(AbilitySpec);
	
	}
}
