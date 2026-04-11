// Fill out your copyright notice in the Description page of Project Settings.


#include "GamePlay/AttributeSet/AttackAttributeSet.h"
#include "GameplayEffectExtension.h"
#include "GameFramework/Character.h"
#include "Net/UnrealNetwork.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AttackGameTags.h"
UAttackAttributeSet::UAttackAttributeSet()
{
	/*
	映射表：GameplayTag → 获取 Attribute 的委托
	*/
	//const FAttackGameTags& GameplayTags = FAttackGameTags::Get();
	//FAttributeSignature StrengthDelegate;
	//StrengthDelegate.BindStatic(GetStrengthAttribute);
	//TagtoAttributes.Add(GameplayTags.Attribute_Primary_Strength, StrengthDelegate);
	//FAttributeSignature ResilenceDelegate;
	//ResilenceDelegate.BindStatic(GetResilenceAttribute);
	//TagtoAttributes.Add(GameplayTags.Attribute_Primary_Reslience, ResilenceDelegate);
	/*
	映射表：GameplayTag → 获取 Attribute 的函数指针
	*/
	const FAttackGameTags& GameplayTags = FAttackGameTags::Get();


	TagtoFunctionPtr.Add(GameplayTags.Attribute_Primary_Strength, GetStrengthAttribute);
	TagtoFunctionPtr.Add(GameplayTags.Attribute_Primary_Reslience, GetResilenceAttribute);
	TagtoFunctionPtr.Add(GameplayTags.Attribute_Primary_Intelligence, GetIntelligenceAttribute);
	TagtoFunctionPtr.Add(GameplayTags.Attribute_Primary_Vigor, GetVigorAttribute);
	TagtoFunctionPtr.Add(GameplayTags.Attribute_Secondary_Armor, GetArmorAttribute);
	TagtoFunctionPtr.Add(GameplayTags.Attribute_Secondary_ArmorPenetration, GetArmorPenetrationAttribute);
	TagtoFunctionPtr.Add(GameplayTags.Attribute_Secondary_BlockChance, GetBlockChanceAttribute);
	TagtoFunctionPtr.Add(GameplayTags.Attribute_Secondary_CriticalHitChance, GetCriticalHitChanceAttribute);
	TagtoFunctionPtr.Add(GameplayTags.Attribute_Secondary_CriticalHitDamage, GetCriticalHitDamageAttribute);
	TagtoFunctionPtr.Add(GameplayTags.Attribute_Secondary_CriticalHitResistance, GetCriticalResistanceAttribute);
	TagtoFunctionPtr.Add(GameplayTags.Attribute_Secondary_HealthRengeneration, GetHealthRegenerationAttribute);
	TagtoFunctionPtr.Add(GameplayTags.Attribute_Secondary_ManaRengeneration, GetManaRegenerationAttribute);
	TagtoFunctionPtr.Add(GameplayTags.Attribute_Secondary_MaxHealth, GetMaxHealthAttribute);
	TagtoFunctionPtr.Add(GameplayTags.Attribute_Secondary_MaxMana, GetMaxManaAttribute);
}

void UAttackAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& Newvalue)
{
	Super::PreAttributeChange(Attribute, Newvalue);
	if (Attribute == GetHealthAttribute()) {
		Newvalue = FMath::Clamp(Newvalue, 0.f, GetMaxHealth());
	}
	if (Attribute == GetManaAttribute()) {
		Newvalue = FMath::Clamp(Newvalue, 0.f, GetMaxMana());
	}
}

void UAttackAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{

	Super::PostGameplayEffectExecute(Data);

	FEffectProperties EffectProperties;
	SetEffectProperties(Data, EffectProperties);
	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		SetHealth(FMath::Clamp(GetHealth(), 0.f, GetMaxHealth()));
		UE_LOG(LogTemp, Warning, TEXT("Change Health on %s:%f"), *EffectProperties.TargetAvatarActor->GetName(), GetHealth());
	}
	if (Data.EvaluatedData.Attribute == GetManaAttribute())
	{
		SetMana(FMath::Clamp(GetMana(), 0.f, GetMaxMana()));
	}
	if (Data.EvaluatedData.Attribute == GetIncomingDamageAttribute()) {
		const float LocalIncomingDamage = GetIncomingDamage();
		SetIncomingDamage(0.f);
		if (LocalIncomingDamage > 0.f)
		{
			const float NewHealth = GetHealth() - LocalIncomingDamage;
			SetHealth(FMath::Clamp(NewHealth, 0.f, GetMaxHealth()));

			const bool bFatal = NewHealth <= 0.f;
			if (!bFatal) {
				FGameplayTagContainer TagConatiner;
				TagConatiner.AddTag(FAttackGameTags::Get().HitReact);
				EffectProperties.TargetASC->TryActivateAbilitiesByTag(TagConatiner);
			}


		}
	}
	
}	

void UAttackAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME_CONDITION_NOTIFY(UAttackAttributeSet,Health,COND_None,REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAttackAttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAttackAttributeSet, Mana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAttackAttributeSet, MaxMana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAttackAttributeSet, Strength, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAttackAttributeSet, Intelligence, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAttackAttributeSet, Resilence, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAttackAttributeSet, Vigor, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAttackAttributeSet, Armor, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAttackAttributeSet, ArmorPenetration, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAttackAttributeSet, BlockChance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAttackAttributeSet, CriticalHitChance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAttackAttributeSet, CriticalHitDamage, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAttackAttributeSet, CriticalResistance, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAttackAttributeSet, HealthRegeneration, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UAttackAttributeSet, ManaRegeneration, COND_None, REPNOTIFY_Always);


}



void UAttackAttributeSet::OnRep_Health(const FGameplayAttributeData& OldHealth) const
{ 
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAttackAttributeSet,Health,OldHealth);
}

void UAttackAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAttackAttributeSet, MaxHealth, OldMaxHealth);
}

void UAttackAttributeSet::OnReP_Mana(const FGameplayAttributeData& OldMana) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAttackAttributeSet, Mana, OldMana);
}

void UAttackAttributeSet::OnReP_MaxMana(const FGameplayAttributeData& OldMaxMana) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAttackAttributeSet, MaxMana, OldMaxMana);
}

void UAttackAttributeSet::OnReP_Strength(const FGameplayAttributeData& OldStrength) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAttackAttributeSet, Strength, OldStrength);
}

void UAttackAttributeSet::OnReP_Intelligence(const FGameplayAttributeData& OldIntelligence) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAttackAttributeSet, Intelligence, OldIntelligence);
}

void UAttackAttributeSet::OnReP_Resilence(const FGameplayAttributeData& OldResilence) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAttackAttributeSet, Resilence, OldResilence);
}

void UAttackAttributeSet::OnReP_Vigor(const FGameplayAttributeData& OldVigor) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAttackAttributeSet, Vigor, OldVigor);
}

void UAttackAttributeSet::OnRep_Armor(const FGameplayAttributeData& OldArmor) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAttackAttributeSet, Armor, OldArmor);
}

void UAttackAttributeSet::OnRep_ArmorPenetration(const FGameplayAttributeData& OldArmorPenetration) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAttackAttributeSet, ArmorPenetration, OldArmorPenetration);
}

void UAttackAttributeSet::OnRep_BlockChance(const FGameplayAttributeData& OldBlockChance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAttackAttributeSet, BlockChance, OldBlockChance);
}

void UAttackAttributeSet::OnRep_CriticalHitChance(const FGameplayAttributeData& OldCriticalHitChance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAttackAttributeSet, CriticalHitChance, OldCriticalHitChance);
}

void UAttackAttributeSet::OnRep_CriticalHitDamage(const FGameplayAttributeData& OldCriticalHitDamage) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAttackAttributeSet, CriticalHitDamage, OldCriticalHitDamage);
}

void UAttackAttributeSet::OnRep_CriticalResistance(const FGameplayAttributeData& OldCriticalResistance) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAttackAttributeSet, CriticalResistance, OldCriticalResistance);
}

void UAttackAttributeSet::OnRep_HealthRegeneration(const FGameplayAttributeData& OldHealthRegeneration) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAttackAttributeSet, HealthRegeneration, OldHealthRegeneration);
}

void UAttackAttributeSet::OnRep_ManaRegeneration(const FGameplayAttributeData& OldManaRegeneration) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UAttackAttributeSet, ManaRegeneration, OldManaRegeneration);
}

void UAttackAttributeSet::SetEffectProperties(const FGameplayEffectModCallbackData& Data, FEffectProperties& Props) const
{
	Props.EffectContextHandle = Data.EffectSpec.GetContext();
	Props.SourceASC = Props.EffectContextHandle.GetOriginalInstigatorAbilitySystemComponent();
	if (IsValid(Props.SourceASC) && Props.SourceASC->AbilityActorInfo.IsValid() && Props.SourceASC->AbilityActorInfo->AvatarActor.IsValid()) {
		Props.SourceAvatarActor = Props.SourceASC->AbilityActorInfo->AvatarActor.Get();
		Props.SourceController = Props.SourceASC->AbilityActorInfo->PlayerController.Get();
		if (Props.SourceController == nullptr && Props.SourceAvatarActor != nullptr) {
			if (const APawn* Pawn = Cast<APawn>(Props.SourceAvatarActor)) {
				Props.SourceController = Pawn->GetController();
			}
		}
		if (Props.SourceController) {
			Props.SourceCharacter = Cast<ACharacter>(Props.SourceController->GetPawn());
		}
	}
	if (Data.Target.AbilityActorInfo.IsValid() && Data.Target.AbilityActorInfo->AvatarActor.IsValid()) {
		Props.TargetAvatarActor = Data.Target.AbilityActorInfo->AvatarActor.Get();
		Props.TargetController = Data.Target.AbilityActorInfo->PlayerController.Get();
		Props.TargetCharacter = Cast<ACharacter>(Props.TargetAvatarActor);
		Props.TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Props.TargetAvatarActor);
	}
}
