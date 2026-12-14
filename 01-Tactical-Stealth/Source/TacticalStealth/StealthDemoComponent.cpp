#include "StealthDemoComponent.h"
#include "StealthCharacter.h"
#include "StealthGuardCharacter.h"
#include "StealthLightSwitch.h"
#include "StealthVisibilitySubsystem.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Perception/AISense_Hearing.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Kismet/KismetSystemLibrary.h"
#include "EngineUtils.h"

UStealthDemoComponent::UStealthDemoComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UStealthDemoComponent::BeginPlay()
{
	Super::BeginPlay();

	if (FParse::Value(FCommandLine::Get(), TEXT("StealthDemo="), DemoName) && !DemoName.IsEmpty())
	{
		bDemoActive = true;
		Elapsed = 0.f;
		bSwitchPressed = false;

		if (AStealthCharacter* Char = Cast<AStealthCharacter>(GetOwner()))
		{
			if (APlayerController* PC = Cast<APlayerController>(Char->GetController()))
			{
				PC->bShowMouseCursor = false;
			}
			SetupClipStart(Char);
		}
	}
}

void UStealthDemoComponent::SetupClipStart(AStealthCharacter* Char)
{
	if (!Char) return;

	if (DemoName.Equals(TEXT("Clip01_LightExposure"), ESearchCase::IgnoreCase))
	{
		Char->SetActorLocation(FVector(-980.f, 0.f, 100.f));
		if (AController* C = Char->GetController()) C->SetControlRotation(FRotator(-16.f, 0.f, 0.f));
	}
	else if (DemoName.Equals(TEXT("Clip02_LightSwitch"), ESearchCase::IgnoreCase))
	{
		Char->SetActorLocation(FVector(-620.f, -180.f, 100.f));
		if (AController* C = Char->GetController()) C->SetControlRotation(FRotator(-15.f, 180.f, 0.f));
	}
	else if (DemoName.Equals(TEXT("Clip03_NoiseStance"), ESearchCase::IgnoreCase))
	{
		Char->SetActorLocation(FVector(-650.f, 160.f, 100.f));
		if (AController* C = Char->GetController()) C->SetControlRotation(FRotator(-22.f, -15.f, 0.f));
	}
	else if (DemoName.Equals(TEXT("Clip04_GuardInvestigation"), ESearchCase::IgnoreCase))
	{
		Char->SetActorLocation(FVector(-420.f, -520.f, 100.f));
		if (AController* C = Char->GetController()) C->SetControlRotation(FRotator(-18.f, 0.f, 0.f));
	}
	else if (DemoName.Equals(TEXT("Clip05_CaughtAndReset"), ESearchCase::IgnoreCase))
	{
		Char->SetActorLocation(FVector(-120.f, -320.f, 100.f));
		if (AController* C = Char->GetController()) C->SetControlRotation(FRotator(-18.f, -75.f, 0.f));
	}
	else // TacticalStealth_MainShowcase
	{
		Char->SetActorLocation(FVector(-980.f, 0.f, 100.f));
		if (AController* C = Char->GetController()) C->SetControlRotation(FRotator(-18.f, 0.f, 0.f));
	}
}

void UStealthDemoComponent::MoveCharacterToward(AStealthCharacter* Char, const FVector& TargetLoc, float AcceptanceRadius)
{
	FVector ToTarget = TargetLoc - Char->GetActorLocation();
	ToTarget.Z = 0.f;
	if (ToTarget.Size() > AcceptanceRadius)
	{
		Char->AddMovementInput(ToTarget.GetSafeNormal(), 1.0f);
	}
}

void UStealthDemoComponent::FrameCameraToward(AStealthCharacter* Char, const FVector& LookTarget, float PitchDeg, float DeltaTime)
{
	if (AController* C = Char->GetController())
	{
		FVector Dir = LookTarget - Char->GetActorLocation();
		Dir.Z = 0.f;
		if (!Dir.IsNearlyZero())
		{
			FRotator TargetRot = Dir.Rotation();
			TargetRot.Pitch = PitchDeg;
			TargetRot.Roll = 0.f;
			const FRotator NewRot = FMath::RInterpTo(C->GetControlRotation(), TargetRot, DeltaTime, 3.5f);
			C->SetControlRotation(NewRot);
		}
	}
}

