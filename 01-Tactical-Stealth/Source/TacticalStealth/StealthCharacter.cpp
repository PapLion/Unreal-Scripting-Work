#include "StealthCharacter.h"
#include "StealthDemoComponent.h"
#include "StealthVisibilitySubsystem.h"
#include "StealthLightSwitch.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Perception/AISense_Hearing.h"
#include "EngineUtils.h"
#include "UObject/ConstructorHelpers.h"

AStealthCharacter::AStealthCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCharacterMovement()->MaxWalkSpeedCrouched = CrouchSpeed;
	GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 340.f;
	CameraBoom->SocketOffset = FVector(0.f, 50.f, 60.f);
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	DemoComponent = CreateDefaultSubobject<UStealthDemoComponent>(TEXT("DemoComponent"));

	// Use UE5 Mannequin if present in Content, otherwise keep clean capsule
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> MannyMesh(TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple.SKM_Manny_Simple"));
	if (MannyMesh.Succeeded())
	{
		GetMesh()->SetSkeletalMesh(MannyMesh.Object);
		GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -88.f));
		GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
	}
}

void AStealthCharacter::BeginPlay()
{
	Super::BeginPlay();
	StartTransform = GetActorTransform();
	UpdateMovementSpeed();
}

void AStealthCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (UStealthVisibilitySubsystem* VisSys = GetWorld()->GetSubsystem<UStealthVisibilitySubsystem>())
	{
		CurrentVisibility = VisSys->GetVisibilityScore(this, bIsCrouched);
		VisSys->DrawActiveNoiseRings(GetWorld());
	}

	UpdateFootstepNoise(DeltaTime);
	UpdateNearbySwitch();
}

void AStealthCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis("MoveForward", this, &AStealthCharacter::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &AStealthCharacter::MoveRight);
	PlayerInputComponent->BindAxis("Turn", this, &APawn::AddControllerYawInput);
	PlayerInputComponent->BindAxis("LookUp", this, &APawn::AddControllerPitchInput);

	PlayerInputComponent->BindKey(EKeys::LeftShift, IE_Pressed, this, &AStealthCharacter::StartSprint);
	PlayerInputComponent->BindKey(EKeys::LeftShift, IE_Released, this, &AStealthCharacter::StopSprint);
	PlayerInputComponent->BindKey(EKeys::C, IE_Pressed, this, &AStealthCharacter::ToggleCrouch);
	PlayerInputComponent->BindKey(EKeys::LeftControl, IE_Pressed, this, &AStealthCharacter::ToggleCrouch);
	PlayerInputComponent->BindKey(EKeys::E, IE_Pressed, this, &AStealthCharacter::Interact);
}

void AStealthCharacter::MoveForward(float Value)
{
	if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
	{
		const FRotator YawRot(0.f, Controller->GetControlRotation().Yaw, 0.f);
		const FVector Dir = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
		AddMovementInput(Dir, Value);
	}
}

void AStealthCharacter::MoveRight(float Value)
{
	if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
	{
		const FRotator YawRot(0.f, Controller->GetControlRotation().Yaw, 0.f);
		const FVector Dir = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);
		AddMovementInput(Dir, Value);
	}
}

void AStealthCharacter::StartSprint()
{
	if (bIsCrouched)
	{
		UnCrouch();
	}
	bIsSprinting = true;
	UpdateMovementSpeed();
}

void AStealthCharacter::StopSprint()
{
	bIsSprinting = false;
	UpdateMovementSpeed();
}

void AStealthCharacter::ToggleCrouch()
{
	if (bIsCrouched)
	{
		UnCrouch();
	}
	else
	{
		bIsSprinting = false;
		Crouch();
	}
	UpdateMovementSpeed();
}

void AStealthCharacter::Interact()
{
	if (NearbySwitch)
	{
		NearbySwitch->ToggleLights();
		// Emitting a subtle switch click noise
		UAISense_Hearing::ReportNoiseEvent(GetWorld(), NearbySwitch->GetActorLocation(), 0.4f, this, 400.f, FName("Switch"));
		if (UStealthVisibilitySubsystem* VisSys = GetWorld()->GetSubsystem<UStealthVisibilitySubsystem>())
		{
			VisSys->RecordNoiseRing(NearbySwitch->GetActorLocation(), 400.f, 0.9f);
		}
	}
}

void AStealthCharacter::UpdateMovementSpeed()
{
	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->MaxWalkSpeed = bIsSprinting ? SprintSpeed : WalkSpeed;
		Move->MaxWalkSpeedCrouched = CrouchSpeed;
	}
}

void AStealthCharacter::UpdateFootstepNoise(float DeltaTime)
{
	const float Speed2D = GetVelocity().Size2D();
	if (Speed2D < 40.f || !GetCharacterMovement()->IsMovingOnGround())
	{
		FootstepTimer = 0.f;
		return;
	}

	const float Interval = bIsSprinting ? 0.30f : (bIsCrouched ? 0.65f : 0.46f);
	FootstepTimer += DeltaTime;
	if (FootstepTimer >= Interval)
	{
		FootstepTimer = 0.f;
		const float NoiseRadius = bIsSprinting ? 1050.f : (bIsCrouched ? 220.f : 560.f);
		const float Loudness = bIsSprinting ? 1.0f : (bIsCrouched ? 0.25f : 0.6f);

		UAISense_Hearing::ReportNoiseEvent(GetWorld(), GetActorLocation(), Loudness, this, NoiseRadius, FName("Footstep"));
		if (UStealthVisibilitySubsystem* VisSys = GetWorld()->GetSubsystem<UStealthVisibilitySubsystem>())
		{
			VisSys->RecordNoiseRing(GetActorLocation(), NoiseRadius, 1.0f);
		}
	}
}

void AStealthCharacter::UpdateNearbySwitch()
{
	NearbySwitch = nullptr;
	float BestDistSq = FLT_MAX;
	for (TActorIterator<AStealthLightSwitch> It(GetWorld()); It; ++It)
	{
		AStealthLightSwitch* Switch = *It;
		if (!Switch) continue;
		const float DistSq = FVector::DistSquared(GetActorLocation(), Switch->GetActorLocation());
		if (DistSq <= FMath::Square(Switch->InteractRadius) && DistSq < BestDistSq)
		{
			BestDistSq = DistSq;
			NearbySwitch = Switch;
		}
	}
}

void AStealthCharacter::ResetToStart()
{
	if (bIsCrouched)
	{
		UnCrouch();
	}
	bIsSprinting = false;
	UpdateMovementSpeed();
	SetActorTransform(StartTransform, false, nullptr, ETeleportType::TeleportPhysics);
	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->StopMovementImmediately();
	}
	if (Controller)
	{
		Controller->SetControlRotation(StartTransform.Rotator());
	}
}

FString AStealthCharacter::GetStanceLabel() const
{
	if (bIsCrouched) return TEXT("CROUCH");
	if (bIsSprinting) return TEXT("SPRINT");
	return TEXT("WALK");
}
