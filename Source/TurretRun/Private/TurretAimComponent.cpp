// Fill out your copyright notice in the Description page of Project Settings.


#include "TurretAimComponent.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/Pawn.h"

// Sets default values for this component's properties
UTurretAimComponent::UTurretAimComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicatedByDefault(true);

	// ...
}

void UTurretAimComponent::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(UTurretAimComponent,ReplicatedTargetAim);
}

void UTurretAimComponent::AddAimInput(const FVector2D& MouseDelta)
{
	TargetYaw = FMath::UnwindDegrees(TargetYaw + MouseDelta.X * MouseYawSensitivity);
	TargetPitch = FMath::Clamp(TargetPitch-MouseDelta.Y * MousePitchSensitivity, MinPitch, MaxPitch);
}

void UTurretAimComponent::Server_SetAim_Implementation(FVector2D DesiredAim)
{
	if (!GetOwner() || !GetOwner()-> HasAuthority())
	{
		return;
	}
	
	if (!FMath::IsFinite(DesiredAim.X) || !FMath::IsFinite(DesiredAim.Y))
	{
		return;
	}
	
	TargetYaw = FMath::UnwindDegrees(DesiredAim.X);
	TargetPitch = FMath::Clamp(DesiredAim.Y, MinPitch, MaxPitch);
	
	ReplicatedTargetAim = FVector2D(TargetYaw, TargetPitch);
}

// Called when the game starts
void UTurretAimComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame

void UTurretAimComponent::TickComponent(
    float DeltaTime,
    ELevelTick TickType,
    FActorComponentTickFunction* ThisTickFunction
)
{
    Super::TickComponent(
        DeltaTime,
        TickType,
        ThisTickFunction
    );

    APawn* OwnerPawn = Cast<APawn>(GetOwner());

    if (OwnerPawn)
    {
        // The locally controlled gunner handles input.
        if (OwnerPawn->IsLocallyControlled())
        {
            if (OwnerPawn->HasAuthority())
            {
                // Listen-server gunner:
                // Store aim directly on the server.
                ReplicatedTargetAim = FVector2D(
                    TargetYaw,
                    TargetPitch
                );
            }
            else
            {
                // Remote gunner client:
                // Send aim updates at most 30 times per second.
                AimSendAccumulator += DeltaTime;

                if (AimSendAccumulator >= (1.0f / 30.0f))
                {
                    AimSendAccumulator = 0.0f;

                    const FVector2D DesiredAim(
                        TargetYaw,
                        TargetPitch
                    );

                    // Continue sending until the server's
                    // replicated aim matches our local aim.
                    if (!DesiredAim.Equals(
                            ReplicatedTargetAim, 0.05f))
                    {
                        Server_SetAim(DesiredAim);
                    }
                }
            }
        }
        else
        {
            // Server copy of a remote gunner AND
            // other clients follow authoritative aim.
            TargetYaw = ReplicatedTargetAim.X;
            TargetPitch = ReplicatedTargetAim.Y;
        }
    }

    // Smooth horizontal rotation.
    const float YawDifference =
        FMath::FindDeltaAngleDegrees(
            TurretYaw,
            TargetYaw
        );

    TurretYaw = FMath::UnwindDegrees(
        FMath::FInterpTo(
            TurretYaw,
            TurretYaw + YawDifference,
            DeltaTime,
            AimSmoothness
        )
    );

    // Smooth vertical rotation.
    TurretPitch = FMath::FInterpTo(
        TurretPitch,
        TargetPitch,
        DeltaTime,
        AimSmoothness
    );
}




