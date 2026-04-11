// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/BaseCharacter.h"
#include "Interface/EnemyInterface.h"
#include "UI/WidgetController/OverlayWidgetController.h"
#include "Data/CharaterClassInfo.h"
#include "BaseEnemy.generated.h"

/**
 * 
 */
class UBehaviorTree;
class AAttackAIController;
class UWidgetComponent;
UCLASS()
class ATTACKPROJECT_API ABaseEnemy : public ABaseCharacter, public IEnemyInterface
{
	GENERATED_BODY()
	
public:
	ABaseEnemy();
	UPROPERTY(BlueprintAssignable)
	FOnAttributeChangedSignature OnHealthChanged;
	UPROPERTY(BlueprintAssignable)
	FOnAttributeChangedSignature OnMaxHealthChanged;
	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	bool bHitReacting = false;
	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	float  BaseWalkSpeed=400.f;
	virtual void HightLight(float Value) override;
	virtual void UnHighLight() override;
	virtual int32 GetPlayerLevel() override;
	virtual void PossessedBy(AController* NewController) override;
	void HitReactTagChanged(const FGameplayTag CallbackTag, int32 NewCount);
protected:
	virtual void BeginPlay() override;
	virtual void InitAbilityInfo() override;
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	int32 Level = 1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	ECharacterClass CharacterClass = ECharacterClass::Ranger;
	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<UBehaviorTree> BehaviorTree;
	UPROPERTY()
	TObjectPtr<AAttackAIController> AttackAIController;
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	TObjectPtr<UWidgetComponent> HealthBar;
	virtual void InitializeDefaultAttributes() const override;
};
