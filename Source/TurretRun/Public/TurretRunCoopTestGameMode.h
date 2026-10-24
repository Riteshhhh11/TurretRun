// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TimerManager.h"
#include "GameFramework/GameModeBase.h"
#include "TurretRunCoopTestGameMode.generated.h"

/**
 * 
 */
UCLASS()
class TURRETRUN_API ATurretRunCoopTestGameMode : public AGameModeBase
{
	GENERATED_BODY()
public:
	ATurretRunCoopTestGameMode();
	
protected:
	virtual void HandleStartingNewPlayer_Implementation(APlayerController *NewPlayerController) override;
	virtual void BeginPlay() override;
	
protected:
	int32 NextPlayerIndex;
	TArray<TObjectPtr<APlayerController>> PendingPlayers;
	
	bool bReadyToAssign = false;
	int32 RetryAttempts = 0;
	
	FTimerHandle PossessionRetryTimer;
	
	void AssignPendingPlayers();
};
