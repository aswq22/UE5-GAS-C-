// Fill out your copyright notice in the Description page of Project Settings.
/*使用对象池会造成同步问题，需要想办法将Actor移动和方向信息从服务器同步至客户端
A. 不要再用 NetMulticast 驱动“激活/关闭”

Multicast 只适合播特效，不适合做核心状态同步。

B. 不要让 inactive 的 projectile 还保持活跃复制

复用对象池时，inactive 子弹应该进入 dormancy，避免网络浪费。

C. 不要用 bAlwaysRelevant = true

这会让所有子弹对所有客户端都保持相关，项目一大就炸带宽。

D. 不要只靠 SetCollisionResponseToChannel

切换激活/停用时，应该直接切 CollisionEnabled，更稳。

2）目标架构
发射
服务器决定发射
服务器从对象池取一个 projectile
服务器写入“启动状态”
客户端通过 OnRep 收到这个状态后本地开始模拟
命中
只有服务器做伤害判定
客户端只负责视觉/音效
命中后由服务器关闭 projectile，并同步到客户端
回收
projectile 不销毁，只进入 inactive 状态
进入 dormancy，等下次复用再唤醒


*/

#include "Actor/AttackProectile.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraSystem.h"
#include "NiagaraFunctionLibrary.h"
#include "Components/AudioComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Net/UnrealNetwork.h"
// Sets default values
AAttackProectile::AAttackProectile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	SetReplicateMovement(true);
	SetNetUpdateFrequency(100.f);
	SetMinNetUpdateFrequency(30.f);

	NetDormancy = DORM_DormantAll;//休眠
	Sphere = CreateDefaultSubobject<USphereComponent>("Sphere");
	SetRootComponent(Sphere);
	Sphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

	Sphere->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	Sphere->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Overlap);
	Sphere->SetCollisionResponseToChannel(ECollisionChannel::ECC_WorldDynamic, ECollisionResponse::ECR_Overlap);
	Sphere->SetCollisionResponseToChannel(ECollisionChannel::ECC_WorldStatic, ECollisionResponse::ECR_Overlap);
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>("ProjectileMovement");
	ProjectileMovement->InitialSpeed = 500.f;
	ProjectileMovement->MaxSpeed = 1000.f;
	ProjectileMovement->ProjectileGravityScale = 0;
	AudioComponent = CreateDefaultSubobject<UAudioComponent>("AudioComponent");
	AudioComponent->SetupAttachment(RootComponent);
	AudioComponent->bAutoActivate = false;
}



// Called when the game starts or when spawned
void AAttackProectile::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Warning, TEXT("Projectile BeginPlay: %s"), HasAuthority() ? TEXT("Server") : TEXT("Client"));
	//SetLifeSpan(LifeSpan);//有对象池不需要销毁
	Sphere->OnComponentBeginOverlap.AddDynamic(this, &AAttackProectile::OnSphereOverlap);
	//AudioComponent= UGameplayStatics::SpawnSoundAttached(ImpactLoopSound,GetRootComponent());//用“临时音效组件”，而对象池需要“可复用组件”是不可以的

	if (AudioComponent)
	{
		AudioComponent->Stop(); // 初始关闭
	}
	//DeactivateProjectile();
}


/*对象池不需要这一个*/
void AAttackProectile::Destroyed()
{
	if (!bHit&&!HasAuthority()) {
		UGameplayStatics::PlaySoundAtLocation(this, ImpactSound, GetActorLocation(), FRotator::ZeroRotator);
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ImpactEffect, GetActorLocation());
		AudioComponent->Stop();
	}
	Super::Destroyed();
}

// Called every frame
void AAttackProectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AAttackProectile::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AAttackProectile, bIsActive);
}


void AAttackProectile::ActivateProjectile(const FTransform& SpawnTransform)
{
	//if (!HasAuthority()) return;
	if (!HasAuthority()) return;

	SetNetDormancy(DORM_Awake);
	ForceNetUpdate();
	bHit = false;
	bIsActive = true;
	/*bIsActive = true;*/
	SetActorTransform(SpawnTransform);
	if (ProjectileMovement)
	{
		ProjectileMovement->StopMovementImmediately();

		ProjectileMovement->SetVelocityInLocalSpace(
			FVector::ForwardVector * ProjectileMovement->InitialSpeed
		);
		ProjectileMovement->Activate();
	}

	SetActorHiddenInGame(false);
	//SetActorEnableCollision(true);
	SetCollision();
	SetActorTickEnabled(true);
	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	// 播放循环音效
	if (AudioComponent)
	{
		AudioComponent->Play();
	}
	GetWorld()->GetTimerManager().SetTimer(
		LifeTimer,
		this,
		&AAttackProectile::DeactivateProjectile,
		MaxTime,
		false // 是否循环（false = 只执行一次）
	);
	ForceNetUpdate(); ForceNetUpdate();
}

void AAttackProectile::DeactivateProjectile()
{

	if (!HasAuthority()){
		return;
	}

	if (!bIsActive) return;   // 防重复回收
	bIsActive = false;
	if (ProjectileMovement)
	{
		ProjectileMovement->StopMovementImmediately();
		ProjectileMovement->Deactivate();
	}
	if (AudioComponent)
	{
		AudioComponent->Stop();
	}
	//GetWorld()->GetTimerManager().ClearTimer(LifeTimer);
	SetActorHiddenInGame(true);
	//SetActorEnableCollision(false);
	SetNoCollisioin();
	SetActorTickEnabled(false);
	GetWorld()->GetTimerManager().ClearTimer(LifeTimer);
	//bHit = false;
	// 清理Timer（防止重复触发）
	ForceNetUpdate();
	SetNetDormancy(DORM_DormantAll);
	OnDeActive.Broadcast(this);
	
}



void AAttackProectile::InitialProjectile()
{
	SetActorHiddenInGame(true);
	SetNoCollisioin();
	SetActorTickEnabled(false);

	bHit = false;
}

void AAttackProectile::SetNoCollisioin()
{
	Sphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AAttackProectile::SetCollision()
{
	Sphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void AAttackProectile::OnRep_ProjectileActive()
{
	SetActorHiddenInGame(!bIsActive);

	if (bIsActive)
	{
		SetCollision();
		SetActorTickEnabled(true);
		if (AudioComponent)
		{
			AudioComponent->Play();
		}
	}
	else
	{
		SetNoCollisioin();
		SetActorTickEnabled(false);
		if (AudioComponent)
		{
			AudioComponent->Stop();
		}
	}
}



void AAttackProectile::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//if (!OtherActor || OtherActor == this) return;
	//if (OtherActor == GetOwner() || OtherActor == GetInstigator()) return;
	//if (bHit) return;   // 防止重复进入
	bHit = true;
	
	UGameplayStatics::PlaySoundAtLocation(this,ImpactSound,GetActorLocation(),FRotator::ZeroRotator);
	UNiagaraFunctionLibrary::SpawnSystemAtLocation(this,ImpactEffect,GetActorLocation());
	if (AudioComponent) {
		AudioComponent->Stop();
	}
	
	if (HasAuthority()) {
		//Destroy();//无对象池机制直接摧毁
		if (DamageEffectSpecHandle.IsValid()) {
			if (UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OtherActor)) {
				TargetASC->ApplyGameplayEffectSpecToSelf(*DamageEffectSpecHandle.Data.Get());
			}
		}

	}
	DeactivateProjectile();


	
}

