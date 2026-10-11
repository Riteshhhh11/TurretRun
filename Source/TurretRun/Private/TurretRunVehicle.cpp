// Fill out your copyright notice in the Description page of Project Settings.


#include "TurretRunVehicle.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Sound/SoundWaveProxyPlayer.h"


// Sets default values
ATurretRunVehicle::ATurretRunVehicle()
{
	ChassisMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ChassisMesh"));
	RootComponent = ChassisMesh; 
	
	ChassisMesh -> SetSimulatePhysics(false);  
	
	TurretMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("TurretMesh"));
	TurretMesh -> SetupAttachment(ChassisMesh, TEXT("TurretSocket"));
	
	FrontLeftWheel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FrontLeftWheel_Socket"));
	FrontLeftWheel -> SetupAttachment(ChassisMesh, TEXT("FrontLeftWheel_Socket"));
	
	FrontRightWheel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FrontRightWheel_Socket"));
	FrontRightWheel -> SetupAttachment(ChassisMesh, TEXT("FrontRightWheel_Socket"));
	
	RearLeftWheel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RearLeftWheel_Socket"));
	RearLeftWheel -> SetupAttachment(ChassisMesh, TEXT("RearLeftWheel_Socket"));
	
	RearRightWheel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RearRightWheel_Socket"));
	RearRightWheel -> SetupAttachment(ChassisMesh, TEXT("RearRightWheel_Socket"));
	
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
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(VehicleMappingContext, 0);
		}
	}
	FrontLeftInitialRotation = FrontLeftWheel->GetRelativeRotation();
	FrontRightInitialRotation = FrontRightWheel->GetRelativeRotation();
}

// Called every frame
void ATurretRunVehicle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	const float Throttle = FMath::Clamp(ForwardInput, -1.0f, 1.0f);
	const float TargetSpeed = Throttle >= 0.0f 
		? Throttle * MaxForwardSpeed 
		: Throttle * MaxReverseSpeed;
	
	float SpeedChangeRate = Acceleration;
	
	if (FMath::IsNearlyZero(Throttle, 0.01f))
	{
		SpeedChangeRate = Coasting;
	}
	else if ((CurrentSpeed > 0.0f && TargetSpeed < 0.0f) || CurrentSpeed < 0.0f && TargetSpeed > 0.0f)
	{
		SpeedChangeRate = Braking;
	}
	
	CurrentSpeed = FMath::FInterpConstantTo(CurrentSpeed, TargetSpeed, DeltaTime, SpeedChangeRate);
	
	CurrentSteeringInput = FMath::FInterpTo(CurrentSteeringInput, FMath::Clamp(RightInput, -1.0f, 1.0f), DeltaTime, SteeringResponse);

	const float SpeedRatio = FMath::Clamp(FMath::Abs(CurrentSpeed) / FMath::Max(MaxForwardSpeed,1.0f),0.0f,1.0f);
	const float SteeringMultiplier = FMath::Lerp(1.0f, 0.3f, SpeedRatio);
	const float SteeringAngle = CurrentSteeringInput * MaxSteeringAngle * SteeringMultiplier;
	
	//FrontLeftWheel -> SetRelativeRotation(FrontLeftInitialRotation + FRotator(0.0f, SteeringAngle, 0.0f));
	//FrontRightWheel -> SetRelativeRotation(FrontRightInitialRotation + FRotator(0.0f, SteeringAngle, 0.0f));
	
	const FVector StartLocation = GetActorLocation();
	const FVector DriveDirection = GetActorRightVector();
	
	const FVector Movement = DriveDirection * CurrentSpeed * DeltaTime;
	
	FHitResult Hit;
	AddActorWorldOffset(Movement, true, &Hit);
	
	if (Hit.IsValidBlockingHit())
	{
		CurrentSpeed = 0.0f;
		return;
	}
	
	const FVector ActualMovement = GetActorLocation() - StartLocation;
	
	const float DistanceTraveled = FVector::DotProduct(ActualMovement, DriveDirection);
	
	if (WheelBase > 1.0f)
	{
		const float AngleRadians = FMath::DegreesToRadians(SteeringAngle);
		const float DeltaYaw = FMath::RadiansToDegrees(DistanceTraveled/WheelBase) * FMath::Tan((AngleRadians));
		AddActorWorldRotation(FRotator(0.0f,DeltaYaw,0.0f));
	}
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
}

void ATurretRunVehicle::Steer(const FInputActionValue& Value)
{
	RightInput = Value.Get<float>();
}

