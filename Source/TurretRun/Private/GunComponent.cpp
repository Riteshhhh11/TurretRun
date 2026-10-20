// Fill out your copyright notice in the Description page of Project Settings.


#include "GunComponent.h"
#include "WeaponDataAsset.h"
#include "Net/UnrealNetwork.h"
#include "Engine/World.h"

// Sets default values for this component's properties
UGunComponent::UGunComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicatedByDefault(true);
}


// Called when the game starts
void UGunComponent::BeginPlay()
{
	Super::BeginPlay();

	if (GetOwner() || GetOwner()->HasAuthority() && WeaponData)
	{
		CurrentAmmo = WeaponData->MagazineSize;
	}	
}

void UGunComponent::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UGunComponent, CurrentAmmo);
	DOREPLIFETIME(UGunComponent, NextFireServerTime);
}

bool UGunComponent::TryConsumeShot()
{
	if (!GetOwner() || GetOwner()->HasAuthority() || !WeaponData || !GetWorld())
	{
		return false;
	}
	const float Now = GetWorld()->GetTimeSeconds();
	if (Now < NextFireServerTime || CurrentAmmo == 0)
	{
		return false;
	}
	NextFireServerTime = Now + FMath::Max(WeaponData->FireInterval, 0.01f);
	
	if (CurrentAmmo > 0)
	{
		--CurrentAmmo;
	}
	return true;
}

// Called every frame
void UGunComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

