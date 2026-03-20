// Fill out your copyright notice in the Description page of Project Settings.


#include "Input/AttackInputConfig.h"

const UInputAction* UAttackInputConfig::FindInputActionForTag(const FGameplayTag& InputTag, bool bLogNotFound) const
{
	for (FAttackInputAction Action : AbilityInputActions) {
		if (Action.InputAction&&Action.InputTag.MatchesTagExact(InputTag)) {
			return Action.InputAction;
		}
	}
	if(bLogNotFound){
		UE_LOG(LogTemp,Error,TEXT("Can't Found InputAction for InputTag [%s] on AttackInputConfig [%s]."),*InputTag.ToString(),*GetNameSafe(this));
	}
	return nullptr;
}
