// Fill out your copyright notice in the Description page of Project Settings.


#include "GamePlay/Playerstate/AttackPlayerState.h"
#include "GamePlay/AbilitySystem/AttackAbilitySystemComponent.h"
#include "GamePlay/AttributeSet/AttackAttributeSet.h"
#include "Net/UnrealNetwork.h"
AAttackPlayerState::AAttackPlayerState()
{
	SetNetUpdateFrequency(100.f);
	AbilitySystemComponent = CreateDefaultSubobject<UAttackAbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	AttributeSet = CreateDefaultSubobject<UAttackAttributeSet>("AttributeSet");
}

UAbilitySystemComponent* AAttackPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AAttackPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AAttackPlayerState, Level);
}

void AAttackPlayerState::OnRep_Level(int32 OldLevel)
{

}
