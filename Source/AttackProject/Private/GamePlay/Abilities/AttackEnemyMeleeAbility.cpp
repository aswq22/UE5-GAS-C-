// Fill out your copyright notice in the Description page of Project Settings.

#include "GamePlay/Abilities/AttackEnemyMeleeAbility.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "AbilitySystemComponent.h"
#include "AttackGameTags.h"
#include "Engine/OverlapResult.h"
#include "GameFramework/Character.h"
#include "Components/SkeletalMeshComponent.h"

void UAttackEnemyMeleeAbility::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	if (!AttackEventTag.IsValid())
	{
		AttackEventTag = FAttackGameTags::Get().Event_MeleeAttack;
	}

	AttackEventTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, AttackEventTag, nullptr, false, true);
	if (AttackEventTask)
	{
		AttackEventTask->EventReceived.AddDynamic(this, &UAttackEnemyMeleeAbility::OnAttackEventReceived);
		AttackEventTask->ReadyForActivation();
	}

	if (!AttackMontage)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
		this,
		NAME_None,
		AttackMontage);
	if (!MontageTask)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	MontageTask->OnCompleted.AddDynamic(this, &UAttackEnemyMeleeAbility::OnMontageFinished);
	MontageTask->OnBlendOut.AddDynamic(this, &UAttackEnemyMeleeAbility::OnMontageFinished);
	MontageTask->OnInterrupted.AddDynamic(this, &UAttackEnemyMeleeAbility::OnMontageFinished);
	MontageTask->OnCancelled.AddDynamic(this, &UAttackEnemyMeleeAbility::OnMontageFinished);
	MontageTask->ReadyForActivation();
}

void UAttackEnemyMeleeAbility::EndAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility,
	bool bWasCancelled)
{
	if (AttackEventTask)
	{
		AttackEventTask->EndTask();
		AttackEventTask = nullptr;
	}

	if (MontageTask)
	{
		MontageTask->EndTask();
		MontageTask = nullptr;
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

int32 UAttackEnemyMeleeAbility::PerformMeleeAttack()
{
	AActor* AvatarActor = GetAvatarActorFromActorInfo();
	if (!AvatarActor || !AvatarActor->HasAuthority() || !DamageEffectClass)
	{
		return 0;
	}

	FVector StartLocation = AvatarActor->GetActorLocation() + AvatarActor->GetActorForwardVector() * AttackForwardOffset;
	if (bUseCharacterMeshSocket)
	{
		if (ACharacter* Character = Cast<ACharacter>(AvatarActor))
		{
			if (USkeletalMeshComponent* MeshComponent = Character->GetMesh())
			{
				if (CharacterMeshSocketName != NAME_None && MeshComponent->DoesSocketExist(CharacterMeshSocketName))
				{
					StartLocation = MeshComponent->GetSocketLocation(CharacterMeshSocketName);
				}
			}
		}
	}

	const FVector TargetLocation = GetTargetLocationFromAvatar(AttackRange);
	FVector AttackDirection = (TargetLocation - StartLocation).GetSafeNormal2D();
	if (AttackDirection.IsNearlyZero())
	{
		AttackDirection = AvatarActor->GetActorForwardVector().GetSafeNormal2D();
	}

	const FVector EndLocation = StartLocation + AttackDirection * AttackRange;
	FCollisionObjectQueryParams ObjectQueryParams;
	ObjectQueryParams.AddObjectTypesToQuery(ECC_Pawn);

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(EnemyMeleeAttack), false, AvatarActor);
	TArray<FOverlapResult> OverlapResults;
	GetWorld()->OverlapMultiByObjectType(
		OverlapResults,
		EndLocation,
		FQuat::Identity,
		ObjectQueryParams,
		FCollisionShape::MakeSphere(AttackRadius),
		QueryParams);

	const FGameplayEffectSpecHandle DamageSpecHandle = MakeDamageEffectSpecHandle(DamageEffectClass);
	if (!DamageSpecHandle.IsValid())
	{
		return 0;
	}

	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(
		DamageSpecHandle,
		FAttackGameTags::Get().Damage,
		Damage.GetValueAtLevel(GetAbilityLevel()));

	TSet<TObjectPtr<AActor>> HitActors;
	for (const FOverlapResult& OverlapResult : OverlapResults)
	{
		AActor* TargetActor = OverlapResult.GetActor();
		if (!TargetActor || TargetActor == AvatarActor || HitActors.Contains(TargetActor))
		{
			continue;
		}

		if (UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor))
		{
			TargetASC->ApplyGameplayEffectSpecToSelf(*DamageSpecHandle.Data.Get());
			HitActors.Add(TargetActor);
		}
	}

	return HitActors.Num();
}

void UAttackEnemyMeleeAbility::OnAttackEventReceived(FGameplayEventData Payload)
{
	PerformMeleeAttack();
}

void UAttackEnemyMeleeAbility::OnMontageFinished()
{
	if (IsActive())
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
	}
}
