// Copyright Epic Games, Inc. All Rights Reserved.

#include "AttackProjectCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Kismet/KismetMathLibrary.h"
#include "Player/AttackPlayerController.h"
#include "Kismet/KismetSystemLibrary.h"
#include "GamePlay/Playerstate/AttackPlayerState.h"
#include "GamePlay/AbilitySystem/AttackAbilitySystemComponent.h"
#include "GamePlay/AttributeSet/AttackAttributeSet.h"
#include "UI/HUD/AttackHUD.h"
#include "AbilitySystemComponent.h"
#include "Actor/Pool/UProjectilePoolComponent.h"
DEFINE_LOG_CATEGORY(LogTemplateCharacter);

//////////////////////////////////////////////////////////////////////////
// AAttackProjectCharacter

AAttackProjectCharacter::AAttackProjectCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	ProjectilePool = CreateDefaultSubobject<UUProjectilePoolComponent>("ProjectilePool");
	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 1200.0f, 0.0f); // ...at this rotation rate

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

void AAttackProjectCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!IsLocallyControlled()) return;
	GroundSpeed = UKismetMathLibrary::VSizeXY(GetCharacterMovement()->Velocity);
	//if (GroundSpeed != 0) {
	//	GetCharacterMovement()->bOrientRotationToMovement = false;
	//	bUseControllerRotationYaw = true;
	//}
	//else {
	//	GetCharacterMovement()->bOrientRotationToMovement = true;
	//	bUseControllerRotationYaw = false;
	//}
	// 未锁定时，低频刷新候选目标
	if (TargetLockedState == ETargetLockedState::ELS_UnTargetLocked)
	{
		TargetTraceElapsed += DeltaTime;
		if (TargetTraceElapsed >= TargetTraceInterval)
		{
			TargetTrace(false);   // 不排序，只找当前最佳目标
			TargetTraceElapsed = 0.f;
		}
	}

	// 锁定状态只检查当前目标是否丢失
	AActor* Actor = Cast<AActor>(SelectActor.GetObject());
	if (TargetLockedState == ETargetLockedState::ELS_TargetLocked && Actor) {
		const float Dis_Select = FVector::DistSquared(GetActorLocation(),Actor->GetActorLocation());
		
		if (Dis_Select > LoseRadius* LoseRadius) {
			SelectActor->UnHighLight();
			SelectActor = nullptr;
			TargetLockedState = ETargetLockedState::ELS_UnTargetLocked;
			SetEightMove(false);
		}
	}

}

int32 AAttackProjectCharacter::GetPlayerLevel()
{
	AAttackPlayerState* AttackPlayerState = GetPlayerState<AAttackPlayerState>();
	check(AttackPlayerState);
	return AttackPlayerState->GetPlayerLevel();
}

void AAttackProjectCharacter::BeginPlay()
{
	// Call the base class  
	Super::BeginPlay();

	//Add Input Mapping Context
}

void AAttackProjectCharacter::PossessedBy(AController* NewController)
{
	//服务端
	Super::PossessedBy(NewController);
	InitAbilityInfo();
	AddCharacterAbilities();

}




void AAttackProjectCharacter::OnRep_PlayerState()
{
	//客户端
	Super::OnRep_PlayerState();
	InitAbilityInfo();
}
void AAttackProjectCharacter::InitAbilityInfo()
{
	AAttackPlayerState* AttackPlayerState = GetPlayerState<AAttackPlayerState>();
	check(AttackPlayerState);
	AttackPlayerState->GetAbilitySystemComponent()->InitAbilityActorInfo(AttackPlayerState, this);
	Cast<UAttackAbilitySystemComponent>(AttackPlayerState->GetAbilitySystemComponent())->AbilityActorInfoSet();
	AbilitySystemComponent = AttackPlayerState->GetAbilitySystemComponent();
	AttributeSet = AttackPlayerState->GetAttributeSet();
	if (AAttackPlayerController* AttackPlayerController = Cast<AAttackPlayerController>(GetController())) {
		if (AAttackHUD* AttackHUD = Cast<AAttackHUD>(AttackPlayerController->GetHUD())) {
			AttackHUD->InitOverlay(AttackPlayerController, AttackPlayerState, AbilitySystemComponent, AttributeSet);
		}
	}
	InitializeDefaultAttributes();

}
void AAttackProjectCharacter::LockedTarget()
{
	if (!IsLocallyControlled()) return;
	TargetTrace(false);// 锁定前刷新一次当前最佳目标
	if (GetThisActor()) {
		SetSelectActor(GetThisActor());
		if (ThisActor) ThisActor->UnHighLight();
		if (LastActor) LastActor->UnHighLight();
		SelectActor->HightLight(0.f);
		TargetLockedState = ETargetLockedState::ELS_TargetLocked;
		SetEightMove(true);
	}
}

