// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FireballGameMode.generated.h"

UCLASS(minimalapi)
class AFireballGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AFireballGameMode();

protected:
	virtual void BeginPlay() override;
};



