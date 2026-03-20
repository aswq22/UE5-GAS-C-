// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "BaseAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class ATTACKPROJECT_API UBaseAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaTime) override;


	UPROPERTY(BlueprintReadOnly)
	class AAttackProjectCharacter* AttackCharacter;
	UPROPERTY(BlueprintReadOnly)
	class UCharacterMovementComponent *AttackCharacterMovement;
	UPROPERTY(BlueprintReadOnly)
	float GroundSpeed;
	UPROPERTY(BlueprintReadOnly)
	float Direction;
	UPROPERTY(BlueprintReadOnly)
	FVector Velocity;
	UPROPERTY(BlueprintReadOnly)
	bool ShouldMove;
	UPROPERTY(BlueprintReadOnly)
	bool IsFalling;
	UPROPERTY(BlueprintReadOnly)
	bool IsEightMove;

};
