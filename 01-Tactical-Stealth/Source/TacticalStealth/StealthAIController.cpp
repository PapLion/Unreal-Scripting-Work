#include "StealthAIController.h"
#include "StealthGuardCharacter.h"
#include "StealthCharacter.h"
#include "StealthGameMode.h"
#include "StealthVisibilitySubsystem.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Navigation/PathFollowingComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Hearing.h"

AStealthAIController::AStealthAIController()
{
	PrimaryActorTick.bCanEverTick = true;

	StealthPerception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("StealthPerception"));
	SetPerceptionComponent(*StealthPerception);

	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	SightConfig->SightRadius = SightRadius;
	SightConfig->LoseSightRadius = SightRadius + 250.f;
	SightConfig->PeripheralVisionAngleDegrees = VisionHalfAngleDeg;
	SightConfig->SetMaxAge(3.0f);
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = true;

	HearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("HearingConfig"));
	HearingConfig->HearingRange = 1200.f;
	HearingConfig->SetMaxAge(4.0f);
	HearingConfig->DetectionByAffiliation.bDetectEnemies = true;
	HearingConfig->DetectionByAffiliation.bDetectNeutrals = true;
	HearingConfig->DetectionByAffiliation.bDetectFriendlies = true;

	StealthPerception->ConfigureSense(*SightConfig);
	StealthPerception->ConfigureSense(*HearingConfig);
	StealthPerception->SetDominantSense(SightConfig->GetSenseImplementation());
}

void AStealthAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	if (StealthPerception)
	{
		StealthPerception->OnTargetPerceptionUpdated.RemoveAll(this);
		StealthPerception->OnTargetPerceptionUpdated.AddDynamic(this, &AStealthAIController::OnTargetPerceptionUpdated);
	}
}

void AStealthAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	AStealthCharacter* PlayerChar = Cast<AStealthCharacter>(Actor);
	if (!PlayerChar)
	{
		return;
	}

	if (Stimulus.Type == UAISense::GetSenseID<UAISense_Sight>())
	{
		if (Stimulus.WasSuccessfullySensed())
		{
			SeenTarget = PlayerChar;
			LastKnownLocation = PlayerChar->GetActorLocation();
		}
		else if (SeenTarget.Get() == PlayerChar)
		{
			SeenTarget.Reset();
		}
	}
	else if (Stimulus.Type == UAISense::GetSenseID<UAISense_Hearing>() && Stimulus.WasSuccessfullySensed())
	{
		LastKnownLocation = Stimulus.StimulusLocation;
		bHasInvestigateTarget = true;
		InvestigateTimer = 4.0f;
		Suspicion = FMath::Clamp(Suspicion + 0.35f * Stimulus.Strength, 0.f, 0.92f);
		SuspicionState = ComputeSuspicionState(Suspicion);
	}
}

ESuspicionState AStealthAIController::ComputeSuspicionState(float InSuspicion)
{
	if (InSuspicion >= 1.0f) return ESuspicionState::Alerted;
	if (InSuspicion >= 0.55f) return ESuspicionState::Investigating;
	if (InSuspicion >= 0.20f) return ESuspicionState::Suspicious;
	return ESuspicionState::Unaware;
}

FString AStealthAIController::GetSuspicionStateLabel() const
{
	switch (SuspicionState)
	{
	case ESuspicionState::Alerted: return TEXT("ALERTED");
	case ESuspicionState::Investigating: return TEXT("INVESTIGATING");
	case ESuspicionState::Suspicious: return TEXT("SUSPICIOUS");
	default: return TEXT("UNAWARE");
	}
}

void AStealthAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UpdateSuspicion(DeltaTime);
	UpdateBehavior(DeltaTime);
	DrawVisionCone();
}

void AStealthAIController::UpdateSuspicion(float DeltaTime)
{
	APawn* ControlledPawn = GetPawn();
	if (!ControlledPawn)
	{
		return;
	}

	if (AStealthCharacter* PlayerChar = Cast<AStealthCharacter>(SeenTarget.Get()))
	{
		const float Dist = FVector::Dist(ControlledPawn->GetActorLocation(), PlayerChar->GetActorLocation());
		const float DistFactor = FMath::GetMappedRangeValueClamped(FVector2D(150.f, SightRadius), FVector2D(1.4f, 0.25f), Dist);
		const float VisScore = FMath::Max(0.08f, PlayerChar->CurrentVisibility);

		Suspicion = FMath::Clamp(Suspicion + BaseSightFillRate * DistFactor * VisScore * DeltaTime, 0.f, 1.f);
		LastKnownLocation = PlayerChar->GetActorLocation();
		if (Suspicion >= 0.55f)
		{
			bHasInvestigateTarget = true;
			InvestigateTimer = 4.0f;
		}
	}
	else
	{
		Suspicion = FMath::Clamp(Suspicion - SuspicionDecayRate * DeltaTime, 0.f, 1.f);
	}

	SuspicionState = ComputeSuspicionState(Suspicion);

	if (SuspicionState == ESuspicionState::Alerted)
	{
		if (AStealthGameMode* GM = GetWorld()->GetAuthGameMode<AStealthGameMode>())
		{
			GM->ResetToCheckpoint();
		}
	}
}

