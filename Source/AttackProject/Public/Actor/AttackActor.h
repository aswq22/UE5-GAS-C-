// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayEffectTypes.h"
#include "AttackActor.generated.h"
class UAbilitySystemComponent;
class UGameplayEffect;
UENUM(BlueprintType)
enum class EEffectApplicationPolicy:uint8
{
	ApplyOnOverlap,
	ApplyOnEndOverlap,
	DoNotApply
};
UENUM(BlueprintType)
enum class EEffectRemovePolicy:uint8
{
	RemoveOnEndOverlap,
	DoNotRemove
};
UCLASS()
class ATTACKPROJECT_API AAttackActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AAttackActor();

	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Apply Effect")
	bool bDeatoryOnEffectRemove = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Apply Effect")
	bool bApplyEffectToEnemy = false;
	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Apply Effect")
	TSubclassOf<UGameplayEffect> InstanceGameplayEffectClass;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Apply Effect")
	EEffectApplicationPolicy InstanceApplicationPolicy = EEffectApplicationPolicy::DoNotApply;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Apply Effect")
	TSubclassOf<UGameplayEffect> HasDuriationGameplayEffectClass;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Apply Effect")
	EEffectApplicationPolicy HasDuriationApplicationPolicy = EEffectApplicationPolicy::DoNotApply;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Apply Effect")
	TSubclassOf<UGameplayEffect> InfiniteGameplayEffectClass;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Apply Effect")
	EEffectApplicationPolicy InfiniteApplicationPolicy = EEffectApplicationPolicy::DoNotApply;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Apply Effect")
	EEffectRemovePolicy InfiniteRemovePolicy = EEffectRemovePolicy::RemoveOnEndOverlap;
	TMap<FActiveGameplayEffectHandle, UAbilitySystemComponent*> ActivateEffectHandles;
	UPROPERTY(EditAnywhere);
	float ActorLevel = 1.f;
	UFUNCTION(BlueprintCallable)
	void ApplyGameplayEffectToTarget(AActor* TargetActor,TSubclassOf<UGameplayEffect> GameplayEffectClass);
	UFUNCTION(BlueprintCallable)
	void OnOverlap(AActor* TargetActor);
	UFUNCTION(BlueprintCallable)
	void OnEndOverlap(AActor* TargetActor);
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
