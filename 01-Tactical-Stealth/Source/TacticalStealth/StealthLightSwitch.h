#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "StealthLightSwitch.generated.h"

class ALight;
class UStaticMeshComponent;

UCLASS()
class TACTICALSTEALTH_API AStealthLightSwitch : public AActor
{
	GENERATED_BODY()

public:
	AStealthLightSwitch();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Switch")
	TObjectPtr<UStaticMeshComponent> SwitchMesh;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Switch")
	TArray<TObjectPtr<ALight>> LinkedLights;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Switch")
	float InteractRadius = 220.f;

	UPROPERTY(BlueprintReadOnly, Category = "Switch")
	bool bLightsEnabled = true;

	UFUNCTION(BlueprintCallable, Category = "Switch")
	void ToggleLights();

	UFUNCTION(BlueprintCallable, Category = "Switch")
	void SetLightsEnabled(bool bEnabled);
};
