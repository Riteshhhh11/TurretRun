// Fill out your copyright notice in the Description page of Project Settings.


#include "TurretRunCoopTestGameMode.h"
#include "TurretRunVehicle.h"
#include "TurretPawn.h"
#include "EngineUtils.h"

#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

ATurretRunCoopTestGameMode::ATurretRunCoopTestGameMode()
{
	DefaultPawnClass = nullptr;
}


void ATurretRunCoopTestGameMode::
HandleStartingNewPlayer_Implementation(
	APlayerController* NewPlayer)
{
	if (!NewPlayer || !GetWorld())
	{
		return;
	}

	// Find the turret assigned to our playable team.
	ATurretPawn* PlayerTurret = nullptr;

	for (TActorIterator<ATurretPawn> It(GetWorld()); It; ++It)
	{
		if (It->ActorHasTag(TEXT("PlayerCrew")) &&
			IsValid(It->TurretRunTestVehicle))
		{
			PlayerTurret = *It;
			break;
		}
	}

	if (!PlayerTurret)
	{
		UE_LOG(LogTemp, Error,
			TEXT("No turret with PlayerCrew tag and valid vehicle found"));
		return;
	}

	APawn* TargetPawn = nullptr;

	if (NextPlayerIndex == 0)
	{
		// Player 0 drives the car assigned to this turret.
		TargetPawn = PlayerTurret->TurretRunTestVehicle;
	}
	else if (NextPlayerIndex == 1)
	{
		// Player 1 controls that same car's turret.
		TargetPawn = PlayerTurret;
	}
	else
	{
		return;
	}

	if (!IsValid(TargetPawn))
	{
		return;
	}

	NewPlayer->Possess(TargetPawn);

	UE_LOG(LogTemp, Warning,
		TEXT("Player %d possesses %s"),
		NextPlayerIndex,
		*TargetPawn->GetName());

	++NextPlayerIndex;
}


