#include "StealthHUD.h"
#include "StealthCharacter.h"
#include "StealthGuardCharacter.h"
#include "StealthAIController.h"
#include "StealthGameMode.h"
#include "StealthLightSwitch.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "EngineUtils.h"

void AStealthHUD::DrawLabeledBar(float X, float Y, float W, float H, float Value, const FLinearColor& FillColor, const FString& Label)
{
	DrawRect(FLinearColor(0.05f, 0.06f, 0.08f, 0.80f), X - 4.f, Y - 20.f, W + 8.f, H + 26.f);
	DrawRect(FLinearColor(0.16f, 0.18f, 0.22f, 0.90f), X, Y, W, H);
	DrawRect(FillColor, X, Y, W * FMath::Clamp(Value, 0.f, 1.f), H);
	DrawText(Label, FLinearColor::White, X, Y - 18.f, GEngine->GetMediumFont(), 1.0f, false);
}

void AStealthHUD::DrawHUD()
{
	Super::DrawHUD();

	if (!Canvas || !GetWorld())
	{
		return;
	}

	const AStealthCharacter* PlayerChar = Cast<AStealthCharacter>(GetOwningPawn());
	if (!PlayerChar)
	{
		return;
	}

	// 1. Light Exposure Bar
	const float Vis = PlayerChar->CurrentVisibility;
	const FLinearColor VisColor = FMath::Lerp(FLinearColor(0.15f, 0.45f, 0.95f, 1.f), FLinearColor(1.0f, 0.85f, 0.20f, 1.f), Vis);
	const FString VisLabel = FString::Printf(TEXT("LIGHT EXPOSURE: %d%%   |   STANCE: %s"), FMath::RoundToInt(Vis * 100.f), *PlayerChar->GetStanceLabel());
	DrawLabeledBar(28.f, 44.f, 300.f, 18.f, Vis, VisColor, VisLabel);

	// 2. Guard Suspicion Meter
	float GuardSuspicion = 0.f;
	FString GuardState = TEXT("UNAWARE");
	for (TActorIterator<AStealthGuardCharacter> It(GetWorld()); It; ++It)
	{
		if (const AStealthAIController* AICon = Cast<AStealthAIController>(It->GetController()))
		{
			GuardSuspicion = AICon->Suspicion;
			GuardState = AICon->GetSuspicionStateLabel();
			break;
		}
	}

	const FLinearColor SuspColor = FMath::Lerp(FLinearColor(0.25f, 0.85f, 0.45f, 1.f), FLinearColor(0.95f, 0.20f, 0.20f, 1.f), GuardSuspicion);
	const FString SuspLabel = FString::Printf(TEXT("GUARD SUSPICION: %d%%   |   %s"), FMath::RoundToInt(GuardSuspicion * 100.f), *GuardState);
	DrawLabeledBar(28.f, 102.f, 300.f, 18.f, GuardSuspicion, SuspColor, SuspLabel);

	// 3. Controls & Interact Prompt
	const FString Controls = TEXT("WASD: Move   |   SHIFT: Sprint   |   C / CTRL: Crouch   |   E: Light Switch");
	DrawText(Controls, FLinearColor(0.85f, 0.88f, 0.92f, 0.9f), 28.f, Canvas->SizeY - 36.f, GEngine->GetSmallFont(), 1.0f, false);

	if (PlayerChar->NearbySwitch)
	{
		const FString Prompt = PlayerChar->NearbySwitch->bLightsEnabled
			? TEXT("[E] TURN OFF OVERHEAD LIGHTS")
			: TEXT("[E] TURN ON OVERHEAD LIGHTS");
		DrawRect(FLinearColor(0.05f, 0.07f, 0.10f, 0.85f), Canvas->SizeX * 0.5f - 150.f, Canvas->SizeY - 96.f, 300.f, 34.f);
		DrawText(Prompt, FLinearColor(1.0f, 0.90f, 0.35f, 1.f), Canvas->SizeX * 0.5f - 135.f, Canvas->SizeY - 88.f, GEngine->GetMediumFont(), 1.0f, false);
	}

	// 4. Caught / Checkpoint Reset Banner
	if (const AStealthGameMode* GM = GetWorld()->GetAuthGameMode<AStealthGameMode>())
	{
		if (GetWorld()->GetTimeSeconds() - GM->LastResetTime < 2.0f)
		{
			DrawRect(FLinearColor(0.75f, 0.10f, 0.10f, 0.85f), Canvas->SizeX * 0.5f - 170.f, 40.f, 340.f, 44.f);
			DrawText(TEXT("DETECTED - CHECKPOINT RESET"), FLinearColor::White, Canvas->SizeX * 0.5f - 140.f, 52.f, GEngine->GetLargeFont(), 1.0f, false);
		}
	}
}
