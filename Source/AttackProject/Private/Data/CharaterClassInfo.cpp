// Fill out your copyright notice in the Description page of Project Settings.


#include "Data/CharaterClassInfo.h"

FCharacterClassDefaultInfo UCharaterClassInfo::GetClassDefaultInfo(ECharacterClass CharacterClass)
{
	return CharacterClassInformation.FindChecked(CharacterClass);
}
