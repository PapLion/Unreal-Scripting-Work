#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "StealthVisibilitySubsystem.generated.h"

USTRUCT(BlueprintType)
struct FStealthNoiseRing
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FVector Location = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly)
	float MaxRadius = 600.f;

	UPROPERTY(BlueprintReadOnly)
	float SpawnTime = 0.f;

	UPROPERTY(BlueprintReadOnly)
	float Duration = 1.2f;
};

UCLASS()
class TACTICALSTEALTH_API UStealthVisibilitySubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	/** Computes normalized [0..1] light exposure for Target using active world lights and occlusion traces. */
	UFUNCTION(BlueprintCallable, Category = "Stealth|Visibility")
	float GetVisibilityScore(const AActor* Target, bool bIsCrouched = false) const;

	/** Pure math helper for deterministic unit testing of attenuation + stance scaling. */
	static float ComputeLightContribution(float Distance, float AttenuationRadius, float IntensityFactor, bool bIsCrouched);

	/** Records a noise event for always-on debug ring visualization. */
	UFUNCTION(BlueprintCallable, Category = "Stealth|Noise")
	void RecordNoiseRing(const FVector& Location, float Radius, float Duration = 1.1f);

	/** Draws active expanding noise rings in world space. */
	void DrawActiveNoiseRings(UWorld* World);

	const TArray<FStealthNoiseRing>& GetActiveNoiseRings() const { return ActiveNoiseRings; }

private:
	TArray<FStealthNoiseRing> ActiveNoiseRings;
};
