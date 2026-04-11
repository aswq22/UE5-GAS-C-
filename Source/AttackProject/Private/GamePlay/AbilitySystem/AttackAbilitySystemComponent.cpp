// Fill out your copyright notice in the Description page of Project Settings.


#include "GamePlay/AbilitySystem/AttackAbilitySystemComponent.h"
#include "AttackGameTags.h"
#include "GamePlay/Abilities/AttackGameplayAbility.h"
#include "Character/BaseCharacter.h"
void UAttackAbilitySystemComponent::AbilityActorInfoSet()
{
	/*
	* 当 GameplayEffect 被应用到这个 AbilitySystemComponent 时
	触发OnGameplayEffectAppliedDelegateToSelf.Broadcast()，
	并将 GameplayEffectSpec 和 GameplayEffectHandle 作为参数传递。
	*/
	OnGameplayEffectAppliedDelegateToSelf.AddUObject(this, &UAttackAbilitySystemComponent::ClientEffectApplied);
	const FAttackGameTags& GameplayTags = FAttackGameTags::Get();
	//GEngine->AddOnScreenDebugMessage(-1,
	//	10.f,
	//	FColor::Red,
	//	FString::Printf(TEXT("Tag: %s"),*GameplayTags.Attribute_Primary_Strength.ToString()));
}

/*
Client(UI点击)
↓
Server RPC
↓
Server ApplyGameplayEffect
↓
AttributeSet改变
↓
Replication
↓
Client UI更新
*/
void UAttackAbilitySystemComponent::ServerApplyGameplayEffectToSelf_Implementation( TSubclassOf<UGameplayEffect> GameplayEffectClass)
{
		check(GameplayEffectClass);
		FGameplayEffectContextHandle EffectContextHandle = MakeEffectContext();
		EffectContextHandle.AddSourceObject(this);
		FGameplayEffectSpecHandle EffectSpecHandle = MakeOutgoingSpec(GameplayEffectClass, 1.f, EffectContextHandle);
		ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data.Get());
		
}
/*
Character调用该函数，TArray<TSubclassOf<UGameplayAbility>被角色类拥有
*/
void UAttackAbilitySystemComponent::AddCharacterAbiilties(const TArray<FStartupAbilityData>& StartupAbilities)
{
	for (const FStartupAbilityData &AbitityData : StartupAbilities) {
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbitityData.AbilityClass, AbitityData.AbilityLevel);
		if (const UAttackGameplayAbility* AttackAbility = Cast<UAttackGameplayAbility>(AbilitySpec.Ability)) {
			AbilitySpec.DynamicAbilityTags.AddTag(AttackAbility->StartupInputTag);
			GiveAbility(AbilitySpec);
		}
		
		//GiveAbility(AbilitySpec);// GiveAbility 是 UAbilitySystemComponent 的成员函数，用于将一个 Gameplay Ability 添加到 Ability System Component 中。
		//GiveAbilityAndActivateOnce(AbilitySpec); // GiveAbilityAndActivateOnce 是 UAbilitySystemComponent 的成员函数，用于将一个 Gameplay Ability 添加到 Ability System Component 中，并立即激活它。
		
	}
}

void UAttackAbilitySystemComponent::AbilityInputTagHeld(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;
	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities()) {
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag)) {
			AbilitySpecInputPressed(AbilitySpec);
			/*
			玩家按键
			   ↓
			EnhancedInput
			   ↓
			PlayerController
			   ↓
			AbilitySystemComponent
			   ↓
			AbilitySpecInputPressed
			   ↓
			AbilityInstance->InputPressed
			   ↓
			AbilityTask收到输入
			*/
			if (!AbilitySpec.IsActive()) {

				TryActivateAbility(AbilitySpec.Handle);
			}
		}
	}
}

void UAttackAbilitySystemComponent::AbilityInputTagReleased(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;
	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities()) {
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag)) {
			AbilitySpecInputReleased(AbilitySpec);
			
		}
	}
}

void UAttackAbilitySystemComponent::ClientEffectApplied_Implementation(UAbilitySystemComponent* AbilitySystemComponent, const FGameplayEffectSpec& EffectSpec, FActiveGameplayEffectHandle EffectHandle)
{
	FGameplayTagContainer TagContainer;
	EffectSpec.GetAllAssetTags(TagContainer);
	/*
	广播TagContainer
	*/
	EffectAssetTags.Broadcast(TagContainer);
	
}
 