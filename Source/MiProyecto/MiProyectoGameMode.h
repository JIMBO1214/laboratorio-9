// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MiProyectoGameMode.generated.h"

UCLASS(minimalapi)
class AMiProyectoGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMiProyectoGameMode();

protected:
	// Añadimos BeginPlay
	virtual void BeginPlay() override;
};



