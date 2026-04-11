// Fill out your copyright notice in the Description page of Project Settings.


#include "GamePlay/Abilities/AttackProjectileSpell.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Actor/AttackProectile.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Actor/Pool/UProjectilePoolComponent.h"
#include "AbilitySystemComponent.h"
#include "Interface/CombatInterface.h"
#include "AttackGameTags.h"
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
		/*非对象池*/
		//AAttackProectile* Projectile = GetWorld()->SpawnActorDeferred<AAttackProectile>(ProjectileClass,
		//	SpawnTransform,
		//	GetOwningActorFromActorInfo(),
		//	Cast<APawn>(GetOwningActorFromActorInfo()),
		//	ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		//  Projectile->FinishSpawning(SpawnTransform);
		/*对象池*/

		UUProjectilePoolComponent *Pool= GetAvatarActorFromActorInfo()->FindComponentByClass<UUProjectilePoolComponent>();
		if (!Pool) return;
		AAttackProectile* Projectile = Pool->GetProjectile();
		check(Projectile);
		//Projectile->ActivateProjectile(SpawnTransform); //简单生成不同步
		const FVector LaunchVelocity = Rotation.Vector() * 1000.f;
		
		UAbilitySystemComponent *SourceASC= UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetAvatarActorFromActorInfo());
		FGameplayEffectSpecHandle SpecHandle = SourceASC->MakeOutgoingSpec(DamageEffectClass,GetAbilityLevel(),SourceASC->MakeEffectContext());
		FAttackGameTags GameplayTags = FAttackGameTags::Get();
		const float SacleDamage=Damage.GetValueAtLevel(GetAbilityLevel());
		UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle,GameplayTags.Damage, SacleDamage);
		
		// 先设置好数据
		Projectile->DamageEffectSpecHandle = SpecHandle;
		Projectile->SetOwner(GetAvatarActorFromActorInfo());
		Projectile->SetInstigator(Cast<APawn>(GetAvatarActorFromActorInfo()));

		// 再激活
		Projectile->ActivateProjectile(SpawnTransform);

		//Projectile->Mutil_Activate(SpawnTransform);
		
		//TODO: 可以在这里设置一些Projectile的属性，例如伤害等
		

	}
}
