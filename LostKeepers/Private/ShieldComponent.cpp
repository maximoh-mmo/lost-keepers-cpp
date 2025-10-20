// //// Copyright 2025 Max Heinze. All Rights Reserved.//// This file is part of the Lost Keepers project.

#include "ShieldComponent.h"
#include "Components/SplineMeshComponent.h"
#include "Engine/DecalActor.h"
#include "Engine/SkeletalMeshSocket.h"
#include "GameFramework/Character.h"

UShieldComponent::UShieldComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UShieldComponent::StartAiming()
{
	AimingDecal->SetActorHiddenInGame(false);
	AimingDecal->SetActorLocation(GetOwner()->GetActorLocation() + GetOwner()->GetActorForwardVector()*100);
	MoveAim(FVector2D::ZeroVector);
}

void UShieldComponent::PickUpShield(AShield* ShieldInstance)
{
	Shield = ShieldInstance;
	bHasShield = true;
}

void UShieldComponent::BeginPlay()
{
	Super::BeginPlay();
	if (!AimingDecal)
	{
		AimingDecal = GetWorld()->SpawnActor<ADecalActor>(ADecalActor::StaticClass());
		AimingDecal->SetDecalMaterial(DecalMaterial);
		AimingDecal->SetActorHiddenInGame(true);
		AimingDecal->SetActorRelativeScale3D(FVector(.2,.2,.2));
	}
}
void UShieldComponent::Throw()
{
	if (TrajectoryPoints.Num() < 2 || !Shield) return;
	Shield->Throw(TrajectoryPoints, 2.f);		
}

void UShieldComponent::MoveAim(const FVector2D Input)
{
	const AActor* Owner = GetOwner();
	if (!Owner || !AimingDecal || !bHasShield) return;

	const FVector OwnerLocation = Owner->GetActorLocation();
	const FVector Forward = Owner->GetActorForwardVector();
	const FVector Right = Owner->GetActorRightVector();
	const FVector Direction = Right * Input.X + Forward * Input.Y;

	// Input provided position without modifications
	FVector RawPos = AimingDecal->GetActorLocation() + Direction * AimMoveSpeed * GetWorld()->GetDeltaSeconds();

	// Trace to ground if we contact ground then clamp to max range
	FHitResult Hit;
	if (GetWorld()->LineTraceSingleByChannel(Hit, RawPos + FVector::UpVector * 2000.f, RawPos - FVector::UpVector * 2000.f, ECC_Visibility))
	{
		RawPos = Hit.Location + FVector(0, 0, 2);

		// Clamp to max range
		const FVector Delta = RawPos - OwnerLocation;
		const float Dist = Delta.Size();

		// if over MaxRange then clamp movement otherwise use raw input position 
		FVector ClampedPos = Dist > MaxRange ? OwnerLocation + Delta * (MaxRange / Dist) : RawPos;
		
		AimingDecal->SetActorLocation(ClampedPos);
		UpdateTrajectory();
	}
}

void UShieldComponent::StopAiming()
{
	AimingDecal->SetActorHiddenInGame(true);
	ClearSplineMeshes();
}

void UShieldComponent::UpdateTrajectory()
{
	FVector Start;
	
	if (SocketName.IsNone())
	{
		Start = GetOwner()->GetActorLocation();
	}
	else
	{
		Start = Cast<ACharacter>(GetOwner())->GetMesh()->GetSocketLocation(SocketName);
	}
	
	FVector TargetLocation = AimingDecal->GetActorLocation();

	// Pick control point
	FVector Mid = (Start + TargetLocation) * 0.5f;
	float DistanceXY = FVector::Dist2D(Start, TargetLocation);
	float ArcHeight = DistanceXY * ArcHeightFactor; // tweakable factor
	Mid.Z = FMath::Max(Start.Z, TargetLocation.Z) + ArcHeight;
	
	TrajectoryPoints.Empty();
	for (int32 i = 0; i <= MaxSegments; i++)
	{
		float T = (float)i / MaxSegments;
		FVector Point = (1 - T)*(1 - T)*Start + 2*(1 - T)*T*Mid + T*T*TargetLocation;
		TrajectoryPoints.Add(Point);
	}
	ClearSplineMeshes();
	for (int32 i = 0; i < TrajectoryPoints.Num() - 1; i++)
	{
		FVector StartPos = TrajectoryPoints[i];
		FVector EndPos = TrajectoryPoints[i+1];
		FVector StartTangent = (EndPos - StartPos)/3.f; // or your tangent logic
		FVector EndTangent = StartTangent;

		USplineMeshComponent* Mesh = NewObject<USplineMeshComponent>(GetOwner());
		Mesh->SetStaticMesh(SplineMeshTemplate);
		Mesh->SetMaterial(0, SplineMaterial);
		Mesh->AttachToComponent(GetOwner()->GetRootComponent(), FAttachmentTransformRules::KeepWorldTransform);
		Mesh->RegisterComponent();
		Mesh->SetStartAndEnd(StartPos, StartTangent, EndPos, EndTangent);
		SplineMeshes.Add(Mesh);
	}
}

void UShieldComponent::ClearSplineMeshes()
{
	for (USplineMeshComponent* Mesh : SplineMeshes)
	{
		if (Mesh) Mesh->DestroyComponent();
	}
	SplineMeshes.Empty();
}