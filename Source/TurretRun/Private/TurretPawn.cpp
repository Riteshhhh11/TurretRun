// Fill out your copyright notice in the Description page of Project Settings.


#include "TurretPawn.h"
#include "TurretRunVehicle.h"
#include "TurretAimComponent.h"
#include "GunComponent.h"
#include "WeaponDataAsset.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/DamageType.h"
#include "DrawDebugHelpers.h"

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
	TurretSpringArm->SetupAttachment(TurretSkeletalMesh,TEXT("GunnerCameraSocket"));
	TurretSpringArm->TargetArmLength = 350.0f;
	TurretSpringArm->bUsePawnControlRotation = false;
	
	GunnerCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("GunnerCamera"));
	GunnerCamera->SetupAttachment(TurretSpringArm, USpringArmComponent::SocketName);
	
	PrimaryGun = CreateDefaultSubobject<UGunComponent>(TEXT("PrimaryGun"));
	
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

void ATurretPawn::CalcCamera(
	float DeltaTime,
	FMinimalViewInfo& OutResult)
{
	if (IsValid(GunnerCamera))
	{
		GunnerCamera->GetCameraView(
			DeltaTime,
			OutResult
		);
		return;
	}

	Super::CalcCamera(DeltaTime, OutResult);
}

void ATurretPawn::MountToVehicle(
	ATurretRunVehicle* TurretVehicle)
{
	if (!HasAuthority() ||
		!IsValid(TurretVehicle) ||
		!IsValid(TurretVehicle->ChassisMesh))
	{
		return;
	}

	const bool bMounted = AttachToComponent(
		TurretVehicle->ChassisMesh,
		FAttachmentTransformRules::SnapToTargetNotIncludingScale,
		TEXT("TurretSocket")
	);

	UE_LOG(LogTemp, Warning,
		TEXT("[TURRET MOUNT] Turret=%s Desired=%s Actual=%s Success=%s"),
		*GetNameSafe(this),
		*GetNameSafe(TurretVehicle),
		*GetNameSafe(GetAttachParentActor()),
		bMounted ? TEXT("YES") : TEXT("NO")
	);

	if (bMounted)
	{
		ForceNetUpdate();
		TurretVehicle->ForceNetUpdate();
	}
}


// Called every frame
void ATurretPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (IsLocallyControlled() && GetWorld())
	{
		static float NextDebugTime = 0.f;

		if (GetWorld()->GetTimeSeconds() >= NextDebugTime)
		{
			NextDebugTime = GetWorld()->GetTimeSeconds() + 2.f;

			APlayerController* PC =
				Cast<APlayerController>(GetController());

			FVector ViewLocation = FVector::ZeroVector;
			FRotator ViewRotation = FRotator::ZeroRotator;

			if (PC)
			{
				PC->GetPlayerViewPoint(ViewLocation, ViewRotation);
			}

			UE_LOG(LogTemp, Warning,
				TEXT("[GUNNER POSITION] AttachedTo=%s | Pawn=%s | Camera=%s | ActualView=%s | Mapping=%s"),
				*GetNameSafe(GetAttachParentActor()),
				*GetActorLocation().ToString(),
				GunnerCamera
					? *GunnerCamera->GetComponentLocation().ToString()
					: TEXT("None"),
				*ViewLocation.ToString(),
				*GetNameSafe(TurretInputMappingContext));
		}
	}
	
	if (!TurretAimComponent)
	{
		return;
	}
	
	TurretYaw = TurretAimComponent->TurretYaw;
	TurretPitch = TurretAimComponent->TurretPitch;
	if (IsLocallyControlled() && bFireHeld && PrimaryGun && PrimaryGun->WeaponData && GetWorld())
	{
		const float Now = GetWorld()->GetTimeSeconds();
		if (Now >= NextLocalFireTime)
		{
			NextLocalFireTime = Now + FMath::Max(PrimaryGun->WeaponData->FireInterval, 0.01f);
			Server_Fire();
		}
	}
}

