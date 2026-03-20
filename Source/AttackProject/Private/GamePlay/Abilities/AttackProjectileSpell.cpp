// Fill out your copyright notice in the Description page of Project Settings.


#include "GamePlay/Abilities/AttackProjectileSpell.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Actor/AttackProectile.h"
#include "Interface/CombatInterface.h"
void UAttackProjectileSpell::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	//UKismetSystemLibrary::PrintString(this, FString("ActivateAbility(C++)"), true, true, FColor::Red);
	/*const bool bIsSever = HasAuthority(&ActivationInfo);*/


	

}

void UAttackProjectileSpell::SpawnProjectile(const FVector& ProjectileTargetLocation)
{
	
	const bool bIsSever = GetAvatarActorFromActorInfo()->HasAuthority();
	if (!bIsSever) return;
	ICombatInterface* CombatInterface = Cast<ICombatInterface>(GetAvatarActorFromActorInfo());
	if (CombatInterface) {
		const FVector SpawnLocation = CombatInterface->GetCombatSocket();
		FRotator Rotation = (ProjectileTargetLocation - SpawnLocation).Rotation();
		Rotation.Pitch = 0.f;
		FTransform SpawnTransform;
		SpawnTransform.SetLocation(SpawnLocation);
		SpawnTransform.SetRotation(Rotation.Quaternion());
		AAttackProectile* Projectile = GetWorld()->SpawnActorDeferred<AAttackProectile>(ProjectileClass,
			SpawnTransform,
			GetOwningActorFromActorInfo(),
			Cast<APawn>(GetOwningActorFromActorInfo()),
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn);

		//TODO: 可以在这里设置一些Projectile的属性，例如伤害等
		Projectile->FinishSpawning(SpawnTransform);

	}
}
