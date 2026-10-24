// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Engine/EngineTypes.h"
#include "TurretPawn.generated.h"

struct FInputActionValue;
UCLASS()
class TURRETRUN_API ATurretPawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ATurretPawn();
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Turret")
	class USceneComponent* TurretRoot;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Turret")
	class USkeletalMeshComponent* TurretSkeletalMesh;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Turret")
	class UTurretAimComponent* TurretAimComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Turret")
	class USpringArmComponent* TurretSpringArm;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TurretCamera")
	class UCameraComponent* GunnerCamera;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Turret")
	class UInputMappingContext* TurretInputMappingContext;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Turret")
	class UInputAction* TurretAimAction;
	
	//Only for single player testing
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Turret")
	class ATurretRunVehicle* TurretRunTestVehicle;
	
	// variables used by ABP_Turret
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Turret Aim")
	float TurretYaw = 0.0f;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Turret Aim")
	float TurretPitch = 0.0f;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	class UGunComponent* PrimaryGun;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	FName MuzzleSocket = TEXT("MuzzleSocket");
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	TEnumAsByte<ECollisionChannel> WeaponTraceChannel = ECC_Visibility;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon Input")
	class UInputAction* FireAction;
	
	UFUNCTION()
	void StartFire(const FInputActionValue& Value);
	
	UFUNCTION()
	void StopFire(const FInputActionValue& Value);
	
	UFUNCTION()
	void MountToVehicle(ATurretRunVehicle* TurretVehicle);
	
	UFUNCTION()
	void AimTurret(const FInputActionValue& Value);
	
	UFUNCTION()
	virtual void CalcCamera(
	float DeltaTime,
	FMinimalViewInfo& OutResult) override;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void PawnClientRestart() override;
	
private:
	bool bFireHeld = false;
	float NextLocalFireTime = 0.0f;
	
	UFUNCTION(Server, Reliable)
	void Server_Fire();
	
	UFUNCTION(NetMulticast, Unreliable)
	void NetMultiCastDebugShot(FVector TraceStart, FVector TraceEnd, bool bDidHit);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