void AStealthAIController::UpdateBehavior(float DeltaTime)
{
	AStealthGuardCharacter* Guard = Cast<AStealthGuardCharacter>(GetPawn());
	if (!Guard)
	{
		return;
	}

	if (bHasInvestigateTarget && (SuspicionState == ESuspicionState::Investigating || SuspicionState == ESuspicionState::Suspicious))
	{
		if (UCharacterMovementComponent* Move = Guard->GetCharacterMovement())
		{
			Move->MaxWalkSpeed = Guard->InvestigateSpeed;
		}

		const float DistToLKP = FVector::Dist2D(Guard->GetActorLocation(), LastKnownLocation);
		if (DistToLKP > 110.f)
		{
			MoveToLocation(LastKnownLocation, 80.f);
		}
		else
		{
			InvestigateTimer -= DeltaTime;
			if (InvestigateTimer <= 0.f)
			{
				bHasInvestigateTarget = false;
			}
		}
		return;
	}

	// Patrol waypoints
	if (Guard->PatrolPoints.Num() > 0)
	{
		if (UCharacterMovementComponent* Move = Guard->GetCharacterMovement())
		{
			Move->MaxWalkSpeed = Guard->PatrolSpeed;
		}

		if (WaitTimer > 0.f)
		{
			WaitTimer -= DeltaTime;
			return;
		}

		const FVector TargetPoint = Guard->PatrolPoints[CurrentPatrolIndex % Guard->PatrolPoints.Num()];
		if (FVector::Dist2D(Guard->GetActorLocation(), TargetPoint) <= 95.f)
		{
			CurrentPatrolIndex = (CurrentPatrolIndex + 1) % Guard->PatrolPoints.Num();
			WaitTimer = 1.4f;
		}
		else if (GetMoveStatus() != EPathFollowingStatus::Moving)
		{
			MoveToLocation(TargetPoint, 60.f);
		}
	}
}

void AStealthAIController::DrawVisionCone()
{
	APawn* ControlledPawn = GetPawn();
	if (!ControlledPawn || !GetWorld())
	{
		return;
	}

	FColor ConeColor = FColor(70, 220, 120); // Green - Unaware
	if (SuspicionState == ESuspicionState::Suspicious) ConeColor = FColor(250, 215, 60);
	else if (SuspicionState == ESuspicionState::Investigating) ConeColor = FColor(255, 135, 35);
	else if (SuspicionState == ESuspicionState::Alerted) ConeColor = FColor(240, 45, 45);

	const FVector Origin = ControlledPawn->GetActorLocation() + FVector(0.f, 0.f, 45.f);
	const FVector Forward = ControlledPawn->GetActorForwardVector();
	const int32 Segments = 14;
	const float HalfAngleRad = FMath::DegreesToRadians(VisionHalfAngleDeg);

	FVector PrevPoint = Origin;
	for (int32 i = 0; i <= Segments; ++i)
	{
		const float Alpha = static_cast<float>(i) / static_cast<float>(Segments);
		const float Angle = FMath::Lerp(-HalfAngleRad, HalfAngleRad, Alpha);
		const FVector Dir = Forward.RotateAngleAxis(FMath::RadiansToDegrees(Angle), FVector::UpVector);
		const FVector EndPoint = Origin + Dir * SightRadius;

		if (i == 0 || i == Segments)
		{
			DrawDebugLine(GetWorld(), Origin, EndPoint, ConeColor, false, -1.f, 0, 2.5f);
		}
		if (i > 0)
		{
			DrawDebugLine(GetWorld(), PrevPoint, EndPoint, ConeColor, false, -1.f, 0, 2.0f);
		}
		PrevPoint = EndPoint;
	}
}

void AStealthAIController::ResetAIState()
{
	Suspicion = 0.f;
	SuspicionState = ESuspicionState::Unaware;
	SeenTarget.Reset();
	bHasInvestigateTarget = false;
	CurrentPatrolIndex = 0;
	WaitTimer = 0.5f;
	StopMovement();
}
