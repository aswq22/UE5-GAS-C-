// Fill out your copyright notice in the Description page of Project Settings.

#include "GamePlay/Abilities/AttackEnemyRangedAbility.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "AbilitySystemComponent.h"
#include "Actor/AttackProectile.h"
#include "Actor/Pool/UProjectilePoolComponent.h"
#include "AttackGameTags.h"
#include "Interface/CombatInterface.h"

void UAttackEnemyRangedAbility::ActivateAbility(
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
		AttackEventTag = FAttackGameTags::Get().Event_RangedAttack;
	}

	AttackEventTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, AttackEventTag, nullptr, false, true);
	if (AttackEventTask)
	{
		AttackEventTask->EventReceived.AddDynamic(this, &UAttackEnemyRangedAbility::OnAttackEventReceived);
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

	MontageTask->OnCompleted.AddDynamic(this, &UAttackEnemyRangedAbility::OnMontageFinished);
	MontageTask->OnBlendOut.AddDynamic(this, &UAttackEnemyRangedAbility::OnMontageFinished);
	MontageTask->OnInterrupted.AddDynamic(this, &UAttackEnemyRangedAbility::OnMontageFinished);
	MontageTask->OnCancelled.AddDynamic(this, &UAttackEnemyRangedAbility::OnMontageFinished);
	MontageTask->ReadyForActivation();
}

void UAttackEnemyRangedAbility::EndAbility(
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

void UAttackEnemyRangedAbility::SpawnProjectile(const FVector& ProjectileTargetLocation)
{
	AActor* AvatarActor = GetAvatarActorFromActorInfo();
	if (!AvatarActor || !AvatarActor->HasAuthority() || !ProjectileClass || !DamageEffectClass)
	{
		return;
	}

	ICombatInterface* CombatInterface = Cast<ICombatInterface>(AvatarActor);
	if (!CombatInterface)
	{
		return;
	}

	const FVector SpawnLocation = CombatInterface->GetCombatSocket();
	FRotator Rotation = (ProjectileTargetLocation - SpawnLocation).Rotation();
	Rotation.Pitch = 0.f;

	FTransform SpawnTransform;
	SpawnTransform.SetLocation(SpawnLocation);
	SpawnTransform.SetRotation(Rotation.Quaternion());

	UUProjectilePoolComponent* Pool = AvatarActor->FindComponentByClass<UUProjectilePoolComponent>();
	if (!Pool)
	{
		return;
	}

	AAttackProectile* Projectile = Pool->GetProjectile();
	if (!Projectile)
	{
		return;
	}

	const FGameplayEffectSpecHandle SpecHandle = MakeDamageEffectSpecHandle(DamageEffectClass);
	if (!SpecHandle.IsValid())
	{
		return;
	}

	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(
		SpecHandle,
		FAttackGameTags::Get().Damage,
		Damage.GetValueAtLevel(GetAbilityLevel()));

	Projectile->DamageEffectSpecHandle = SpecHandle;
	Projectile->SetOwner(AvatarActor);
	Projectile->SetInstigator(Cast<APawn>(AvatarActor));
	Projectile->ActivateProjectile(SpawnTransform);
}

void UAttackEnemyRangedAbility::OnAttackEventReceived(FGameplayEventData Payload)
{
	SpawnProjectile(GetTargetLocationFromAvatar(TargetFallbackDistance));
}

void UAttackEnemyRangedAbility::OnMontageFinished()
{
	if (IsActive())
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
	}
}
