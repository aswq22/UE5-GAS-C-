// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GamePlay/Abilities/AttackGameplayAbility.h"
#include "AttackEnemyMeleeAbility.generated.h"

class UGameplayEffect;
class UAnimMontage;

UCLASS()
class ATTACKPROJECT_API UAttackEnemyMeleeAbility : public UAttackGameplayAbility
{
	GENERATED_BODY()

public:
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool bReplicateEndAbility,
		bool bWasCancelled) override;

	UFUNCTION(BlueprintCallable, Category = "Attack|Melee")
	int32 PerformMeleeAttack();

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attack|Melee")
	TObjectPtr<UAnimMontage> AttackMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attack|Melee")
	TSubclassOf<UGameplayEffect> DamageEffectClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attack|Melee")
	float AttackRange = 180.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attack|Melee")
	float AttackRadius = 90.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attack|Melee")
	float AttackForwardOffset = 50.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attack|Melee")
	bool bUseCharacterMeshSocket = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attack|Melee")
	FName CharacterMeshSocketName = TEXT("MeleeSocket");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attack|Melee")
	FGameplayTag AttackEventTag;

private:
	UFUNCTION()
	void OnAttackEventReceived(FGameplayEventData Payload);

	UFUNCTION()
	void OnMontageFinished();

	UPROPERTY()
	TObjectPtr<class UAbilityTask_PlayMontageAndWait> MontageTask;

	UPROPERTY()
	TObjectPtr<class UAbilityTask_WaitGameplayEvent> AttackEventTask;
};
