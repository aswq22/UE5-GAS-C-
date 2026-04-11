// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "Character/BaseCharacter.h"
#include "CharacterTypes.h"
#include "Interface/EnemyInterface.h"
#include "AttackProjectCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;
class UUProjectilePoolComponent;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UCLASS(config=Game)
class AAttackProjectCharacter : public ABaseCharacter
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	


public:
	AAttackProjectCharacter();
	virtual void Tick(float DeltaTime) override;
	virtual int32 GetPlayerLevel() override;
protected:

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);
			

protected:
	// APawn interface
	//virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	// To add mapping context
	virtual void BeginPlay();
	UPROPERTY(BlueprintReadOnly)
	float GroundSpeed;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UUProjectilePoolComponent> ProjectilePool;

	virtual void InitAbilityInfo() override;
	//TScriptInterface<IEnemyInterface> LastActor;

	//TScriptInterface<IEnemyInterface> ThisActor;

public:
	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
	FORCEINLINE TScriptInterface<IEnemyInterface> GetThisActor() const { return ThisActor; }
	FORCEINLINE TScriptInterface<IEnemyInterface> GetLastActor() const { return LastActor; }
	FORCEINLINE TScriptInterface<IEnemyInterface> GetSelectActor() const { return SelectActor; }
	FORCEINLINE void SetSelectActor(TScriptInterface<IEnemyInterface> NewActor)  { SelectActor=NewActor; }
	FORCEINLINE ETargetLockedState GetTargetLockedState() const { return TargetLockedState; }
	FORCEINLINE void SetTargetLockedState(const ETargetLockedState NewTargetLockedState) { TargetLockedState=NewTargetLockedState; }
	FORCEINLINE bool GetIsEightMove() const { return IsEightMove; }
	virtual void PossessedBy(AController* NewController) override;
	
	virtual void OnRep_PlayerState() override;
	void LockedTarget();
	void UnLockedTarget();
	void TargetSwitch();
	
private:
	TArray<AActor*> FilteredActors;
	TScriptInterface<IEnemyInterface> LastActor;

	TScriptInterface<IEnemyInterface> ThisActor;
	TScriptInterface<IEnemyInterface> SelectActor;

	UPROPERTY(EditAnywhere)
	ETargetLockedState TargetLockedState = ETargetLockedState::ELS_UnTargetLocked;
	UPROPERTY(EditAnywhere)
	float LoseRadius = 1600.f;
	UPROPERTY(EditAnywhere)
	float TraceRadius = 1600.f;
	UPROPERTY(EditAnywhere)
	float TargetTraceInterval = 0.08f;
	float TargetTraceElapsed = 0.f;
	bool IsEightMove = false;
	void TargetTrace(bool bNeedSort = false);
	void SetEightMove(bool NewIsEightMove);

	
};

