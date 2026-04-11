// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "Interface/CombatInterface.h"
#include "MotionWarpingComponent.h"

#include "BaseCharacter.generated.h"
class  UAbilitySystemComponent;
class UAttributeSet;
class UGameplayEffect;
class UGameplayAbility;
USTRUCT(BlueprintType)
struct FStartupAbilityData
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> AbilityClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	int32 AbilityLevel = 1;
};
UCLASS()
class ATTACKPROJECT_API ABaseCharacter : public ACharacter,public IAbilitySystemInterface,public ICombatInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABaseCharacter();
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual FVector GetCombatSocket() override;
	virtual UAnimMontage* GetHitReactMontage_Implementation() override;
	FORCEINLINE UAttributeSet* GetAttribute() const { return AttributeSet; };
	
protected:
	// Called when the game starts or when spawned
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent>  AbilitySystemComponent;
	UPROPERTY()
	TObjectPtr<UAttributeSet>  AttributeSet;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attribute")
	TSubclassOf<UGameplayEffect> PrimaryAttributeEffect;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attribute")
	TSubclassOf<UGameplayEffect> SecondaryAttributeEffect;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attribute")
	TSubclassOf<UGameplayEffect> VitialAttributeEffect;
	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Combat")
	FName WeaponSocketName;
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UMotionWarpingComponent *MotionWarping;
	UPROPERTY(EditAnywhere, Category = "Abilities")
	//TArray<TSubclassOf<UGameplayAbility>> StartupAbilities;
	TArray<FStartupAbilityData> StartupAbilities;
	void ApplyEffectToSelf(TSubclassOf<UGameplayEffect> GameplayEffectClass,float level) const;
	virtual void InitializeDefaultAttributes() const;

	virtual void BeginPlay() override;
	virtual void InitAbilityInfo();

	void AddCharacterAbilities();
private:
	UPROPERTY(EditAnywhere)
	USkeletalMeshComponent *Weapon;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UAnimMontage> HitReactMontage;



};