void AAttackProjectCharacter::UnLockedTarget()
{
	if (!IsLocallyControlled()) return;
	SelectActor->UnHighLight();
	SelectActor = nullptr;
	TargetLockedState = ETargetLockedState::ELS_UnTargetLocked;
	SetEightMove(false);
}

void AAttackProjectCharacter::TargetSwitch()
{
	if (!IsLocallyControlled()) return;
	if (SelectActor == nullptr) return;
	TargetTrace(true);   // 只在这里需要排序
	if (!FilteredActors.IsEmpty()) {

		int32 CurrentIndex = FilteredActors.IndexOfByKey(SelectActor.GetObject());
		SelectActor->UnHighLight();
		if (CurrentIndex == INDEX_NONE)
		{
			SetSelectActor(FilteredActors[0]);
		}
		else {
			int32 NewIndex = (CurrentIndex +1 + FilteredActors.Num()) % FilteredActors.Num();
			SetSelectActor(FilteredActors[NewIndex]);
		}
		SelectActor->HightLight(0.f);
	}
}

void AAttackProjectCharacter::TargetTrace(bool bNeedSort)
{
	if (!IsLocallyControlled()) return;

	TArray<AActor*> HitActor;
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectType;
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(this);
	ObjectType.Add(UEngineTypes::ConvertToObjectType(ECC_Pawn));

	UKismetSystemLibrary::SphereOverlapActors(GetWorld(),
		GetActorLocation(),
		TraceRadius,
		ObjectType,
		nullptr,
		ActorsToIgnore,
		HitActor);

	// 摄像机前向
	FVector CameraForward = GetFollowCamera()->GetForwardVector();
	CameraForward.Z = 0;
	CameraForward.Normalize();

	FilteredActors.Reset(HitActor.Num());
	AActor* BestActor = nullptr;
	float BestDistSq = MAX_flt;
	const FVector MyLocation = GetActorLocation();
	for (AActor* Actor : HitActor)
	{
		if (!Actor) continue;
		if (!Actor->ActorHasTag("Enemy")) continue;
		FVector ToActor = Actor->GetActorLocation() - MyLocation;
		ToActor.Z = 0;
		ToActor.Normalize();
		if (FVector::DotProduct(CameraForward, ToActor) < 0.f) continue;
		FilteredActors.Add(Actor);
		const float DistSq = FVector::DistSquared2D(MyLocation, Actor->GetActorLocation());
		if (DistSq < BestDistSq)
		{
			BestDistSq = DistSq;
			BestActor = Actor;
		}
	}
	if (bNeedSort && FilteredActors.Num() > 1) {
		// 按距离排序
		FilteredActors.Sort([this](const AActor& A, const AActor& B) {
			return FVector::DistSquared(GetActorLocation(), A.GetActorLocation()) <
				FVector::DistSquared(GetActorLocation(), B.GetActorLocation());
			});
	}


	LastActor = ThisActor;
	ThisActor = BestActor;
	if (TargetLockedState == ETargetLockedState::ELS_TargetLocked) return;
	if (LastActor == nullptr) {
		if (ThisActor != nullptr) {
			ThisActor->HightLight(255.f);
		}
	}
	else if (LastActor != nullptr)
	{
		
		if (ThisActor == nullptr)
		{
			LastActor->UnHighLight();
			
		}
		else {
			
			if (ThisActor == LastActor) {
				//do nothing
				ThisActor->HightLight(255.f);
			}
			else {
				LastActor->UnHighLight();
				ThisActor->HightLight(255.f);
			}
		}
	}
}

void AAttackProjectCharacter::SetEightMove(bool NewIsEightMove)
{
	IsEightMove = NewIsEightMove;
	if (IsEightMove) {
		GetCharacterMovement()->bOrientRotationToMovement = false;
		bUseControllerRotationYaw = true;
	}
	else {
		GetCharacterMovement()->bOrientRotationToMovement = true;
		bUseControllerRotationYaw = false;
	}
}

//////////////////////////////////////////////////////////////////////////
// Input

//void AAttackProjectCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
//{
//	// Set up action bindings
//	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
//		
//		// Jumping
//		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
//		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
//
//		// Moving
//		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AAttackProjectCharacter::Move);
//
//		// Looking
//		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AAttackProjectCharacter::Look);
//	}
//	else
//	{
//		UE_LOG(LogTemplateCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
//	}
//}
