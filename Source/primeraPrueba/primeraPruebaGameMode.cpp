// Copyright Epic Games, Inc. All Rights Reserved.

#include "primeraPruebaGameMode.h"
#include "primeraPruebaPawn.h"

AprimeraPruebaGameMode::AprimeraPruebaGameMode()
{
	// set default pawn class to our character class
	DefaultPawnClass = AprimeraPruebaPawn::StaticClass();
}

