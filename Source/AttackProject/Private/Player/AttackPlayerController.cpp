// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/AttackPlayerController.h"
#include "AttackProject/AttackProjectCharacter.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "GameplayTagContainer.h"
#include "Input/AttackInputComponent.h"
#include "GameFramework/Character.h"
#include "GamePlay/AbilitySystem/AttackAbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
AAttackPlayerController::AAttackPlayerController()
{
	bReplicates = true;

}

void AAttackPlayerController::BeginPlay()
{
	Super::BeginPlay();
	check(DefaultMappingContext);

	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (Subsystem) {
		Subsystem->AddMappingContext(DefaultMappingContext, 0);
	}
	
	//bShowMouseCursor = true;
	//DefaultMouseCursor = EMouseCursor::Default;
	//FInputModeGameAndUI InputModeData;
	//InputModeData.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	//InputModeData.SetHideCursorDuringCapture(false);
	//SetInputMode(InputModeData);

}
UAttackAbilitySystemComponent* AAttackPlayerController::GetAsc()
{
	if (AttackAbilitySystemComponent == nullptr) {
		AttackAbilitySystemComponent = Cast<UAttackAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn<APawn>()));
	}
	return AttackAbilitySystemComponent;
}
void AAttackPlayerController::Move(const FInputActionValue& Value) {
	FVector2D MovementVector = Value.Get<FVector2D>();

	// find out which way is forward
	const FRotator Rotation = GetControlRotation();
	const FRotator YawRotation(0, Rotation.Yaw, 0);

	// get forward vector
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

	// get right vector 
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
	// add movement 
	if (APawn* ControlledPawn = GetPawn<APawn>()) {
		ControlledPawn->AddMovementInput(ForwardDirection, MovementVector.Y);
		ControlledPawn->AddMovementInput(RightDirection, MovementVector.X);
	}


}

/** Called for looking input */
void AAttackPlayerController::Look(const FInputActionValue& Value) {

	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// add yaw and pitch input to controller
	if (APawn* ControlledPawn = GetPawn<APawn>()) {

		ControlledPawn->AddControllerYawInput(LookAxisVector.X);
		ControlledPawn->AddControllerPitchInput(LookAxisVector.Y);
	}
}

void AAttackPlayerController::Jump(const FInputActionValue& Value)
{
	if (ACharacter* ControlledCharacter = Cast<ACharacter>(GetPawn())) {
		ControlledCharacter->Jump();
	}
}

void AAttackPlayerController::StopJumping(const FInputActionValue& Value)
{
	if (ACharacter* ControlledCharacter = Cast<ACharacter>(GetPawn())) {
		ControlledCharacter->StopJumping();
	}
}

void AAttackPlayerController::TargetLock(const FInputActionValue& Value)
{
	if (AAttackProjectCharacter*  ControlledCharacter = Cast<AAttackProjectCharacter>(GetPawn())) {
		if (ControlledCharacter->GetTargetLockedState() == ETargetLockedState::ELS_UnTargetLocked) {
			ControlledCharacter->LockedTarget();
		}
		else {
			ControlledCharacter->UnLockedTarget();
		}
	}
}

void AAttackPlayerController::SelectTarget(const FInputActionValue& Value)
{
	if (AAttackProjectCharacter* ControlledCharacter = Cast<AAttackProjectCharacter>(GetPawn())) {
		if (ControlledCharacter->GetTargetLockedState() == ETargetLockedState::ELS_TargetLocked) {
			ControlledCharacter->TargetSwitch();
		}
	}

}

void AAttackPlayerController::ShowCursor(const FInputActionValue& Value)
{
	bShowMouseCursor = true;
	//SetIgnoreLookInput(true);
	FInputModeGameAndUI Mode;
	Mode.SetHideCursorDuringCapture(false);
	Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);

	SetInputMode(Mode);
}

void AAttackPlayerController::HideCursor(const FInputActionValue& Value)
{
	bShowMouseCursor = false;
	//SetIgnoreLookInput(false);

	FInputModeGameOnly Mode;
	SetInputMode(Mode);
}

void AAttackPlayerController::ToggleCursor(const FInputActionValue& Value)
{
	if(bShowMouseCursor) {
		HideCursor(Value);
	}
	else {
		ShowCursor(Value);
	}
}

void AAttackPlayerController::AbilityInputTagPressed(FGameplayTag InputTag)
{
	//GEngine->AddOnScreenDebugMessage(-1,3.f,FColor::Red,*InputTag.ToString());
}

void AAttackPlayerController::AbilityInputTagReleased(FGameplayTag InputTag)
{
	if (GetAsc()==nullptr) return;
	GetAsc()->AbilityInputTagReleased(InputTag);
	
	//GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Blue, *InputTag.ToString());
}

void AAttackPlayerController::AbilityInputTagHeld(FGameplayTag InputTag)
{
	if (GetAsc() == nullptr) return;
	GetAsc()->AbilityInputTagHeld(InputTag);
	//GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, *InputTag.ToString());
}


void AAttackPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	UAttackInputComponent* EnhancedInputComponent = CastChecked<UAttackInputComponent>(InputComponent);//自定义的增强输入模块
	// Move
	EnhancedInputComponent->BindAction(MoveAction,ETriggerEvent::Triggered,this,&AAttackPlayerController::Move);
	// Looking
	EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AAttackPlayerController::Look);
	// Jumping
	EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AAttackPlayerController::Jump);
	EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AAttackPlayerController::StopJumping);
	//Locked
	EnhancedInputComponent->BindAction(LockedAction, ETriggerEvent::Started, this, &AAttackPlayerController::TargetLock);
	EnhancedInputComponent->BindAction(SelectAction, ETriggerEvent::Triggered, this, &AAttackPlayerController::SelectTarget);
	//show cursor
	EnhancedInputComponent->BindAction(ShowCursorAction, ETriggerEvent::Started, this, &AAttackPlayerController::ToggleCursor);
	//input tag
	EnhancedInputComponent->BindAbilityActions(InputConfig, this, &ThisClass::AbilityInputTagPressed, &ThisClass::AbilityInputTagReleased, &ThisClass::AbilityInputTagHeld);

}
