// Fill out your copyright notice in the Description page of Project Settings.

#include "LK_PlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "InputActionMapping.h"
#include "InputMappingContext.h"
#include "LK_Character.h"
#include "ShieldComponent.h"
#include "UISubsystem.h"
#include "Components/Widget.h"

void ALK_PlayerController::SetInputMappingContext(TSoftObjectPtr<UInputMappingContext>::ElementType* InputMappingContext,
                                                  int Priority)
{
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = GetLocalPlayer()->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
	{
		if (InputMappingContext)
		{
			Subsystem->AddMappingContext(InputMappingContext, Priority);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("LoadSynchronous is null!"));
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("EnhancedInputLocalPlayerSubsystem is not available!"));
	}
}

void ALK_PlayerController::BeginPlay()
{
	Super::BeginPlay();
	if (GameInputMappingContext.IsValid())
	{
		SetInputMappingContext(GameInputMappingContext.LoadSynchronous(),0);
	}
}

void ALK_PlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	PossessedPawn = InPawn;
	if (auto AsCharacter = Cast<ALK_Character>(InPawn))
	{
		if (auto shield = AsCharacter->GetComponentByClass<UShieldComponent>())
		{
			Shield = shield;
		}
	}
	SetupPlayerInGameInput();
}

void ALK_PlayerController::StartAiming(const FInputActionValue& Value)
{
	if (!Shield) return;
	bIsAiming = true;
	Shield->StartAiming();	
}

void ALK_PlayerController::Throw(const FInputActionValue& Value)
{
	if (!bIsAiming || !Shield) return;
	Shield->Throw();
	bIsAiming = false;
}

void ALK_PlayerController::StopAiming(const FInputActionValue& Value)
{
	bIsAiming = false;
	Shield->StopAiming();
}

void ALK_PlayerController::Move(const FInputActionValue& Value)
{
	if (!PossessedPawn) return;
	auto move = Value.Get<FVector2D>();
	if (bIsAiming && Shield)
	{
		Shield->MoveAim(Value.Get<FVector2D>());
		return;
	}
	auto fwd = PossessedPawn->GetActorForwardVector();
	auto right = PossessedPawn->GetActorRightVector();
	auto rotation = PossessedPawn->GetControlRotation();
	right.Z = rotation.Yaw;
	fwd.Z = rotation.Yaw;
	PossessedPawn->AddMovementInput(right, move.X);
	PossessedPawn->AddMovementInput(fwd, move.Y);
}

void ALK_PlayerController::Look(const FInputActionValue& Value)
{
	if (!PossessedPawn) return;
	auto look = Value.Get<FVector2D>();
	PossessedPawn->AddControllerPitchInput(look.Y);
	PossessedPawn->AddControllerYawInput(look.X);
}

void ALK_PlayerController::LookGamepad(const FInputActionValue& Value)
{
	if (!PossessedPawn) return;
	auto dt = GetWorld()->GetDeltaSeconds();
	auto look = Value.Get<FVector2D>();
	PossessedPawn->AddControllerPitchInput(look.Y * GamepadLookSensitivity.Y * dt);
	PossessedPawn->AddControllerYawInput(look.X * GamepadLookSensitivity.X * dt);
}

void ALK_PlayerController::StopJumping()
{
	if (!PossessedPawn || bIsAiming) return;
	ACharacter* CachedCharacter = Cast<ACharacter>(PossessedPawn);
	if (!CachedCharacter) return;
	CachedCharacter->StopJumping();
}

void ALK_PlayerController::Jump()
{
	if (!PossessedPawn || bIsAiming) return;
	ACharacter* CachedCharacter = Cast<ACharacter>(PossessedPawn);
	if (!CachedCharacter) return;
	CachedCharacter->Jump();
}

void ALK_PlayerController::ChangeCharacter_Implementation(const FInputActionValue& Value)
{
	UE_LOG(LogController, Warning, TEXT("ChangedCharacter from %s to %s"),
	       *EnumToString(Anya),
	       *EnumToString(Kaelan));
}

void ALK_PlayerController::Interact_Implementation(const FInputActionValue& Value)
{
}

