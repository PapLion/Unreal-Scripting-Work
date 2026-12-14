#include "Misc/AutomationTest.h"
#include "StealthVisibilitySubsystem.h"
#include "StealthAIController.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FStealthVisibilityMathTest,
	"TacticalStealth.Visibility.AttenuationAndCrouchScaling",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FStealthVisibilityMathTest::RunTest(const FString& Parameters)
{
	const float NearStanding = UStealthVisibilitySubsystem::ComputeLightContribution(100.f, 1000.f, 1.0f, false);
	const float FarStanding = UStealthVisibilitySubsystem::ComputeLightContribution(800.f, 1000.f, 1.0f, false);
	const float NearCrouched = UStealthVisibilitySubsystem::ComputeLightContribution(100.f, 1000.f, 1.0f, true);
	const float OutOfRange = UStealthVisibilitySubsystem::ComputeLightContribution(1200.f, 1000.f, 1.0f, false);

	TestTrue(TEXT("Closer to light has higher visibility"), NearStanding > FarStanding);
	TestTrue(TEXT("Crouching lowers visibility score"), NearCrouched < NearStanding);
	TestEqual(TEXT("Out of range light contributes zero"), OutOfRange, 0.f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FStealthSuspicionStateTest,
	"TacticalStealth.AI.SuspicionStateThresholds",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FStealthSuspicionStateTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("0.0 -> Unaware"), AStealthAIController::ComputeSuspicionState(0.0f), ESuspicionState::Unaware);
	TestEqual(TEXT("0.3 -> Suspicious"), AStealthAIController::ComputeSuspicionState(0.3f), ESuspicionState::Suspicious);
	TestEqual(TEXT("0.7 -> Investigating"), AStealthAIController::ComputeSuspicionState(0.7f), ESuspicionState::Investigating);
	TestEqual(TEXT("1.0 -> Alerted"), AStealthAIController::ComputeSuspicionState(1.0f), ESuspicionState::Alerted);
	return true;
}
