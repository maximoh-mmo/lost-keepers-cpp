// //// Copyright 2025 Max Heinze. All Rights Reserved.//// This file is part of the Lost Keepers project.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Shield.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnShieldLanded);
UCLASS()
class LOSTKEEPERS_API AShield : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AShield();

	virtual void Tick(float DeltaTime) override;

	void Throw(const TArray<FVector>& Path, float Duration);

	UPROPERTY(BlueprintAssignable, Category = "Shield")
	FOnShieldLanded OnShieldLanded;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	float ElapsedTime;
	float TotalDuration;
	TArray<FVector> TrajectoryPoints;
};
