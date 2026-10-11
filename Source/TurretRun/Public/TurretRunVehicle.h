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
	UPROPERTY(EditAnywhere, Category = "Arcade Physics")
	float DriveForce = 500000.0f;
	
	UPROPERTY(EditAnywhere, Category = "Arcade Physics")
	float SteerTorque = 500000.0f;
	
	UPROPERTY(EditAnywhere, Category = "Arcade Physics")
	float AccelerationSmoothness = 2.0f;
	
	UPROPERTY(EditAnywhere, Category = "Arcade Physics")
	float SteerSmoothness = 5.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxHealth = 100.0f;
	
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
	
	UFUNCTION(BlueprintCallable)
	void Drive(const FInputActionValue& value);
	
	UFUNCTION(BlueprintCallable)
	void Steer(const FInputActionValue& value);
	
private:
	float ForwardInput = 0;
	float RightInput = 0;
	
	float CurrentForwardForce = 0.0f;
	float CurrentSteerTorque = 0.0f;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
