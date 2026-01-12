// Copyright Epic Games, Inc. All Rights Reserved.

#include "FireballGameMode.h"
#include "FireballCharacter.h"
#include "FireballGameplayTags.h"
#include "UObject/ConstructorHelpers.h"

AFireballGameMode::AFireballGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}

void AFireballGameMode::BeginPlay()
{
	Super::BeginPlay();

	// GameplayTag 캐시 초기화
	FFireballGameplayTags::InitTags();
}

