// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Enemy/BaseEnemy.h"
#include "GamePlay/AbilitySystem/AttackAbilitySystemComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTree.h"
#include "GamePlay/AttributeSet/AttackAttributeSet.h"
#include "AI/AttackAIController.h"
#include "GameFramework/CharacterMovementComponent.h"
ABaseEnemy::ABaseEnemy()
{
	AbilitySystemComponent = CreateDefaultSubobject<UAttackAbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
	AttributeSet= CreateDefaultSubobject<UAttackAttributeSet>("AttributeSet");
	Tags.Add(FName("Enemy"));
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bUseControllerDesiredRotation = true;
}
void ABaseEnemy::HightLight(float Value)
{
	GetMesh()->SetRenderCustomDepth(true);
	GetMesh()->SetCustomDepthStencilValue(Value);
}

void ABaseEnemy::UnHighLight()
{
	GetMesh()->SetRenderCustomDepth(false);
}

int32 ABaseEnemy::GetPlayerLevel()
{
	return Level;
}

void ABaseEnemy::PossessedBy(AController* NewController)

{
	Super::PossessedBy(NewController);
	if (!HasAuthority()) return;
	AttackAIController=Cast<AAttackAIController>(NewController);

	AttackAIController->GetBlackboardComponent()->InitializeBlackboard(*BehaviorTree->BlackboardAsset);
	AttackAIController->RunBehaviorTree(BehaviorTree);
}

void ABaseEnemy::BeginPlay()
{
	Super::BeginPlay();
	InitAbilityInfo();
}

void ABaseEnemy::InitAbilityInfo()
{
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
	Cast<UAttackAbilitySystemComponent>(AbilitySystemComponent)->AbilityActorInfoSet();
}

