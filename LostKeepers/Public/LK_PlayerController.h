// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Enums.h"
#include "InputMappingContext.h"
#include "Engine/DecalActor.h"
#include "LK_PlayerController.generated.h"


class UWidget;
class UUserWidget;
/**
 * 
 */
UCLASS()
class LOSTKEEPERS_API ALK_PlayerController : public APlayerController
{
	GENERATED_BODY()

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = Input)
	class UInputActionMapping* GameActionMapping;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = Input)
	UInputActionMapping* UIActionMapping;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = Input)
	TSoftObjectPtr<UInputMappingContext> UIInputMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = Input)
	TSoftObjectPtr<UInputMappingContext> GameInputMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = Movement)
	FVector2D GamepadLookSensitivity = FVector2D(1.0f,1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Throwing)
	float AimMoveSpeed = 1.0f;

	void SetInputMappingContext(TSoftObjectPtr<UInputMappingContext>::ElementType* InputMappingContext, int Priority);

	UFUNCTION(BlueprintCallable)
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable)
	virtual void OnPossess(APawn* InPawn) override;
	
	UFUNCTION(BlueprintCallable, Category = Input)
	void FocusUI(UWidget* FocusTarget, bool bShowCursor, bool PauseGame = false, bool UIOnly = true);
	UFUNCTION(BlueprintCallable, Category = Input)
	void FocusGame();
	
	void SetupPlayerInGameInput();
	void SetupPlayerUIInput();

protected:
	EEquippedCharacter CurrentCharacter = Anya;
	// InputActions
	void StartAiming(const FInputActionValue& Value);
	void Throw(const FInputActionValue& Value);
	void StopAiming(const FInputActionValue& Value);
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void LookGamepad(const FInputActionValue& Value);
	void Jump();
	void StopJumping();
	
	UFUNCTION(BlueprintNativeEvent)
	void ChangeCharacter(const FInputActionValue& Value);
	UFUNCTION(BlueprintNativeEvent)
	void Interact(const FInputActionValue& Value);

	UPROPERTY()
	APawn* PossessedPawn = nullptr;
	bool bIsAiming = false;
	
	UPROPERTY()
	class UShieldComponent* Shield = nullptr;
};