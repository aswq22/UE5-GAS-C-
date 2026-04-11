// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "AttackGameplayAbility.generated.h"

class UGameplayEffect;

/*
    Input/Event
        -> TryActivateAbility()
        -> CanActivateAbility()
        -> CallActivateAbility()
        -> ActivateAbility()
        -> CommitAbility()
        -> EndAbility()
*/
UCLASS()
class ATTACKPROJECT_API UAttackGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
public:

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	FGameplayTag StartupInputTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Damage")
	FScalableFloat Damage;

protected:
	UFUNCTION(BlueprintCallable, Category = "Attack|Ability")
	AActor* GetTargetActorFromAvatar() const;

	UFUNCTION(BlueprintCallable, Category = "Attack|Ability")
	FVector GetTargetLocationFromAvatar(float FallbackDistance = 600.f) const;

	FGameplayEffectSpecHandle MakeDamageEffectSpecHandle(TSubclassOf<UGameplayEffect> DamageEffectClass) const;
};
