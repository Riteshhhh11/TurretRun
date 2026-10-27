// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "TurretRunSessionSubsystem.generated.h"

UCLASS()
class TURRETRUN_API UTurretRunSessionSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "TurretRun|Sessions")
	void HostLan();
	
	UFUNCTION(BlueprintCallable, Category = "TurretRun|Sessions")
	void FindAndJoinLAN();

	virtual void Deinitialize() override;
	
private:
	IOnlineSessionPtr SessionInterface;
	
	TSharedPtr<FOnlineSessionSearch> SessionSearch;
	
	FDelegateHandle CreateHandle;
	FDelegateHandle FindHandle;
	FDelegateHandle JoinHandle;
	
	bool EnsureSessionInterface();
	
	
	void OnCreateComplete(FName Name, bool bSuccess);
	void OnFindComplete(bool bSuccess);
	void OnJoinComplete(FName Name, EOnJoinSessionCompleteResult::Type Result);
};
