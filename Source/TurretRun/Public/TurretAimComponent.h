// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TurretAimComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TURRETRUN_API UTurretAimComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UTurretAimComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret Aim")
	float MouseYawSensitivity = 0.25f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret Aim")
	float MousePitchSensitivity = 0.20f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret Aim")
	float AimSmoothness = 12.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret Aim")
	float MinPitch = -10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret Aim")
	float MaxPitch = 45.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret Aim")
	float TurretYaw = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TurretAim")
	float TurretPitch = 0.0f;

	UFUNCTION()
	void AddAimInput(const FVector2D& MouseDelta);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	float TargetYaw = 0.0f;
	float TargetPitch = 0.0f;

		
};
