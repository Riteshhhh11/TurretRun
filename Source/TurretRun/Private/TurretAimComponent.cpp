// Fill out your copyright notice in the Description page of Project Settings.


#include "TurretAimComponent.h"

// Sets default values for this component's properties
UTurretAimComponent::UTurretAimComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UTurretAimComponent::AddAimInput(const FVector2D& MouseDelta)
{
	TargetYaw = FMath::UnwindDegrees(TargetYaw + MouseDelta.X * MousePitchSensitivity);
	TargetPitch = FMath::Clamp(TargetPitch-MouseDelta.Y * MousePitchSensitivity, MinPitch, MaxPitch);
}

// Called when the game starts
void UTurretAimComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UTurretAimComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	const float YawDifference = FMath::FindDeltaAngleDegrees(TurretYaw, TargetYaw);
	const float TargetYawStep = TurretYaw + YawDifference;
	TurretYaw = FMath::UnwindDegrees(FMath::FInterpTo(TurretYaw, TargetYawStep, DeltaTime,AimSmoothness));
	TurretPitch = FMath::FInterpTo(TurretPitch, TargetPitch, DeltaTime,AimSmoothness);
}



