// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "AttackProectile.generated.h"
class USphereComponent;
class UProjectileMovementComponent;
class UNiagaraSystem;
UCLASS()
class ATTACKPROJECT_API AAttackProectile : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AAttackProectile();

protected:
	// Called when the game starts or when spawned
	
	virtual void BeginPlay() override;
	virtual void Destoryed();
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
private:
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
