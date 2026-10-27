// Fill out your copyright notice in the Description page of Project Settings.


#include "TurretRunSessionSubsystem.h"

#include "OnlineSubsystemUtils.h"
#include "OnlineSessionSettings.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

namespace
{
	const FName GameSessionName(TEXT("GameSession"));
	const FName GameIdentifier(TEXT("TurretRunGame"));
}

bool UTurretRunSessionSubsystem::EnsureSessionInterface()
{
	if (!SessionInterface.IsValid())
	{
		SessionInterface = Online::GetSessionInterface(GetWorld());
	}
	
	if (!SessionInterface.IsValid())
	{
		UE_LOG(LogTemp, Error,
		   TEXT("[SESSION] Online session interface unavailable"));
		return false;
	}
	return true;
}

void UTurretRunSessionSubsystem::HostLan()
{
	if (!EnsureSessionInterface())
	{
		return;
	}
	if (SessionInterface->GetNamedSession(GameSessionName))
	{
		UE_LOG(LogTemp, Warning,
			TEXT("[SESSION] Session already exists"));
		return;
	}
	
	FOnlineSessionSettings SessionSettings;
	
	SessionSettings.bIsLANMatch = true;
	SessionSettings.bShouldAdvertise = true;
	SessionSettings.bAllowJoinInProgress = true;
	SessionSettings.NumPublicConnections = 4;
	SessionSettings.bUsesPresence = false;
	SessionSettings.bUseLobbiesIfAvailable = false;
	
	//identify sessions belonging to the game
	SessionSettings.Set(GameIdentifier, FString(TEXT("TurretRunLAN")),EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
	
	CreateHandle = SessionInterface->AddOnCreateSessionCompleteDelegate_Handle(FOnCreateSessionCompleteDelegate::CreateUObject(this, &UTurretRunSessionSubsystem::OnCreateComplete));
	UE_LOG(LogTemp, Warning,
	   TEXT("[SESSION] Creating LAN session..."));
	
	if (!SessionInterface->CreateSession(0, GameSessionName, SessionSettings))
	{
		SessionInterface->ClearOnCreateSessionCompleteDelegate_Handle(CreateHandle);
		UE_LOG(LogTemp, Error,
			TEXT("[SESSION] CreateSession request failed"));
	}
}

void UTurretRunSessionSubsystem::OnCreateComplete(FName Name, bool bSuccess)
{
	if (SessionInterface.IsValid())
	{
		SessionInterface->ClearOnCreateSessionCompleteDelegate_Handle(CreateHandle);
	}
	UE_LOG(LogTemp, Warning,
	   TEXT("[SESSION] Create complete: %s"),
	   bSuccess ? TEXT("SUCCESS") : TEXT("FAILED"));

	if (!bSuccess || !GetWorld())
	{
		return;
	}
	
	UGameplayStatics::OpenLevel(GetWorld(), FName(TEXT("/Game/TurretRunMap")), true, TEXT("listen"));
}

void UTurretRunSessionSubsystem::FindAndJoinLAN()
{
	if (!EnsureSessionInterface())
	{
		return;
	}
	
	SessionSearch = MakeShared<FOnlineSessionSearch>();	
	
    SessionSearch->bIsLanQuery = true;
	SessionSearch->MaxSearchResults = 50;
	
	FindHandle = SessionInterface->AddOnFindSessionsCompleteDelegate_Handle(FOnFindSessionsCompleteDelegate::CreateUObject(this, &UTurretRunSessionSubsystem::OnFindComplete));
	UE_LOG(LogTemp, Warning,
		   TEXT("[SESSION] Searching LAN sessions..."));
	
	if (!SessionInterface->FindSessions(0,SessionSearch.ToSharedRef()))
	{
		SessionInterface->ClearOnFindSessionsCompleteDelegate_Handle(FindHandle);
		UE_LOG(LogTemp, Error,
		   TEXT("[SESSION] FindSessions request failed"));
	}
}

void UTurretRunSessionSubsystem::OnFindComplete(bool bSuccess)
{
	if (SessionInterface.IsValid())
	{
		SessionInterface->ClearOnFindSessionsCompleteDelegate_Handle(FindHandle);
	}
	
	if (!bSuccess || !SessionSearch.IsValid())
	{
		UE_LOG(LogTemp, Error,
			TEXT("[SESSION] LAN search failed"));
		return;
	}
	
	UE_LOG(LogTemp, Warning,
		TEXT("[SESSION] Found %d sessions"),
		SessionSearch->SearchResults.Num());
	
	for (const FOnlineSessionSearchResult& Result: SessionSearch->SearchResults)
	{
		FString Identifier;
		
		const bool bIsTurretRun = Result.Session.SessionSettings.Get(GameIdentifier, Identifier) && Identifier == TEXT("TurretRunLan");
		
		if (!bIsTurretRun || !Result.IsValid())
		{
			continue;
		}
		JoinHandle = SessionInterface->AddOnJoinSessionCompleteDelegate_Handle(FOnJoinSessionCompleteDelegate::CreateUObject(this, &UTurretRunSessionSubsystem::OnJoinComplete));
		UE_LOG(LogTemp, Warning,
		   TEXT("[SESSION] Joining TurretRun session..."));
		
		if (!SessionInterface->JoinSession(0,GameSessionName, Result))
		{
			SessionInterface->ClearOnJoinSessionCompleteDelegate_Handle(JoinHandle);
			UE_LOG(LogTemp, Error,
			   TEXT("[SESSION] JoinSession request failed"));
		}
		return;
	}
	UE_LOG(LogTemp, Warning,
		TEXT("[SESSION] No TurretRun LAN session found"));
}

void UTurretRunSessionSubsystem::OnJoinComplete(FName Name, EOnJoinSessionCompleteResult::Type Result)
{
	if (SessionInterface.IsValid())
	{
		SessionInterface->ClearOnJoinSessionCompleteDelegate_Handle(JoinHandle);
	}
	
	if (Result != EOnJoinSessionCompleteResult::Success)
	{
		UE_LOG(LogTemp, Error,
			TEXT("[SESSION] Joining failed"));
		return;
	}
	
	FString ConnectAddress;
	
	if (!SessionInterface.IsValid() || !SessionInterface -> GetResolvedConnectString(Name, ConnectAddress, FName(TEXT("GamePort"))))
	{
		UE_LOG(LogTemp, Error,
			TEXT("[SESSION] Could not resolve connection address"));
		return;
	}
	
	APlayerController* PlayerController = GetWorld() ? GetWorld()-> GetFirstPlayerController() : nullptr;
	
	if (!PlayerController)
	{
		return;
	}
	UE_LOG(LogTemp, Warning,
		TEXT("[SESSION] Client travelling to %s"),
		*ConnectAddress);
	
	PlayerController->ClientTravel(ConnectAddress, TRAVEL_Absolute);
}

void UTurretRunSessionSubsystem::Deinitialize()
{
	if (SessionInterface.IsValid())
	{
		if (CreateHandle.IsValid())
		{
			SessionInterface->ClearOnCreateSessionCompleteDelegate_Handle(CreateHandle);
		}
		
		if (FindHandle.IsValid())
		{
			SessionInterface->ClearOnFindSessionsCompleteDelegate_Handle(FindHandle);
		}
		if (JoinHandle.IsValid())
		{
			SessionInterface->ClearOnJoinSessionCompleteDelegate_Handle(JoinHandle);
		}
	}
	
	SessionSearch.Reset();
	SessionInterface.Reset();
	
	Super::Deinitialize();
}