void ATurretPawn::PawnClientRestart()
{
	Super::PawnClientRestart();

	APlayerController* PlayerController =
		Cast<APlayerController>(GetController());

	if (!PlayerController ||
		!PlayerController->GetLocalPlayer())
	{
		return;
	}
	if (GunnerCamera)
    {
        GunnerCamera->SetActive(true);
    }
    
    PlayerController->SetViewTarget(this);
	
	UE_LOG(LogTemp, Warning,
        TEXT("[GUNNER VIEW] Pawn=%s | ViewTarget=%s | CameraActive=%d"),
        *GetNameSafe(PlayerController->GetPawn()),
        *GetNameSafe(PlayerController->GetViewTarget()),
        GunnerCamera && GunnerCamera->IsActive() ? 1 : 0);

	UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<
			UEnhancedInputLocalPlayerSubsystem>(
				PlayerController->GetLocalPlayer());

	if (!Subsystem)
	{
		return;
	}

	// Turret aiming and firing.
	if (TurretInputMappingContext)
	{
		Subsystem->AddMappingContext(
			TurretInputMappingContext, 1);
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
	
	if (EnhancedInput && FireAction)
	{
		EnhancedInput->BindAction(FireAction, ETriggerEvent::Started, this, &ATurretPawn::StartFire);
		EnhancedInput->BindAction(FireAction, ETriggerEvent::Completed, this, &ATurretPawn::StopFire);
		EnhancedInput->BindAction(FireAction, ETriggerEvent::Canceled, this, &ATurretPawn::StopFire);
	}
	UE_LOG(
	LogTemp,
	Warning,
	TEXT("[TURRET INPUT] %s controls vehicle: %s"),
	*GetName(),
	*GetNameSafe(TurretRunTestVehicle)
);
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
void ATurretPawn::StartFire(const FInputActionValue& Value)
{
	bFireHeld = true;
	UE_LOG(
		LogTemp,
		Warning,
		TEXT("FIRE BUTTON PRESSED")
	);
}

void ATurretPawn::StopFire(const FInputActionValue& Value)
{
	bFireHeld = false;
}

void ATurretPawn::Server_Fire_Implementation()
{
	UE_LOG(
	LogTemp,
	Warning,
	TEXT("SERVER FIRE CALLED - WeaponData: %s"),
	PrimaryGun && PrimaryGun->WeaponData
		? TEXT("VALID")
		: TEXT("MISSING")
);
	if (!HasAuthority() || !PrimaryGun || !PrimaryGun->WeaponData || !TurretSkeletalMesh || !GetWorld())
	{
		return;
	}
	
	if (!TurretSkeletalMesh->DoesSocketExist(MuzzleSocket))
	{
		UE_LOG(
		   LogTemp,
		   Warning,
		   TEXT("MuzzleSocket missing on turret!")
	   );
		return;
	}
	
	//Server Validates ammo and cooldown
	if (!PrimaryGun->TryConsumeShot())
	{
		return;
	}
	const UWeaponDataAsset* Weapon = PrimaryGun->WeaponData;
	
	//Get animated Muzzle position and direction
	const FTransform Muzzle = TurretSkeletalMesh->GetSocketTransform(MuzzleSocket, RTS_World);
	
	const FVector Start = Muzzle.GetLocation();
	
	FVector Direction = Muzzle.GetUnitAxis(EAxis::Y).GetSafeNormal();
	
	if (Direction.IsNearlyZero())
	{
		return;
	}
	if (Weapon -> SpreadDegrees > 0.0f)
	{
		Direction = FMath::VRandCone(Direction, FMath::DegreesToRadians(Weapon->SpreadDegrees));
	}
	
	const FVector End = Start + Direction * Weapon->Range;
	
	FCollisionQueryParams Params(SCENE_QUERY_STAT(TurretFire), false);
	
	//Dont shoot our own turret / vehicle
	Params.AddIgnoredActor(this);
	
	if (AActor* Vehicle = GetAttachParentActor())
	{
		Params.AddIgnoredActor(Vehicle);
	}
	
	FHitResult Hit;
	
	const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, WeaponTraceChannel.GetValue(), Params);
	if (bHit && Hit.GetActor())
	{
		UClass* DamageClass =Weapon->DamageType? Weapon ->DamageType.Get() : UDamageType::StaticClass();
		UGameplayStatics::ApplyPointDamage(Hit.GetActor(), Weapon->Damage, Direction, Hit, GetController(), this, DamageClass);
		UE_LOG(
			LogTemp,
			Warning,
			TEXT("Turret hit: %s"),
			*Hit.GetActor()->GetName()
		);
	}
	
	//Show the shot in both player windows
	NetMultiCastDebugShot(Start, bHit ? Hit.ImpactPoint : End, bHit);
}

void ATurretPawn::NetMultiCastDebugShot_Implementation(FVector TraceStart, FVector TraceEnd, bool bDidHit)
{
	if (!GetWorld())
	{
		return;
	}
	DrawDebugLine(GetWorld(), TraceStart, TraceEnd, bDidHit? FColor::Red: FColor::Green, false, 0.4f, 0, 2.0f);
	if (bDidHit)
	{
		DrawDebugPoint(
		   GetWorld(),
		   TraceEnd,
		   12.0f,
		   FColor::Yellow,
		   false,
		   0.4f
	   );
	}
}




