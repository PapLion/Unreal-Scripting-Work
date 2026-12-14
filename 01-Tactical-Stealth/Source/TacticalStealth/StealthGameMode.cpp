#include "StealthGameMode.h"
#include "StealthCharacter.h"
#include "StealthGuardCharacter.h"
#include "StealthAIController.h"
#include "StealthHUD.h"
#include "EngineUtils.h"

AStealthGameMode::AStealthGameMode()
{
	DefaultPawnClass = AStealthCharacter::StaticClass();
	HUDClass = AStealthHUD::StaticClass();
}

void AStealthGameMode::ResetToCheckpoint()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	LastResetTime = World->GetTimeSeconds();

	for (TActorIterator<AStealthCharacter> It(World); It; ++It)
	{
		It->ResetToStart();
	}

	for (TActorIterator<AStealthGuardCharacter> It(World); It; ++It)
	{
		It->ResetGuard();
		if (AStealthAIController* AICon = Cast<AStealthAIController>(It->GetController()))
		{
			AICon->ResetAIState();
		}
	}
}
