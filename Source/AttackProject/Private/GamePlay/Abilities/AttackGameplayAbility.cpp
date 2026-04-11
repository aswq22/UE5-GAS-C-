// Fill out your copyright notice in the Description page of Project Settings.


#include "GamePlay/Abilities/AttackGameplayAbility.h"
#include "AbilitySystemComponent.h"
#include "AIController.h"
#include "GameFramework/Character.h"
#include "GameplayEffect.h"

AActor* UAttackGameplayAbility::GetTargetActorFromAvatar() const
{
	AActor* AvatarActor = GetAvatarActorFromActorInfo();
	if (!AvatarActor)
	{
		return nullptr;
	}

	APawn* AvatarPawn = Cast<APawn>(AvatarActor);
	AAIController* AIController = AvatarPawn ? Cast<AAIController>(AvatarPawn->GetController()) : nullptr;
	if (AIController)
	{
		if (AActor* FocusActor = AIController->GetFocusActor())
		{
			return FocusActor;
		}
	}

	APlayerController* PlayerController = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
	ACharacter* PlayerCharacter = PlayerController ? PlayerController->GetCharacter() : nullptr;
	if (PlayerCharacter && PlayerCharacter != AvatarActor)
	{
		return PlayerCharacter;
	}

	return nullptr;
}

FVector UAttackGameplayAbility::GetTargetLocationFromAvatar(float FallbackDistance) const
{
	AActor* AvatarActor = GetAvatarActorFromActorInfo();
	if (!AvatarActor)
	{
		return FVector::ZeroVector;
	}

	if (AActor* TargetActor = GetTargetActorFromAvatar())
	{
		return TargetActor->GetActorLocation();
	}

	return AvatarActor->GetActorLocation() + AvatarActor->GetActorForwardVector() * FallbackDistance;
}

FGameplayEffectSpecHandle UAttackGameplayAbility::MakeDamageEffectSpecHandle(TSubclassOf<UGameplayEffect> DamageEffectClass) const
{
	if (!DamageEffectClass)
	{
		return FGameplayEffectSpecHandle();
	}

	UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo();
	if (!SourceASC)
	{
		return FGameplayEffectSpecHandle();
	}

	FGameplayEffectContextHandle EffectContext = SourceASC->MakeEffectContext();
	EffectContext.AddSourceObject(GetAvatarActorFromActorInfo());
	return SourceASC->MakeOutgoingSpec(DamageEffectClass, GetAbilityLevel(), EffectContext);
}
