// Copyright Epic Games, Inc. All Rights Reserved.

#include "ScreenGameMode.h"
#include "ScreenCharacter.h"
#include "UObject/ConstructorHelpers.h"

AScreenGameMode::AScreenGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
