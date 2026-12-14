#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "StealthCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class AStealthLightSwitch;
class UStealthDemoComponent;

UCLASS()
class TACTICALSTEALTH_API AStealthCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AStealthCharacter();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stealth|Demo")
	TObjectPtr<UStealthDemoComponent> DemoComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stealth|Movement")
	float WalkSpeed = 360.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stealth|Movement")
	float SprintSpeed = 620.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stealth|Movement")
	float CrouchSpeed = 190.f;

	UPROPERTY(BlueprintReadOnly, Category = "Stealth")
	float CurrentVisibility = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Stealth")
	bool bIsSprinting = false;

	UPROPERTY(BlueprintReadOnly, Category = "Stealth")
	TObjectPtr<AStealthLightSwitch> NearbySwitch;

	UFUNCTION(BlueprintCallable, Category = "Stealth")
	void ResetToStart();

	FString GetStanceLabel() const;

private:
	FTransform StartTransform;
	float FootstepTimer = 0.f;

	void MoveForward(float Value);
	void MoveRight(float Value);
	void StartSprint();
	void StopSprint();
	void ToggleCrouch();
	void Interact();
	void UpdateMovementSpeed();
	void UpdateFootstepNoise(float DeltaTime);
	void UpdateNearbySwitch();
};
