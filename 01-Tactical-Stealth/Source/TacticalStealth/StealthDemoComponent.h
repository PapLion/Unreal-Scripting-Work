#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StealthDemoComponent.generated.h"

class AStealthCharacter;

UCLASS(ClassGroup=(Stealth), meta=(BlueprintSpawnableComponent))
class TACTICALSTEALTH_API UStealthDemoComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UStealthDemoComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	bool IsDemoActive() const { return bDemoActive; }

private:
	bool bDemoActive = false;
	FString DemoName;
	float Elapsed = 0.f;
	bool bSwitchPressed = false;
	bool bResetTriggered = false;

	void SetupClipStart(AStealthCharacter* Char);
	void MoveCharacterToward(AStealthCharacter* Char, const FVector& TargetLoc, float AcceptanceRadius = 35.f);
	void FrameCameraToward(AStealthCharacter* Char, const FVector& LookTarget, float PitchDeg = -18.f, float DeltaTime = 0.016f);
	void SetStance(AStealthCharacter* Char, bool bCrouch, bool bSprint);
	void TriggerSwitch(AStealthCharacter* Char);
	FVector GetGuardLocation() const;
};
