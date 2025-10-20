// //// Copyright 2025 Max Heinze. All Rights Reserved.//// This file is part of the Lost Keepers project.

#pragma once

#include "CoreMinimal.h"
#include "ShieldComponent.h"
#include "GameFramework/Character.h"
#include "LK_Character.generated.h"

UCLASS()
class LOSTKEEPERS_API ALK_Character : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ALK_Character();

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = Shield)
	UShieldComponent* Shield;
};
