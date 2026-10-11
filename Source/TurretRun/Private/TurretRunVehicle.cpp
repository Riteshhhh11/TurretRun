// Fill out your copyright notice in the Description page of Project Settings.


#include "TurretRunVehicle.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"


// Sets default values
ATurretRunVehicle::ATurretRunVehicle()
{
	ChassisMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ChassisMesh"));
	RootComponent = ChassisMesh; 
	
	ChassisMesh -> SetMobility(EComponentMobility::Movable);
	ChassisMesh -> SetCollisionProfileName(TEXT("PhysicsActor"));
	
	ChassisMesh -> SetSimulatePhysics(true);  
	ChassisMesh -> SetEnableGravity(true);
	
	ChassisMesh -> SetLinearDamping(0.25f);
	ChassisMesh -> SetAngularDamping(4.0f);
	
	TurretMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("TurretMesh"));
	TurretMesh -> SetupAttachment(ChassisMesh, TEXT("TurretSocket"));
	TurretMesh -> SetCollisionEnabled(ECollisionEnabled::NoCollision);

	
	FrontLeftWheel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FrontLeftWheel_Socket"));
	FrontLeftWheel -> SetupAttachment(ChassisMesh, TEXT("FrontLeftWheel_Socket"));
	FrontLeftWheel -> SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	FrontRightWheel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FrontRightWheel_Socket"));
	FrontRightWheel -> SetupAttachment(ChassisMesh, TEXT("FrontRightWheel_Socket"));
	FrontRightWheel -> SetCollisionEnabled(ECollisionEnabled::NoCollision);

	
	RearLeftWheel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RearLeftWheel_Socket"));
	RearLeftWheel -> SetupAttachment(ChassisMesh, TEXT("RearLeftWheel_Socket"));
	RearLeftWheel -> SetCollisionEnabled(ECollisionEnabled::NoCollision);

	
	RearRightWheel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RearRightWheel_Socket"));
	RearRightWheel -> SetupAttachment(ChassisMesh, TEXT("RearRightWheel_Socket"));
	RearRightWheel -> SetCollisionEnabled(ECollisionEnabled::NoCollision);

	
	RearTailLight = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RearTailLight_Socket"));
	RearTailLight -> SetupAttachment(ChassisMesh, TEXT("RearTailLight_Socket"));
	
	FrontHeadLight = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FrontHeadLight_Socket"));
	FrontHeadLight -> SetupAttachment(ChassisMesh, TEXT("FrontHeadLight_Socket"));
	
	FrontGrill = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FrontGrill_Socket"));
	FrontGrill -> SetupAttachment(ChassisMesh, TEXT("FrontGrill_Socket"));
	
	Spoiler = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Spoiler_Socket"));
	Spoiler -> SetupAttachment(ChassisMesh, TEXT("Spoiler_Socket"));
	
	SideMirrors = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SideMirrors_Socket"));
	SideMirrors -> SetupAttachment(ChassisMesh, TEXT("SideMirrors_Socket"));
	
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm -> SetupAttachment(ChassisMesh);
	SpringArm -> TargetArmLength = 600.0f;
	SpringArm -> SetRelativeRotation(FRotator(-20.0f, 0.0f, 0.0f));
	SpringArm -> bInheritPitch = false;
	SpringArm -> bInheritRoll = false;
	
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ATurretRunVehicle::BeginPlay()
{
	Super::BeginPlay();
	
	UE_LOG(LogTemp, Warning,
		TEXT("CHASSIS PHYSICS: %s"),
		ChassisMesh->IsSimulatingPhysics()
			? TEXT("ENABLED")
			: TEXT("DISABLED")
	);

	UE_LOG(LogTemp, Warning,
		TEXT("CHASSIS GRAVITY: %s"),
		ChassisMesh->IsGravityEnabled()
			? TEXT("ENABLED")
			: TEXT("DISABLED")
	);

	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(VehicleMappingContext, 0);
		}
	}
	// FrontLeftInitialRotation = FrontLeftWheel->GetRelativeRotation();
	// FrontRightInitialRotation = FrontRightWheel->GetRelativeRotation();
}

// Called every frame

