// //// Copyright 2025 Max Heinze. All Rights Reserved.//// This file is part of the Lost Keepers project.


#include "LK_Character.h"


// Sets default values
ALK_Character::ALK_Character()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Shield = CreateDefaultSubobject<UShieldComponent>(TEXT("Shield"));
}

// Called when the game starts or when spawned
void ALK_Character::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void ALK_Character::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void ALK_Character::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

