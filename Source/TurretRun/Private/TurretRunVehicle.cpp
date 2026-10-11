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

	const float SteeringAngle = CurrentSteeringInput * MaxSteeringAngle;
	
	//FrontLeftWheel -> SetRelativeRotation(FrontLeftInitialRotation + FRotator(0.0f, SteeringAngle, 0.0f));
	//FrontRightWheel -> SetRelativeRotation(FrontRightInitialRotation + FRotator(0.0f, SteeringAngle, 0.0f));
	
	if (WheelBase > 1.0f)
	{
		const float AngleRadians = FMath::DegreesToRadians(SteeringAngle);
		const float YawRate = (CurrentSpeed / WheelBase) * FMath::Tan(AngleRadians);
		const float DeltaYaw = FMath::RadiansToDegrees(YawRate * DeltaTime);
		AddActorWorldRotation(FRotator(0.0f, DeltaYaw, 0.0f));
	}
	
	const FVector Movement = GetActorRightVector()* CurrentSpeed * DeltaTime;
	AddActorWorldOffset(Movement, true);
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

