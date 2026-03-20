// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/AttackActor.h"
#include "Components/SphereComponent.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "GameplayEffect.h"
#include "GamePlay/AttributeSet/AttackAttributeSet.h"
#include "GamePlay/AbilitySystem/AttackAbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
// Sets default values
AAttackActor::AAttackActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent")));

}


void AAttackActor::ApplyGameplayEffectToTarget(AActor* TargetActor, TSubclassOf<UGameplayEffect> GameplayEffectClass)
{
	const bool bIsEnemy = TargetActor->ActorHasTag(FName("Enemy"));
	if (bIsEnemy && !bApplyEffectToEnemy) return;
	IAbilitySystemInterface* ASInterface = Cast<IAbilitySystemInterface>(TargetActor);

	if (ASInterface) {
		UAbilitySystemComponent *TargetASC=ASInterface->GetAbilitySystemComponent();
		check(GameplayEffectClass);
		FGameplayEffectContextHandle EffectContextHandle = TargetASC->MakeEffectContext();
		EffectContextHandle.AddSourceObject(this);
		FGameplayEffectSpecHandle EffectSpecHandle = TargetASC->MakeOutgoingSpec(GameplayEffectClass,ActorLevel,EffectContextHandle);
		const FActiveGameplayEffectHandle ActiveEffectHandle = TargetASC->ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data.Get());
		const bool bIsInfinite=EffectSpecHandle.Data.Get()->Def.Get()->DurationPolicy == EGameplayEffectDurationType::Infinite;
		if (bIsInfinite && InfiniteRemovePolicy==EEffectRemovePolicy::RemoveOnEndOverlap) {
			ActivateEffectHandles.Add(ActiveEffectHandle, TargetASC);

		}
		if (bDeatoryOnEffectRemove && EffectSpecHandle.Data.Get()->Def.Get()->DurationPolicy != EGameplayEffectDurationType::Infinite) {
			Destroy();
		}
	}
	
	
}

void AAttackActor::OnOverlap(AActor* TargetActor)
{
	const bool bIsEnemy = TargetActor->ActorHasTag(FName("Enemy"));
	if (bIsEnemy && !bApplyEffectToEnemy) return;
	if (InstanceApplicationPolicy == EEffectApplicationPolicy::ApplyOnOverlap) {
		ApplyGameplayEffectToTarget(TargetActor, InstanceGameplayEffectClass);
	}
	if (HasDuriationApplicationPolicy == EEffectApplicationPolicy::ApplyOnOverlap) {
		ApplyGameplayEffectToTarget(TargetActor, HasDuriationGameplayEffectClass);
	}
	if(InfiniteApplicationPolicy==EEffectApplicationPolicy::ApplyOnOverlap){
		ApplyGameplayEffectToTarget(TargetActor, InfiniteGameplayEffectClass);
	}
}

void AAttackActor::OnEndOverlap(AActor* TargetActor)
{
	const bool bIsEnemy = TargetActor->ActorHasTag(FName("Enemy"));
	if (bIsEnemy && !bApplyEffectToEnemy) return;
	if (InstanceApplicationPolicy == EEffectApplicationPolicy::ApplyOnEndOverlap) {
		ApplyGameplayEffectToTarget(TargetActor, InstanceGameplayEffectClass);
	}
	if (HasDuriationApplicationPolicy == EEffectApplicationPolicy::ApplyOnEndOverlap) {
		ApplyGameplayEffectToTarget(TargetActor, HasDuriationGameplayEffectClass);
	}
	if(InfiniteApplicationPolicy==EEffectApplicationPolicy::ApplyOnEndOverlap){
		ApplyGameplayEffectToTarget(TargetActor, InfiniteGameplayEffectClass);
	}
	if (InfiniteRemovePolicy == EEffectRemovePolicy::RemoveOnEndOverlap) {
		UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);
		if(!IsValid(TargetASC)){
			return;
		}
		TArray<FActiveGameplayEffectHandle> HandleToReomve;
		for (auto Handlepair : ActivateEffectHandles) {
			if(Handlepair.Value==TargetASC){
				
				TargetASC->RemoveActiveGameplayEffect(Handlepair.Key,1);
				HandleToReomve.Add(Handlepair.Key);
			}
		}
		for (auto& Handle : HandleToReomve) {
			ActivateEffectHandles.FindAndRemoveChecked(Handle);
		}
	}
}

// Called when the game starts or when spawned
void AAttackActor::BeginPlay()
{
	Super::BeginPlay();

}

// Called every frame
void AAttackActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