void ATurretRunVehicle::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 1. Read player input
    const float ThrottleInput =
        FMath::Clamp(ForwardInput, -1.0f, 1.0f);

    const float SteeringInput =
        FMath::Clamp(RightInput, -1.0f, 1.0f);

    // 2. Smooth input
    CurrentThrottle = FMath::FInterpTo(
        CurrentThrottle,
        ThrottleInput,
        DeltaTime,
        ThrottleResponse
    );

    CurrentSteeringInput = FMath::FInterpTo(
        CurrentSteeringInput,
        SteeringInput,
        DeltaTime,
        SteeringResponse
    );

    // 3. Get real physics velocity
    // Your car model faces local +Y.
    const FVector DriveDirection =
        ChassisMesh->GetRightVector();

    const FVector Velocity =
        ChassisMesh->GetPhysicsLinearVelocity();

    const float ForwardSpeed =
        FVector::DotProduct(Velocity, DriveDirection);

    // 4. Simple ground check
    const FVector GroundStart =
        ChassisMesh->Bounds.Origin;

    const FVector GroundEnd =
        GroundStart - FVector::UpVector *
        (ChassisMesh->Bounds.BoxExtent.Z + 50.0f);

    FCollisionQueryParams GroundQuery;
    GroundQuery.AddIgnoredActor(this);

    FHitResult GroundHit;

    const bool bGrounded =
        GetWorld()->LineTraceSingleByChannel(
            GroundHit,
            GroundStart,
            GroundEnd,
            ECC_Visibility,
            GroundQuery
        );

    // // 5. Turn front wheel meshes visually
    // const float WheelYaw =
    //     CurrentSteeringInput *
    //     MaxSteeringAngle *
    //     SteeringSign;
    //
    // // FrontLeftWheel->SetRelativeRotation(
    // //     FrontLeftInitialRotation +
    // //     FRotator(0.0f, WheelYaw, 0.0f)
    // // );
    // //
    // // FrontRightWheel->SetRelativeRotation(
    // //     FrontRightInitialRotation +
    // //     FRotator(0.0f, WheelYaw, 0.0f)
    // // );
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			102,
			0.0f,
			FColor::Yellow,
			FString::Printf(
				TEXT("Grounded: %s | Physics: %s"),
				bGrounded ? TEXT("YES") : TEXT("NO"),
				ChassisMesh->IsSimulatingPhysics()
					? TEXT("YES") : TEXT("NO")
			)
		);
	}

    // if (!bGrounded)
    // {
    //     return;
    // }

    // 6. Apply driving and braking acceleration
    if (FMath::Abs(ThrottleInput) > 0.01f)
    {
        // Brake before changing direction
        if (FMath::Abs(ForwardSpeed) > 25.0f &&
            ForwardSpeed * ThrottleInput < 0.0f)
        {
            ChassisMesh->AddForce(
                DriveDirection *
                (-FMath::Sign(ForwardSpeed) * Braking),
                NAME_None,
                true
            );
        }
        else
        {
            const bool bWithinSpeedLimit =
                CurrentThrottle > 0.0f
                ? ForwardSpeed < MaxForwardSpeed
                : ForwardSpeed > -MaxReverseSpeed;

            if (bWithinSpeedLimit)
            {
                ChassisMesh->AddForce(
                    DriveDirection *
                    (CurrentThrottle * Acceleration),
                    NAME_None,
                    true
                );
            }
        }
    }
    // 7. Coasting when throttle is released
    else if (FMath::Abs(ForwardSpeed) > 2.0f)
    {
        const float SafeDeltaTime =
            FMath::Max(DeltaTime, 0.001f);

        const float CoastDecel = FMath::Min(
            Coasting,
            FMath::Abs(ForwardSpeed) / SafeDeltaTime
        );

        ChassisMesh->AddForce(
            DriveDirection *
            (-FMath::Sign(ForwardSpeed) * CoastDecel),
            NAME_None,
            true
        );
    }

    // 8. Apply sideways grip
    const FVector PlanarVelocity =
        FVector::VectorPlaneProject(
            Velocity,
            FVector::UpVector
        );

    const FVector PlanarDriveDirection =
        FVector::VectorPlaneProject(
            DriveDirection,
            FVector::UpVector
        ).GetSafeNormal();

    if (!PlanarDriveDirection.IsNearlyZero())
    {
        const FVector SidewaysVelocity =
            PlanarVelocity -
            PlanarDriveDirection *
            FVector::DotProduct(
                PlanarVelocity,
                PlanarDriveDirection
            );

        ChassisMesh->AddForce(
            -SidewaysVelocity * LateralGrip,
            NAME_None,
            true
        );
    }

    // 9. Physics-based steering
    const float SpeedFactor = FMath::Clamp(
        (FMath::Abs(ForwardSpeed) - 10.0f) / 150.0f,
        0.0f,
        1.0f
    );

    const float FastFactor = FMath::Lerp(
        1.0f,
        0.40f,
        FMath::Clamp(
            FMath::Abs(ForwardSpeed) /
            FMath::Max(MaxForwardSpeed, 1.0f),
            0.0f,
            1.0f
        )
    );

    const float ReverseFactor =
        ForwardSpeed < 0.0f ? -1.0f : 1.0f;

    const float YawAccel =
        CurrentSteeringInput *
        SteeringSign *
        ReverseFactor *
        SteeringAngularAcceleration *
        SpeedFactor *
        FastFactor;

    ChassisMesh->AddTorqueInRadians(
        FVector(0.0f, 0.0f, YawAccel),
        NAME_None,
        true
    );
}


// Called to bind functionality to input
void ATurretRunVehicle::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(DriveAction, ETriggerEvent::Triggered, this, &ATurretRunVehicle::Drive);
		EnhancedInputComponent->BindAction(DriveAction, ETriggerEvent::Completed, this, &ATurretRunVehicle::Drive);
		
		EnhancedInputComponent->BindAction(SteerAction, ETriggerEvent::Triggered, this, &ATurretRunVehicle::Steer);
		EnhancedInputComponent->BindAction(SteerAction, ETriggerEvent::Completed, this, &ATurretRunVehicle::Steer);
	}
}


void ATurretRunVehicle::Drive(const FInputActionValue& Value)
{
	ForwardInput = Value.Get<float>();

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			200,
			0.0f,
			FColor::Cyan,
			FString::Printf(
				TEXT("Throttle: %.2f | Accel: %.1f | Max: %.1f | Speed: %.1f"),
				CurrentThrottle,
				Acceleration,
				MaxForwardSpeed,
				ForwardInput
			)
		);
	}
}

void ATurretRunVehicle::Steer(const FInputActionValue& Value)
{
	RightInput = Value.Get<float>();
}