void UStealthDemoComponent::SetStance(AStealthCharacter* Char, bool bCrouch, bool bSprint)
{
	if (bCrouch)
	{
		if (!Char->bIsCrouched) Char->Crouch();
		Char->bIsSprinting = false;
	}
	else
	{
		if (Char->bIsCrouched) Char->UnCrouch();
		Char->bIsSprinting = bSprint;
	}
	if (UCharacterMovementComponent* Move = Char->GetCharacterMovement())
	{
		Move->MaxWalkSpeed = Char->bIsSprinting ? Char->SprintSpeed : Char->WalkSpeed;
		Move->MaxWalkSpeedCrouched = Char->CrouchSpeed;
	}
}

void UStealthDemoComponent::TriggerSwitch(AStealthCharacter* Char)
{
	for (TActorIterator<AStealthLightSwitch> It(GetWorld()); It; ++It)
	{
		if (*It)
		{
			It->ToggleLights();
			UAISense_Hearing::ReportNoiseEvent(GetWorld(), It->GetActorLocation(), 0.4f, Char, 400.f, FName("Switch"));
			if (UStealthVisibilitySubsystem* VisSys = GetWorld()->GetSubsystem<UStealthVisibilitySubsystem>())
			{
				VisSys->RecordNoiseRing(It->GetActorLocation(), 400.f, 0.9f);
			}
			break;
		}
	}
}

FVector UStealthDemoComponent::GetGuardLocation() const
{
	for (TActorIterator<AStealthGuardCharacter> It(GetWorld()); It; ++It)
	{
		if (*It) return It->GetActorLocation();
	}
	return FVector(0.f, -550.f, 100.f);
}

void UStealthDemoComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!bDemoActive) return;

	AStealthCharacter* Char = Cast<AStealthCharacter>(GetOwner());
	if (!Char) return;

	Elapsed += DeltaTime;

	// Auto-quit cleanly at the end of each clip when running in -StealthDemo mode
	float MaxDuration = 25.0f;
	if (DemoName.Equals(TEXT("Clip01_LightExposure"), ESearchCase::IgnoreCase)) MaxDuration = 7.0f;
	else if (DemoName.Equals(TEXT("Clip02_LightSwitch"), ESearchCase::IgnoreCase)) MaxDuration = 6.0f;
	else if (DemoName.Equals(TEXT("Clip03_NoiseStance"), ESearchCase::IgnoreCase)) MaxDuration = 8.0f;
	else if (DemoName.Equals(TEXT("Clip04_GuardInvestigation"), ESearchCase::IgnoreCase)) MaxDuration = 8.0f;
	else if (DemoName.Equals(TEXT("Clip05_CaughtAndReset"), ESearchCase::IgnoreCase)) MaxDuration = 7.0f;

	if (Elapsed >= MaxDuration)
	{
		UKismetSystemLibrary::QuitGame(GetWorld(), Cast<APlayerController>(Char->GetController()), EQuitPreference::Quit, false);
		bDemoActive = false;
		return;
	}

	const FVector GuardLoc = GetGuardLocation();

	if (DemoName.Equals(TEXT("Clip01_LightExposure"), ESearchCase::IgnoreCase))
	{
		SetStance(Char, false, false);
		if (Elapsed > 0.6f && Elapsed < 5.5f)
		{
			MoveCharacterToward(Char, FVector(-80.f, 0.f, 100.f));
		}
		FrameCameraToward(Char, FVector(200.f, -120.f, 100.f), -18.f, DeltaTime);
	}
	else if (DemoName.Equals(TEXT("Clip02_LightSwitch"), ESearchCase::IgnoreCase))
	{
		SetStance(Char, false, false);
		if (Elapsed < 2.2f)
		{
			MoveCharacterToward(Char, FVector(-710.f, -180.f, 100.f), 25.f);
		}
		else if (!bSwitchPressed && Elapsed >= 2.6f)
		{
			bSwitchPressed = true;
			TriggerSwitch(Char);
		}
		FrameCameraToward(Char, FVector(-770.f, -180.f, 130.f), -14.f, DeltaTime);
	}
	else if (DemoName.Equals(TEXT("Clip03_NoiseStance"), ESearchCase::IgnoreCase))
	{
		if (Elapsed < 3.6f)
		{
			SetStance(Char, false, true); // Sprint -> large red/orange rings
			MoveCharacterToward(Char, FVector(-100.f, 160.f, 100.f));
		}
		else
		{
			SetStance(Char, true, false); // Crouch -> tiny green rings
			MoveCharacterToward(Char, FVector(-600.f, 160.f, 100.f));
		}
		FrameCameraToward(Char, GuardLoc, -22.f, DeltaTime);
	}
	else if (DemoName.Equals(TEXT("Clip04_GuardInvestigation"), ESearchCase::IgnoreCase))
	{
		if (Elapsed < 1.8f)
		{
			SetStance(Char, false, true); // Sprint to trigger hearing
			MoveCharacterToward(Char, FVector(-180.f, -520.f, 100.f));
		}
		else
		{
			SetStance(Char, true, false); // Duck behind pillar and watch guard investigate
			MoveCharacterToward(Char, FVector(-540.f, -320.f, 100.f));
		}
		FrameCameraToward(Char, GuardLoc, -20.f, DeltaTime);
	}
	else if (DemoName.Equals(TEXT("Clip05_CaughtAndReset"), ESearchCase::IgnoreCase))
	{
		SetStance(Char, false, false);
		if (Elapsed < 3.5f)
		{
			MoveCharacterToward(Char, GuardLoc + FVector(0.f, 180.f, 0.f), 120.f);
		}
		FrameCameraToward(Char, GuardLoc, -18.f, DeltaTime);
	}
	else // TacticalStealth_MainShowcase (~25s)
	{
		if (Elapsed < 4.5f)
		{
			// Beat 1: Shadow alcove -> bright spotlight
			SetStance(Char, false, false);
			MoveCharacterToward(Char, FVector(-120.f, 0.f, 100.f));
			FrameCameraToward(Char, FVector(200.f, -150.f, 100.f), -18.f, DeltaTime);
		}
		else if (Elapsed < 9.5f)
		{
			// Beat 2: Walk to light switch and turn off lights
			SetStance(Char, false, false);
			MoveCharacterToward(Char, FVector(-710.f, -180.f, 100.f), 30.f);
			if (!bSwitchPressed && Elapsed >= 8.0f)
			{
				bSwitchPressed = true;
				TriggerSwitch(Char);
			}
			FrameCameraToward(Char, FVector(-770.f, -180.f, 130.f), -15.f, DeltaTime);
		}
		else if (Elapsed < 14.0f)
		{
			// Beat 3: Sprint to emit loud noise rings -> guard reacts/investigates
			SetStance(Char, false, true);
			MoveCharacterToward(Char, FVector(-150.f, -200.f, 100.f));
			FrameCameraToward(Char, GuardLoc, -22.f, DeltaTime);
		}
		else if (Elapsed < 18.0f)
		{
			// Beat 4: Crouch quietly while guard investigates
			SetStance(Char, true, false);
			MoveCharacterToward(Char, FVector(-480.f, -260.f, 100.f));
			FrameCameraToward(Char, GuardLoc, -20.f, DeltaTime);
		}
		else
		{
			// Beat 5: Step directly into guard's vision cone -> full detection & reset
			SetStance(Char, false, false);
			if (!bResetTriggered)
			{
				bResetTriggered = true;
				TriggerSwitch(Char); // Lights back on for full detection
			}
			MoveCharacterToward(Char, GuardLoc, 100.f);
			FrameCameraToward(Char, GuardLoc, -18.f, DeltaTime);
		}
	}
}
