// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseAnimInstance.h"
#include "AttackProject/AttackProjectCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

#include "Kismet/KismetMathLibrary.h"
void UBaseAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	AttackCharacter = Cast<AAttackProjectCharacter>(TryGetPawnOwner());
	if(AttackCharacter) AttackCharacterMovement = AttackCharacter->GetCharacterMovement();
}

void UBaseAnimInstance::NativeUpdateAnimation(float DeltaTime)
{
	Super::NativeUpdateAnimation(DeltaTime);
	if (AttackCharacter&&AttackCharacterMovement) {
		Velocity = AttackCharacterMovement->Velocity;
		GroundSpeed = UKismetMathLibrary::VSizeXY(Velocity);
		FVector Accelation = AttackCharacterMovement->GetCurrentAcceleration();
		ShouldMove = GroundSpeed > 3 && !Accelation.IsNearlyZero();
		IsFalling = AttackCharacterMovement->IsFalling();
		if (IsEightMove)
		{
			Direction = CalculateDirection(Velocity, AttackCharacter->GetControlRotation());
		}
		else
		{
			Direction = 0.f;
		}
		//Direction = CalculateDirection(Velocity, AttackCharacter->GetActorRotation());
		IsEightMove = AttackCharacter->GetIsEightMove();
		
	}
	
}
