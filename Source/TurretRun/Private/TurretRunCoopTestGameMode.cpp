// Fill out your copyright notice in the Description page of Project Settings.


#include "TurretRunCoopTestGameMode.h"
#include "TurretRunVehicle.h"
#include "TurretPawn.h"

#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

ATurretRunCoopTestGameMode::ATurretRunCoopTestGameMode()
{
	DefaultPawnClass = nullptr;
}

void ATurretRunCoopTestGameMode::HandleStartingNewPlayer_Implementation(APlayerController *NewPlayerController)
{
	if (!NewPlayerController || !GetWorld())
	{
		return;
	}
	APawn* TargetPawn = nullptr;
	if (NextPlayerIndex == 0)
	{
		TargetPawn = Cast<APawn>(UGameplayStatics::GetActorOfClass(GetWorld(),ATurretRunVehicle::StaticClass()));
	}
	else if (NextPlayerIndex == 1)
	{
		TargetPawn = Cast<APawn>(UGameplayStatics::GetActorOfClass(GetWorld(), ATurretPawn::StaticClass()));
	}
	if (!TargetPawn)
	{
		UE_LOG(
			LogTemp,
			Warning,
			TEXT("Coop Test: No pawn found for player %d"),
			NextPlayerIndex
		);
		return;
	}
	NewPlayerController->Possess((TargetPawn));
	UE_LOG(
		LogTemp,
		Warning,
		TEXT("Player %d now controls %s"),
		NextPlayerIndex,
		*TargetPawn->GetName()
	);
	++NextPlayerIndex;
}

