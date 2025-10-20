// //// Copyright 2025 Max Heinze. All Rights Reserved.//// This file is part of the Lost Keepers project.


#include "Shield.h"


// Sets default values
AShield::AShield()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AShield::BeginPlay()
{
	Super::BeginPlay();
	SetActorTickEnabled(false);
}

// Called every frame
void AShield::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (TrajectoryPoints.Num() < 2) return;

	ElapsedTime += DeltaTime;
	float T = FMath::Clamp(ElapsedTime / TotalDuration, 0.f, 1.f);

	int32 Segments = TrajectoryPoints.Num() - 1;
	float SegT = T * Segments;
	int32 Index = FMath::FloorToInt32(SegT);
	float LocalT = SegT - Index;

	if (Index < Segments)
	{
		FVector Pos = FMath::Lerp(TrajectoryPoints[Index], TrajectoryPoints[Index + 1], LocalT);
		SetActorLocation(Pos);
	}
	if (T>=1.f)
	{
		SetActorTickEnabled(false);
		OnShieldLanded.Broadcast();
	}
		
}

void AShield::Throw(const TArray<FVector>& Path, float Duration)
{
	TrajectoryPoints = Path;
	TotalDuration = Duration;
	ElapsedTime = 0.f;
}

