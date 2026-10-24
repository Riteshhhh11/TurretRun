// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h"
#include "TurretRunVehicle.generated.h"

UCLASS()
class TURRETRUN_API ATurretRunVehicle : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ATurretRunVehicle();
	UPROPERTY(EditAnywhere, Category = "Arcade Driving")
	float MaxForwardSpeed = 1700.0f;
	
	UPROPERTY(EditAnywhere, Category = "Arcade Driving")
	float MaxReverseSpeed = 500.0f;
	
	UPROPERTY(EditAnywhere, Category = "Arcade Driving")
	float Acceleration = 280.0f;
	
	UPROPERTY(EditAnywhere, Category = "Arcade Driving")
	float Braking = 850.0f;
	
	UPROPERTY(EditAnywhere, Category = "Arcade Driving")
	float Coasting = 180.0f;
	
	UPROPERTY(EditAnywhere, Category = "Arcade Driving")
	float ThrottleResponse = 2.5f;
	
	UPROPERTY(EditAnywhere, Category = "Arcade Driving")
	float WheelBase = 260.0f;
	
	UPROPERTY(EditAnywhere, Category = "Arcade Steering")
	float SteeringResponse = 3.0f;
	
	UPROPERTY(EditAnywhere, Category = "Arcade Steering")
	float SteeringAngularAcceleration = 3.0f;
	
	UPROPERTY(EditAnywhere, Category = "Arcade Steering")
	float SteeringSign = 1.0f;
	
	UPROPERTY(EditAnywhere, Category = "Arcade Grip")
	float LateralGrip = 5.0f;
	
	UPROPERTY(EditAnywhere,Category = "Turret Aim")
	float MousePitchSensitivity = 0.20f;
	
	UPROPERTY(EditAnywhere, Category = "Turret Aim")
	float MouseYawSensitivity = 0.25f;
	
	UPROPERTY(EditAnywhere, Category = "Turret Aim")
	float TurretAimSmoothness = 12.0f;
	
	UPROPERTY(EditAnywhere, Category = "Turret Aim")
	float MinTurretPitch = -10.0f;
	
	UPROPERTY(EditAnywhere, Category = "Turret Aim")
	float MaxTurretPitch = 45.0f;
	
	UPROPERTY(EditAnywhere, Category = "Turret Input")
	class UInputAction* TurretAimAction = nullptr;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Turret Aim")
	float TurretYaw = 0.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Turret Aim")
	float TurretPitch = 0.0f;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	class UStaticMeshComponent* ChassisMesh;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	class USkeletalMeshComponent* TurretMesh;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	class UStaticMeshComponent* FrontLeftWheel;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	class UStaticMeshComponent* FrontRightWheel;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	class UStaticMeshComponent* RearLeftWheel;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	class UStaticMeshComponent* RearRightWheel;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	class UStaticMeshComponent* RearTailLight;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	class UStaticMeshComponent* FrontHeadLight;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	class UStaticMeshComponent* FrontGrill;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	class UStaticMeshComponent* Spoiler;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	class UStaticMeshComponent* SideMirrors;
	
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	class USpringArmComponent* SpringArm;
	
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	class UCameraComponent* FollowCamera;
	
	UPROPERTY(EditAnywhere, Category = "Input")
	class UInputMappingContext* VehicleMappingContext;
	
	UPROPERTY(EditAnywhere, Category = "Input")
	class UInputAction* DriveAction;
	
	UPROPERTY(EditAnywhere, Category = "Input")
	class UInputAction* SteerAction;
	
	UPROPERTY()
	class UHealthComponent* HealthComponent;
	
	UFUNCTION(BlueprintCallable)
	void Drive(const FInputActionValue& value);
	
	UFUNCTION(BlueprintCallable)
	void Steer(const FInputActionValue& value);
	
	UFUNCTION(BlueprintCallable)
	void AimTurret(const FInputActionValue& value);
	
private:
	float ForwardInput = 0.0f;
	float RightInput = 0.0f;
	
	float CurrentThrottle = 0.0f;
	float CurrentSteeringInput = 0.0f;
	
	float TargetTurretYaw = 0.0f;
	float TargetTurretPitch = 0.0f;
	
	float NetworkInputSendAccumulator = 0.0f;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UFUNCTION()
	void HandleVehicleDeath(AActor* DeadActor);
	
	virtual void PawnClientRestart() override;
	
	UFUNCTION(Server, Unreliable)
	void Server_SetDriveInput(float ThrottleInput, float SteeringInput);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};