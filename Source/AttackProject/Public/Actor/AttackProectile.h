// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayEffectTypes.h"
#include "AttackProectile.generated.h"
class USphereComponent;
class UProjectileMovementComponent;
class UNiagaraSystem;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDeActiveSignature, AActor* ,Projectile);
USTRUCT(BlueprintType)
struct FProjectileRepData
{
	GENERATED_BODY()

	UPROPERTY()
	bool bIsActive = false;

	UPROPERTY()
	FTransform SpawnTransform;

	UPROPERTY()
	FVector_NetQuantize100 Velocity = FVector::ZeroVector;

	UPROPERTY()
	float ServerStartTime = 0.f;
};

UCLASS()
class ATTACKPROJECT_API AAttackProectile : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties

	AAttackProectile();
	UPROPERTY(BlueprintAssignable)
	FDeActiveSignature OnDeActive;
	UPROPERTY(BlueprintReadWrite, meta = (ExposeOnSpawn = true))
	FGameplayEffectSpecHandle DamageEffectSpecHandle;
protected:
	// Called when the game starts or when spawned

	virtual void BeginPlay() override;
	virtual void Destroyed();


public:	
	// Called every frame
	UPROPERTY(ReplicatedUsing = OnRep_ProjectileActive)
	
	bool bIsActive = false;
	virtual void Tick(float DeltaTime) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	//实现对象池
	void ActivateProjectile(const FTransform& SpawnTransform);
	void DeactivateProjectile();
	void InitialProjectile();

	void SetNoCollisioin();
	void SetCollision();
	//服务器改状态，客户端跟随状态

	//UFUNCTION(NetMulticast, Reliable)
	////void Multicast_StopProjectile();
	//bool bIsActive = false;
	UFUNCTION()
	void OnRep_ProjectileActive();
private:
	FTimerHandle LifeTimer;
	float MaxTime = 4.f;
	UPROPERTY(EditDefaultsOnly)
	float LifeSpan = 4.f;
	UPROPERTY(EditAnywhere)
	TObjectPtr<USphereComponent> Sphere;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UNiagaraSystem> ImpactEffect;
	UPROPERTY(EditAnywhere)
	TObjectPtr<USoundBase> ImpactSound;
	UPROPERTY(EditAnywhere)
	TObjectPtr<USoundBase> ImpactLoopSound;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UAudioComponent> AudioComponent;
	UPROPERTY(EditAnywhere)
	bool bHit;

	UFUNCTION()
	void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);


};
