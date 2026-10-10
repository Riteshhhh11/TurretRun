// Fill out your copyright notice in the Description page of Project Settings.


#include "TurretRunVehicle.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"


// Sets default values
ATurretRunVehicle::ATurretRunVehicle()
{
	ChassisMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ChassisMesh"));
	RootComponent = ChassisMesh; 
	
	ChassisMesh -> SetSimulatePhysics(true);  
	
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
}

// Called every frame
void ATurretRunVehicle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	FVector PushForce = ChassisMesh->GetForwardVector() * ForwardInput * DriveForce;
	ChassisMesh -> AddForce(PushForce);
	
	FVector TurnTorque = FVector(0.0f,0.0f, RightInput * SteerTorque);
	ChassisMesh->AddTorqueInDegrees(TurnTorque);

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

