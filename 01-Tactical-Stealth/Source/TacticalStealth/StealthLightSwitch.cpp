#include "StealthLightSwitch.h"
#include "Components/StaticMeshComponent.h"
#include "Components/LightComponent.h"
#include "Engine/Light.h"
#include "UObject/ConstructorHelpers.h"

AStealthLightSwitch::AStealthLightSwitch()
{
	PrimaryActorTick.bCanEverTick = false;

	SwitchMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SwitchMesh"));
	RootComponent = SwitchMesh;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		SwitchMesh->SetStaticMesh(CubeMesh.Object);
		SwitchMesh->SetRelativeScale3D(FVector(0.2f, 0.35f, 0.5f));
	}
}

void AStealthLightSwitch::ToggleLights()
{
	SetLightsEnabled(!bLightsEnabled);
}

void AStealthLightSwitch::SetLightsEnabled(bool bEnabled)
{
	bLightsEnabled = bEnabled;
	for (ALight* LightActor : LinkedLights)
	{
		if (LightActor && LightActor->GetLightComponent())
		{
			LightActor->GetLightComponent()->SetVisibility(bLightsEnabled);
		}
	}
}
