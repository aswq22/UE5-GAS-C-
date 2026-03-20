// Copyright Epic Games, Inc. All Rights Reserved.

#include "AttackProjectGameMode.h"
#include "AttackProjectCharacter.h"
#include "UObject/ConstructorHelpers.h"

AAttackProjectGameMode::AAttackProjectGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
