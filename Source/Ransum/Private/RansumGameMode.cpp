// Copyright Epic Games, Inc. All Rights Reserved.

#include "RansumGameMode.h"
#include "RansumCharacter.h"
#include "UObject/ConstructorHelpers.h"

ARansumGameMode::ARansumGameMode()
{
	// set default pawn class to our Blueprinted character (we will create a BP based on RansumCharacter later)
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
