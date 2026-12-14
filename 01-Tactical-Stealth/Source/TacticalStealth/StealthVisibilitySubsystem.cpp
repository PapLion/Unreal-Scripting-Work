#include "StealthVisibilitySubsystem.h"
#include "Components/PointLightComponent.h"
#include "Components/SpotLightComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Engine/Light.h"

float UStealthVisibilitySubsystem::ComputeLightContribution(
	float Distance,
	float AttenuationRadius,
	float IntensityFactor,
	bool bIsCrouched)
{
	if (AttenuationRadius <= KINDA_SMALL_NUMBER || Distance >= AttenuationRadius)
	{
		return 0.f;
	}

	const float NormalizedDist = FMath::Clamp(Distance / AttenuationRadius, 0.f, 1.f);
	const float Falloff = FMath::Square(1.f - NormalizedDist);
	const float StanceMultiplier = bIsCrouched ? 0.65f : 1.0f;
	return FMath::Clamp(Falloff * IntensityFactor * StanceMultiplier, 0.f, 1.f);
}

float UStealthVisibilitySubsystem::GetVisibilityScore(const AActor* Target, bool bIsCrouched) const
{
	if (!Target)
	{
		return 0.f;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return 0.f;
	}

	const FVector ProbeLocation = Target->GetActorLocation() + FVector(0.f, 0.f, bIsCrouched ? 20.f : 45.f);
	float TotalExposure = 0.05f; // Minimal ambient floor

	FCollisionQueryParams TraceParams(SCENE_QUERY_STAT(StealthLightTrace), true, Target);

	for (TActorIterator<ALight> It(World); It; ++It)
	{
		ALight* LightActor = *It;
		if (!LightActor || !LightActor->IsValidLowLevel())
		{
			continue;
		}

		ULightComponent* LightComp = LightActor->GetLightComponent();
		if (!LightComp || !LightComp->IsVisible() || LightComp->Intensity <= KINDA_SMALL_NUMBER)
		{
			continue;
		}

		if (const USpotLightComponent* Spot = Cast<USpotLightComponent>(LightComp))
		{
			const FVector LightLoc = Spot->GetComponentLocation();
			const FVector ToTarget = ProbeLocation - LightLoc;
			const float Dist = ToTarget.Size();
			if (Dist >= Spot->AttenuationRadius)
			{
				continue;
			}

			const FVector DirToTarget = ToTarget.GetSafeNormal();
			const float CosAngle = FVector::DotProduct(Spot->GetForwardVector(), DirToTarget);
			const float OuterCos = FMath::Cos(FMath::DegreesToRadians(Spot->OuterConeAngle));
			if (CosAngle < OuterCos)
			{
				continue;
			}

			FHitResult Hit;
			if (World->LineTraceSingleByChannel(Hit, LightLoc, ProbeLocation, ECC_Visibility, TraceParams))
			{
				continue;
			}

			const float ConeFactor = FMath::GetMappedRangeValueClamped(
				FVector2D(OuterCos, FMath::Cos(FMath::DegreesToRadians(Spot->InnerConeAngle))),
				FVector2D(0.25f, 1.0f),
				CosAngle);
			const float IntensityFactor = FMath::Clamp(Spot->Intensity / 5000.f, 0.2f, 1.25f) * ConeFactor;
			TotalExposure += ComputeLightContribution(Dist, Spot->AttenuationRadius, IntensityFactor, bIsCrouched);
		}
		else if (const UPointLightComponent* Point = Cast<UPointLightComponent>(LightComp))
		{
			const FVector LightLoc = Point->GetComponentLocation();
			const float Dist = FVector::Dist(LightLoc, ProbeLocation);
			if (Dist >= Point->AttenuationRadius)
			{
				continue;
			}

			FHitResult Hit;
			if (World->LineTraceSingleByChannel(Hit, LightLoc, ProbeLocation, ECC_Visibility, TraceParams))
			{
				continue;
			}

			const float IntensityFactor = FMath::Clamp(Point->Intensity / 5000.f, 0.2f, 1.25f);
			TotalExposure += ComputeLightContribution(Dist, Point->AttenuationRadius, IntensityFactor, bIsCrouched);
		}
		else if (const UDirectionalLightComponent* Dir = Cast<UDirectionalLightComponent>(LightComp))
		{
			const FVector TraceEnd = ProbeLocation - Dir->GetForwardVector() * 5000.f;
			FHitResult Hit;
			if (!World->LineTraceSingleByChannel(Hit, ProbeLocation, TraceEnd, ECC_Visibility, TraceParams))
			{
				const float StanceMult = bIsCrouched ? 0.65f : 1.0f;
				TotalExposure += FMath::Clamp(Dir->Intensity * 0.15f, 0.1f, 0.85f) * StanceMult;
			}
		}
	}

	return FMath::Clamp(TotalExposure, 0.f, 1.f);
}

void UStealthVisibilitySubsystem::RecordNoiseRing(const FVector& Location, float Radius, float Duration)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	FStealthNoiseRing Ring;
	Ring.Location = Location;
	Ring.MaxRadius = Radius;
	Ring.SpawnTime = World->GetTimeSeconds();
	Ring.Duration = FMath::Max(0.2f, Duration);
	ActiveNoiseRings.Add(Ring);
}

void UStealthVisibilitySubsystem::DrawActiveNoiseRings(UWorld* World)
{
	if (!World)
	{
		return;
	}

	const float Now = World->GetTimeSeconds();
	for (int32 i = ActiveNoiseRings.Num() - 1; i >= 0; --i)
	{
		const FStealthNoiseRing& Ring = ActiveNoiseRings[i];
		const float Age = Now - Ring.SpawnTime;
		if (Age >= Ring.Duration)
		{
			ActiveNoiseRings.RemoveAtSwap(i);
			continue;
		}

		const float Alpha = Age / Ring.Duration;
		const float CurrentRadius = FMath::Lerp(25.f, Ring.MaxRadius, Alpha);
		const FColor RingColor = FColor::MakeRedToGreenColorFromScalar(1.f - FMath::Clamp(Ring.MaxRadius / 1200.f, 0.f, 1.f));

		DrawDebugCircle(
			World,
			Ring.Location + FVector(0.f, 0.f, 8.f),
			CurrentRadius,
			36,
			RingColor,
			false,
			-1.f,
			0,
			3.0f,
			FVector(1.f, 0.f, 0.f),
			FVector(0.f, 1.f, 0.f),
			false);
	}
}
