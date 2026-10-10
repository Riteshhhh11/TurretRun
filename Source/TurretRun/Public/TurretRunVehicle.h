// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "TurretRunVehicle.generated.h"

UCLASS()
class TURRETRUN_API ATurretRunVehicle : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ATurretRunVehicle();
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
	
	UPROPERTY(EditAnywhere, Category = "Arcade Physics")
	float DriveForce = 500000.0f;
	
	UPROPERTY(EditAnywhere, Category = "Arcade Physics")
	float SteerTorque = 500000.0f;
	
	UFUNCTION(BlueprintCallable)
	void Drive(float InputValue);
	
	UFUNCTION(BlueprintCallable)
	void Steer(float InputValue);
	
private:
	float ForwardInput = 0;
	float RightInput = 0;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
