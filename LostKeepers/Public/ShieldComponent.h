// //// Copyright 2025 Max Heinze. All Rights Reserved.//// This file is part of the Lost Keepers project.

#pragma once

#include "CoreMinimal.h"
#include "Shield.h"
#include "Components/SceneComponent.h"
#include "ShieldComponent.generated.h"

class ADecalActor;
class USplineComponent;
class USplineMeshComponent;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LOSTKEEPERS_API UShieldComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UShieldComponent();

	void StartAiming();
	void MoveAim(FVector2D Input);
	void StopAiming();
	void Throw();
	bool HasShield() const { return bHasShield; }
	void HasShield(const bool Value) { bHasShield = Value; }
	void PickUpShield(AShield* ShieldInstance);
	
protected:
	virtual void BeginPlay() override;

	UPROPERTY()
	ADecalActor* AimingDecal = nullptr;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInterface* DecalMaterial;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AimMoveSpeed = 2000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ArcHeightFactor = 0.3f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName SocketName;

	void UpdateTrajectory();

	UPROPERTY()
	TArray<USplineMeshComponent*> SplineMeshes;
	
	UPROPERTY()	
	TArray<FVector> TrajectoryPoints;
	
	UPROPERTY(EditDefaultsOnly)
	UStaticMesh* SplineMeshTemplate;
	
	UPROPERTY(EditDefaultsOnly)
	UMaterialInterface* SplineMaterial;

	UPROPERTY(EditDefaultsOnly)
	float LaunchSpeed = 2000.f;

	UPROPERTY(EditDefaultsOnly)
	int32 MaxSegments = 10;

	UPROPERTY(EditDefaultsOnly)
	float MaxRange = 300.f;

	UPROPERTY()
	AShield* Shield;
	bool bHasShield;
	void ClearSplineMeshes();
};
