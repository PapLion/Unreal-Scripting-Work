#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionTypes.h"
#include "StealthAIController.generated.h"

class UAIPerceptionComponent;
class UAISenseConfig_Sight;
class UAISenseConfig_Hearing;

UENUM(BlueprintType)
enum class ESuspicionState : uint8
{
	Unaware,
	Suspicious,
	Investigating,
	Alerted
};

UCLASS()
class TACTICALSTEALTH_API AStealthAIController : public AAIController
{
	GENERATED_BODY()

public:
	AStealthAIController();

	virtual void OnPossess(APawn* InPawn) override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	TObjectPtr<UAIPerceptionComponent> StealthPerception;

	UPROPERTY(BlueprintReadOnly, Category = "AI|Suspicion")
	float Suspicion = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "AI|Suspicion")
	ESuspicionState SuspicionState = ESuspicionState::Unaware;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Sight")
	float SightRadius = 1500.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Sight")
	float VisionHalfAngleDeg = 42.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Suspicion")
	float BaseSightFillRate = 0.75f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Suspicion")
	float SuspicionDecayRate = 0.18f;

	UFUNCTION(BlueprintCallable, Category = "AI")
	void ResetAIState();

	/** Pure helper for deterministic automation tests. */
	static ESuspicionState ComputeSuspicionState(float InSuspicion);

	FString GetSuspicionStateLabel() const;

protected:
	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

private:
	UPROPERTY()
	TObjectPtr<UAISenseConfig_Sight> SightConfig;

	UPROPERTY()
	TObjectPtr<UAISenseConfig_Hearing> HearingConfig;

	TWeakObjectPtr<AActor> SeenTarget;
	FVector LastKnownLocation = FVector::ZeroVector;
	bool bHasInvestigateTarget = false;

	int32 CurrentPatrolIndex = 0;
	float WaitTimer = 0.f;
	float InvestigateTimer = 0.f;

	void UpdateSuspicion(float DeltaTime);
	void UpdateBehavior(float DeltaTime);
	void DrawVisionCone();
};
