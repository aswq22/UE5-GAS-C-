// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/Pool/UProjectilePoolComponent.h"
#include "Actor/AttackProectile.h"
// Sets default values for this component's properties
UUProjectilePoolComponent::UUProjectilePoolComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


// Called when the game starts
void UUProjectilePoolComponent::BeginPlay()
{
	Super::BeginPlay();
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}
	//FVector Location = FVector;
	for (int i = 0; i < PoolSize; i++)
	{
		AAttackProectile* Projectile = GetWorld()->SpawnActor<AAttackProectile>(
			ProjectileClass
		);
		FAttachmentTransformRules AttachmentTransformRules(EAttachmentRule::KeepWorld, true);
		Projectile->AttachToActor(GetOwner(), AttachmentTransformRules);
		//Projectile->InitialProjectile();
		Projectile->InitialProjectile();
		Projectile->SetNetDormancy(ENetDormancy::DORM_DormantAll);
		Pool.Add(Projectile);
		Projectile->OnDeActive.AddDynamic(this,&UUProjectilePoolComponent::AttachToCharacter);
	}
	
	
}

void UUProjectilePoolComponent::AttachToCharacter(AActor *Actor)
{
	if (!GetOwner() || !GetOwner()->HasAuthority()) return;
	if (AAttackProectile* Projectile = Cast<AAttackProectile>(Actor)) {
		if (Pool.Contains(Projectile)) return;
		FAttachmentTransformRules AttachmentTransformRules(EAttachmentRule::KeepWorld, true);
		Projectile->AttachToActor(GetOwner(), AttachmentTransformRules);
		//Projectile->InitialProjectile();
		Projectile->InitialProjectile();
		Projectile->SetNetDormancy(ENetDormancy::DORM_DormantAll);
		Pool.Add(Projectile);

	}
}

AAttackProectile* UUProjectilePoolComponent::GetProjectile()
{
	AAttackProectile* Projectile = nullptr;

	if (Pool.Num() == 0)
	{
		Projectile = GetWorld()->SpawnActor<AAttackProectile>(ProjectileClass);
		if (!Projectile) return nullptr;

		Projectile->OnDeActive.AddDynamic(this, &UUProjectilePoolComponent::AttachToCharacter);
		Projectile->InitialProjectile();
	}
	else
	{
		Projectile = Pool[0];
		Pool.RemoveAt(0);
	}

	Projectile->SetNetDormancy(DORM_Awake);
	Projectile->ForceNetUpdate();

	return Projectile;
}


// Called every frame
void UUProjectilePoolComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

