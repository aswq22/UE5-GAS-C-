// Fill out your copyright notice in the Description page of Project Settings.


#include "Data/AttributeInfo.h"

FAttackAttributeInfo UAttributeInfo::FindAttributeInfoForTag(const FGameplayTag& AttributeTag, bool bLogNotFound) const
{
	for (FAttackAttributeInfo info : AttributeInfos) {
		if (info.AttributeTag.MatchesTagExact(AttributeTag)) {
			return info;
		}
	}
	if (bLogNotFound) {
		UE_LOG(LogTemp,Error,TEXT("Can't Found Info for AttributeTag [%s] on AttributeInfo [%s]."),*AttributeTag.ToString(),*GetNameSafe(this));
	}
	return FAttackAttributeInfo();
}
