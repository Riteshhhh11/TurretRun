// Fill out your copyright notice in the Description page of Project Settings.


#include "TurretRunCoopTestGameMode.h"
#include "TurretRunVehicle.h"
#include "TurretPawn.h"
#include "EngineUtils.h"
#include "TimerManager.h"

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
    if (!IsValid(NewPlayer))
    {
        return;
    }

    // Keep players in their original connection order.
    PendingPlayers.AddUnique(NewPlayer);

    UE_LOG(LogTemp, Warning,
        TEXT("[COOP] Player queued: %s | Ready=%d"),
        *GetNameSafe(NewPlayer),
        bReadyToAssign ? 1 : 0);

    // Host may join before BeginPlay.
    // Do not search for level actors yet.
    if (bReadyToAssign)
    {
        AssignPendingPlayers();
    }
}

void ATurretRunCoopTestGameMode::BeginPlay()
{
    Super::BeginPlay();

    bReadyToAssign = true;

    UE_LOG(LogTemp, Warning,
        TEXT("[COOP] GameMode BeginPlay - assigning queued players"));

    AssignPendingPlayers();
}

void ATurretRunCoopTestGameMode::AssignPendingPlayers()
{
    if (!bReadyToAssign ||
        !GetWorld() ||
        PendingPlayers.IsEmpty())
    {
        return;
    }

    ATurretPawn* PlayerTurret = nullptr;

    for (TActorIterator<ATurretPawn> It(GetWorld()); It; ++It)
    {
        ATurretPawn* Turret = *It;

        if (IsValid(Turret) &&
            Turret->ActorHasTag(TEXT("PlayerCrew")) &&
            IsValid(Turret->TurretRunTestVehicle))
        {
            PlayerTurret = Turret;
            break;
        }
    }

    if (!PlayerTurret)
    {
        UE_LOG(LogTemp, Warning,
            TEXT("[COOP] PlayerCrew turret not ready - retrying"));

        if (RetryAttempts++ < 40)
        {
            GetWorld()->GetTimerManager().SetTimer(
                PossessionRetryTimer,
                this,
                &ATurretRunCoopTestGameMode::AssignPendingPlayers,
                0.25f,
                false);
        }
        else
        {
            UE_LOG(LogTemp, Error,
                TEXT("[COOP] Timed out finding PlayerCrew turret"));
        }

        return;
    }

    RetryAttempts = 0;

    while (!PendingPlayers.IsEmpty())
    {
        APlayerController* PC = PendingPlayers[0].Get();
        PendingPlayers.RemoveAt(0);

        if (!IsValid(PC))
        {
            continue;
        }

        APawn* TargetPawn = nullptr;

        if (NextPlayerIndex == 0)
        {
            TargetPawn = PlayerTurret;
        }
        else if (NextPlayerIndex == 1)
        {
            TargetPawn = PlayerTurret->TurretRunTestVehicle;
        }
        else
        {
            UE_LOG(LogTemp, Warning,
                TEXT("[COOP] Extra player has no role yet"));
            continue;
        }

        if (!IsValid(TargetPawn))
        {
            UE_LOG(LogTemp, Error,
                TEXT("[COOP] Invalid target pawn for player %d"),
                NextPlayerIndex);
            continue;
        }

        PC->Possess(TargetPawn);

        if (PC->GetPawn() == TargetPawn)
        {
            UE_LOG(LogTemp, Warning,
                TEXT("[COOP SUCCESS] Player %d possesses %s"),
                NextPlayerIndex,
                *GetNameSafe(TargetPawn));

            ++NextPlayerIndex;
        }
        else
        {
            UE_LOG(LogTemp, Error,
                TEXT("[COOP FAILED] Possess failed for %s"),
                *GetNameSafe(PC));
        }
    }
}



