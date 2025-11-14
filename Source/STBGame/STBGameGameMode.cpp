// Copyright Epic Games, Inc. All Rights Reserved.

#include "STBGameGameMode.h"
#include "STBGameCharacter.h"
#include "UObject/ConstructorHelpers.h"

ASTBGameGameMode::ASTBGameGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
