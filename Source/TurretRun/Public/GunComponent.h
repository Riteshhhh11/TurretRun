// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GunComponent.generated.h"


UCLASS( ClassGroup=(Weapons), meta=(BlueprintSpawnableComponent) )
class TURRETRUN_API UGunComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UGunComponent();
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Weapon")
	class UWeaponDataAsset* WeaponData;
	
	UPROPERTY(Replicated, VisibleInstanceOnly,BlueprintReadOnly, Category="Weapon")
	int32 CurrentAmmo = -1;

	UPROPERTY(Replicated, VisibleInstanceOnly,BlueprintReadOnly, Category="Weapon")
	float NextFireServerTime = 0.0f;
	
	bool TryConsumeShot();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;


protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
