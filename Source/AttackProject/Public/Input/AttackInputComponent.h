// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "Input/AttackInputConfig.h"
#include "AttackInputComponent.generated.h"

/**
 *重写EnhancedInputComponent，添加一些功能
 */
UCLASS()
class ATTACKPROJECT_API UAttackInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()
public:




	template<class UserClass,typename PressedFuncType, typename ReleasedFuncType, typename HeldFuncType>
	void BindAbilityActions(const UAttackInputConfig* InputConfig,UserClass *Object,PressedFuncType PressedFun, ReleasedFuncType ReleasedFunc, HeldFuncType HeldFunc);
	
};

template<class UserClass, typename PressedFuncType, typename ReleasedFuncType, typename HeldFuncType>
inline void UAttackInputComponent::BindAbilityActions(const UAttackInputConfig* InputConfig, UserClass* Object, PressedFuncType PressedFun, ReleasedFuncType ReleasedFunc, HeldFuncType HeldFunc)
{
	check(InputConfig);
	for (const FAttackInputAction& Action : InputConfig->AbilityInputActions) {
		if (Action.InputAction && Action.InputTag.IsValid()) {
			if (PressedFun) {
				BindAction(Action.InputAction, ETriggerEvent::Started, Object, PressedFun,Action.InputTag);
			}
			if (ReleasedFunc) {
				BindAction(Action.InputAction, ETriggerEvent::Completed, Object, ReleasedFunc, Action.InputTag);
			}
			if (HeldFunc) {
				BindAction(Action.InputAction, ETriggerEvent::Triggered, Object, HeldFunc, Action.InputTag);
			}
		}
	}
}