void ALK_PlayerController::FocusUI(UWidget* FocusTarget, bool bShowCursor, bool PauseGame, bool UIOnly)
{
	SetPause(PauseGame);
	if (UIInputMappingContext.IsValid())
	{
		SetInputMappingContext(UIInputMappingContext.LoadSynchronous(), 0);
		SetupPlayerUIInput();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("UIInputMappingContext is not valid!"));
	}	
	SetShowMouseCursor(bShowCursor);

	if (UIOnly)
	{
		FInputModeUIOnly InputMode;
		if (FocusTarget)
		{
			InputMode.SetWidgetToFocus(FocusTarget->TakeWidget());
			SetInputMode(InputMode);
			UE_LOG(LOG_UI, Warning, TEXT("Controller focus set to Widget: %s"), *FocusTarget->GetName())
		}
		else
		{
			SetInputMode(FInputModeUIOnly());
		}
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	}
	else
	{
		FInputModeGameAndUI InputMode;
		if (FocusTarget)
		{
			InputMode.SetWidgetToFocus(FocusTarget->TakeWidget());
			SetInputMode(InputMode);
		}
		else
		{
			SetInputMode(FInputModeGameAndUI());
		}
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	}
}

void ALK_PlayerController::FocusGame()
{
	SetPause(false);
	SetShowMouseCursor(false);
	if (GameInputMappingContext.IsValid())
	{
		SetInputMappingContext(GameInputMappingContext.LoadSynchronous(), 0);
		SetupPlayerInGameInput();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("GameInputMappingContext is not valid!"));
	}
	FInputModeGameOnly InputMode;
	SetInputMode(InputMode);
}

void ALK_PlayerController::SetupPlayerInGameInput()
{
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());

	Subsystem->ClearAllMappings();
	Subsystem->AddMappingContext(GameInputMappingContext.LoadSynchronous(), 0);

	if (UEnhancedInputComponent* EnhancedInputComponent =  Cast<UEnhancedInputComponent>(InputComponent))
	{
		if (!GameActionMapping) return;
		EnhancedInputComponent->BindAction(GameActionMapping->MoveAction, ETriggerEvent::Triggered, this, &ALK_PlayerController::Move);
		EnhancedInputComponent->BindAction(GameActionMapping->LookAction, ETriggerEvent::Triggered, this, &ALK_PlayerController::Look);
		EnhancedInputComponent->BindAction(GameActionMapping->LookGamepadAction, ETriggerEvent::Triggered, this, &ALK_PlayerController::LookGamepad);
		EnhancedInputComponent->BindAction(GameActionMapping->InteractAction, ETriggerEvent::Triggered, this, &ALK_PlayerController::Interact);
		EnhancedInputComponent->BindAction(GameActionMapping->ChangeCharacterAction, ETriggerEvent::Triggered, this, &ALK_PlayerController::ChangeCharacter);
		EnhancedInputComponent->BindAction(GameActionMapping->AimAction, ETriggerEvent::Started, this, &ALK_PlayerController::StartAiming);
		EnhancedInputComponent->BindAction(GameActionMapping->AimAction, ETriggerEvent::Canceled, this, &ALK_PlayerController::StopAiming);
		EnhancedInputComponent->BindAction(GameActionMapping->AimAction, ETriggerEvent::Completed, this, &ALK_PlayerController::StopAiming);
		EnhancedInputComponent->BindAction(GameActionMapping->ThrowAction, ETriggerEvent::Triggered, this, &ALK_PlayerController::Throw);
		EnhancedInputComponent->BindAction(GameActionMapping->JumpAction, ETriggerEvent::Started, this, &ALK_PlayerController::Jump);
		EnhancedInputComponent->BindAction(GameActionMapping->JumpAction, ETriggerEvent::Completed, this, &ALK_PlayerController::StopJumping);
	}
}

void ALK_PlayerController::SetupPlayerUIInput()
{
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());

	Subsystem->ClearAllMappings();
	Subsystem->AddMappingContext(UIInputMappingContext.LoadSynchronous(), 0);

	if (UEnhancedInputComponent* EnhancedInputComponent =  Cast<UEnhancedInputComponent>(InputComponent))
	{
		if (!UIActionMapping) return;
		EnhancedInputComponent->BindAction(UIActionMapping->MoveAction, ETriggerEvent::Triggered, this, &ALK_PlayerController::Move);
		EnhancedInputComponent->BindAction(UIActionMapping->LookAction, ETriggerEvent::Triggered, this, &ALK_PlayerController::Look);
		EnhancedInputComponent->BindAction(UIActionMapping->LookGamepadAction, ETriggerEvent::Triggered, this, &ALK_PlayerController::LookGamepad);
		EnhancedInputComponent->BindAction(UIActionMapping->InteractAction, ETriggerEvent::Triggered, this, &ALK_PlayerController::Interact);
		EnhancedInputComponent->BindAction(UIActionMapping->ChangeCharacterAction, ETriggerEvent::Triggered, this, &ALK_PlayerController::ChangeCharacter);
	}
}