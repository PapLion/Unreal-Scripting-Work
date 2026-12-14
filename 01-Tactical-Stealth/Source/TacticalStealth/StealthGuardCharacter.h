#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "StealthGuardCharacter.generated.h"

UCLASS()
class TACTICALSTEALTH_API AStealthGuardCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AStealthGuardCharacter();

	virtual void BeginPlay() override;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "AI|Patrol")
	TArray<FVector> PatrolPoints;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Patrol")
	float PatrolSpeed = 240.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Patrol")
	float InvestigateSpeed = 340.f;

	UFUNCTION(BlueprintCallable, Category = "AI")
	void ResetGuard();

private:
	FTransform InitialTransform;
};
