// Fill out your copyright notice in the Description page of Project Settings.


#include "TurretPawn.h"
#include "TurretRunVehicle.h"
#include "TurretAimComponent.h"

#include "Components/SceneComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

#include "GameFramework/PlayerController.h"
#include "Engine/LocalPlayer.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "Engine/Engine.h"

// Sets default values
ATurretPawn::ATurretPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	//SeparatePawn, for future multiplayer implementation
	bReplicates = true;
	SetReplicateMovement(false);
	
	TurretRoot = CreateDefaultSubobject<USceneComponent>(TEXT("TurretRoot"));
	RootComponent = TurretRoot;
	
	TurretSkeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("TurretMesh"));
	TurretSkeletalMesh->SetupAttachment(TurretRoot);
	TurretSkeletalMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	TurretAimComponent = CreateDefaultSubobject<UTurretAimComponent>(TEXT("TurretAimComponent"));
	TurretSpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("GunnerSpringArm"));
	TurretSpringArm->SetupAttachment(TurretSkeletalMesh,TEXT("GunnerCameraSocket")
	);	TurretSpringArm->TargetArmLength = 350.0f;
	TurretSpringArm->bUsePawnControlRotation = false;
	
	GunnerCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("GunnerCamera"));
	GunnerCamera->SetupAttachment(TurretSpringArm, USpringArmComponent::SocketName);
	
}

// Called when the game starts or when spawned
void ATurretPawn::BeginPlay()
{
	Super::BeginPlay();
	
	//Temporary mounting for solo player testing, Later the game will spawn and mount the turret
	if (HasAuthority() && TurretRunTestVehicle)
	{
		MountToVehicle(TurretRunTestVehicle);
	}
}

void ATurretPawn::MountToVehicle(ATurretRunVehicle* turretVehicle)
{
	if (!turretVehicle || !turretVehicle->ChassisMesh)
	{
		return;
	}
	AttachToComponent(turretVehicle->ChassisMesh, FAttachmentTransformRules::SnapToTargetNotIncludingScale,TEXT("TurretSocket"));
}


// Called every frame
void ATurretPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (TurretSkeletalMesh &&
	TurretSkeletalMesh->DoesSocketExist(TEXT("GunnerCameraSocket")))
	{
		const FRotator SocketRotation =
			TurretSkeletalMesh->GetSocketRotation(
				TEXT("GunnerCameraSocket")
			);

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(
				100,
				0.0f,
				FColor::Yellow,
				FString::Printf(
					TEXT("Socket Rotation: %s"),
					*SocketRotation.ToString()
				)
			);
		}
	}
	
	if (!TurretAimComponent)
	{
		return;
	}
	
	TurretYaw = TurretAimComponent->TurretYaw;
	TurretPitch = TurretAimComponent->TurretPitch;
}

void ATurretPawn::PawnClientRestart()
{
	Super::PawnClientRestart();
	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	
	if (!PlayerController || !PlayerController->GetLocalPlayer())
	{
		return;
	}
	
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());
	if (Subsystem && TurretInputMappingContext)
	{
		Subsystem -> AddMappingContext(TurretInputMappingContext,0);
	}
}
// Called to bind functionality to input
void ATurretPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (EnhancedInput && TurretAimAction)
	{
		EnhancedInput->BindAction(TurretAimAction, ETriggerEvent::Triggered, this, &ATurretPawn::AimTurret);
	}
}
void ATurretPawn::AimTurret(const FInputActionValue& Value)
{
	const FVector2D MouseDelta = Value.Get<FVector2D>();

	UE_LOG(
		LogTemp,
		Warning,
		TEXT("Turret Mouse X: %f | Y: %f"),
		MouseDelta.X,
		MouseDelta.Y
	);

	if (TurretAimComponent)
	{
		TurretAimComponent->AddAimInput(MouseDelta);
	}
}




