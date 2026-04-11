// Fill out your copyright notice in the Description page of Project Settings.


#include "GamePlay/AbilitySystem/AbilityTasks/TargetDataSelect.h"
#include "Player/AttackPlayerController.h"
#include "AttackProject/AttackProjectCharacter.h"
#include "AbilitySystemComponent.h"
UTargetDataSelect* UTargetDataSelect::CreateTargetDataSelect(UGameplayAbility* OwningAbility)
{
	UTargetDataSelect* MyObj = NewAbilityTask<UTargetDataSelect>(OwningAbility);
	return MyObj;
}

void UTargetDataSelect::Activate()
{
	const bool bIsLocalControlled = Ability->GetCurrentActorInfo()->IsLocallyControlled();
	if(bIsLocalControlled) {
		/*本地客户端触发预测并广播*/
		SendSelectData();
	}
	else {
		/*接受到网络同步数据时触发*/
		/*是哪一个技能槽/技能实例在发这次请求*/
		FGameplayAbilitySpecHandle SpecHandle = GetAbilitySpecHandle();
		/*这是这个技能的哪一次激活*/
		FPredictionKey PredictionKey  = GetActivationPredictionKey();
		/*到 ASC 里，找到“这次技能激活对应的 TargetData 委托”，然后把我的回调绑上去*/
		AbilitySystemComponent.Get()->AbilityTargetDataSetDelegate(SpecHandle, PredictionKey).AddUObject(this, &UTargetDataSelect::OnTargetReplicatedCallback);
		const bool bCalledDelegate = AbilitySystemComponent->CallReplicatedTargetDataDelegatesIfSet(SpecHandle, PredictionKey);
		if (!bCalledDelegate) {
			SetWaitingOnRemotePlayerData();
		}

	}

	
}

void UTargetDataSelect::SendSelectData()
{
	/*
	告知服务器我要先执行预测操作，然后服务器执行操作后仍然需要执行
	*/
	FScopedPredictionWindow ScopedPrediction(AbilitySystemComponent.Get());
	FGameplayAbilityTargetDataHandle DataHandle;

	FGameplayAbilityTargetData_LocationInfo* Data = new FGameplayAbilityTargetData_LocationInfo();

	APlayerController* PC = Ability->GetCurrentActorInfo()->PlayerController.Get();
	AAttackPlayerController* APC = CastChecked<AAttackPlayerController>(PC);
	AAttackProjectCharacter* Character = Cast<AAttackProjectCharacter>(APC->GetPawn());
	FVector TargetLocation;
	if (Character) {
		if (Character->GetSelectActor()) {
			AActor* Actor = Cast<AActor>(Character->GetSelectActor().GetObject());
			TargetLocation=Actor->GetActorLocation();
		}
		else {
			float Distance = 500.f;
			FVector Direction = Character->GetActorForwardVector();
			Direction.Z = 0.f;
			Direction.Normalize();
			TargetLocation = Character->GetActorLocation() + Direction * Distance;
		}
		

		
		Data->TargetLocation.LocationType = EGameplayAbilityTargetingLocationType::LiteralTransform;
		Data->TargetLocation.LiteralTransform = FTransform(TargetLocation);
		DataHandle.Add(Data);
		
		AbilitySystemComponent->ServerSetReplicatedTargetData(GetAbilitySpecHandle(),
			GetActivationPredictionKey(),
			DataHandle,
			FGameplayTag(),
			AbilitySystemComponent->ScopedPredictionKey);
		
	}
	if (ShouldBroadcastAbilityTaskDelegates()) {
		ValidData.Broadcast(DataHandle);
	}
}

void UTargetDataSelect::OnTargetReplicatedCallback(const FGameplayAbilityTargetDataHandle& DataHandle, FGameplayTag ActivationTag)
{
	/*清空cache*/
	AbilitySystemComponent->ConsumeClientReplicatedTargetData(GetAbilitySpecHandle(), GetActivationPredictionKey());
	if (ShouldBroadcastAbilityTaskDelegates()) {
		ValidData.Broadcast(DataHandle);
	}
}
