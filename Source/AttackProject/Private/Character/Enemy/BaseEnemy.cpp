// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Enemy/BaseEnemy.h"
#include "GamePlay/AbilitySystem/AttackAbilitySystemComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTree.h"
#include "GamePlay/AttributeSet/AttackAttributeSet.h"
#include "AI/AttackAIController.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GamePlay/AbilitySystem/AttackAbilitySystemLibrary.h"
#include "UI/Widget/AttackUserWidget.h"
#include "AttackGameTags.h"
ABaseEnemy::ABaseEnemy()
{
	AbilitySystemComponent = CreateDefaultSubobject<UAttackAbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
	AttributeSet= CreateDefaultSubobject<UAttackAttributeSet>("AttributeSet");
	HealthBar = CreateDefaultSubobject<UWidgetComponent>("HealthBar");
	HealthBar->SetupAttachment(GetRootComponent());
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
	AttackAIController->GetBlackboardComponent()->SetValueAsBool(FName("HitReact"),false);
	AttackAIController->GetBlackboardComponent()->SetValueAsBool(FName("RangedAttacker"), CharacterClass != ECharacterClass::Warrior);
}



void ABaseEnemy::BeginPlay()
{
	Super::BeginPlay();
	GetCharacterMovement()->MaxWalkSpeed =BaseWalkSpeed;
	InitAbilityInfo();
	UAttackAbilitySystemLibrary::GiveStartupAbilities(this,AbilitySystemComponent);
	AddCharacterAbilities();
	if (UAttackUserWidget* AttackUserWidget = Cast<UAttackUserWidget>(HealthBar->GetUserWidgetObject())) {
		AttackUserWidget->SetWidgetController(this);
	}
	UAttackAttributeSet* AttackAttributeSet = CastChecked<UAttackAttributeSet>(AttributeSet);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(AttackAttributeSet->GetHealthAttribute()).AddLambda(
		[this](const FOnAttributeChangeData& Data) {
			OnHealthChanged.Broadcast(Data.NewValue);
		}
	);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(AttackAttributeSet->GetMaxHealthAttribute()).AddLambda(
		[this](const FOnAttributeChangeData& Data) {
			OnMaxHealthChanged.Broadcast(Data.NewValue);
		}
	);
	
	AbilitySystemComponent->RegisterGameplayTagEvent(FAttackGameTags::Get().HitReact,EGameplayTagEventType::NewOrRemoved).AddUObject(
		this,
		&ABaseEnemy::HitReactTagChanged
	);
	OnHealthChanged.Broadcast(AttackAttributeSet->GetHealth());
	OnMaxHealthChanged.Broadcast(AttackAttributeSet->GetMaxHealth());
}
void ABaseEnemy::HitReactTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	bHitReacting = NewCount > 0;
	GetCharacterMovement()->MaxWalkSpeed = bHitReacting ? 0.f : BaseWalkSpeed;
	if (AttackAIController && AttackAIController->GetBlackboardComponent())
	{
		AttackAIController->GetBlackboardComponent()->SetValueAsBool(FName("HitReact"), bHitReacting);
	}
}
void ABaseEnemy::InitAbilityInfo()
{
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
	Cast<UAttackAbilitySystemComponent>(AbilitySystemComponent)->AbilityActorInfoSet();
	InitializeDefaultAttributes();

}

void ABaseEnemy::InitializeDefaultAttributes() const
{
	UAttackAbilitySystemLibrary::InitializeDefaultAttributes(this,CharacterClass,Level,AbilitySystemComponent);
}

