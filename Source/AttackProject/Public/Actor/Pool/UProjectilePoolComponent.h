// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "UProjectilePoolComponent.generated.h"

class AAttackProectile;
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ATTACKPROJECT_API UUProjectilePoolComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UUProjectilePoolComponent();

	UPROPERTY(EditAnywhere)
	TSubclassOf<AAttackProectile> ProjectileClass;

	UPROPERTY(EditAnywhere)
	int32 PoolSize = 3;
	TArray<AAttackProectile*> Pool;
	AAttackProectile* GetProjectile();


protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	UFUNCTION()
	void AttachToCharacter(AActor* Actor);

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
