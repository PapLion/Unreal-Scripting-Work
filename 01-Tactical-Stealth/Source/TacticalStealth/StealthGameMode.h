#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "StealthGameMode.generated.h"

UCLASS()
class TACTICALSTEALTH_API AStealthGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AStealthGameMode();

	UFUNCTION(BlueprintCallable, Category = "Stealth")
	void ResetToCheckpoint();

	UPROPERTY(BlueprintReadOnly, Category = "Stealth")
	float LastResetTime = -10.f;
};
