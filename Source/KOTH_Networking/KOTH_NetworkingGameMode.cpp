// Copyright Epic Games, Inc. All Rights Reserved.

#include "KOTH_NetworkingGameMode.h"
#include "KOTH_NetworkingCharacter.h"
#include "UObject/ConstructorHelpers.h"

AKOTH_NetworkingGameMode::AKOTH_NetworkingGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
