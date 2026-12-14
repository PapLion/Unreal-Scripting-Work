#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "StealthHUD.generated.h"

UCLASS()
class TACTICALSTEALTH_API AStealthHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;

private:
	void DrawLabeledBar(float X, float Y, float W, float H, float Value, const FLinearColor& FillColor, const FString& Label);
};
