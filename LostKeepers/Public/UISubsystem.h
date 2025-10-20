// //// Copyright 2025 Max Heinze. All Rights Reserved.//// This file is part of the Lost Keepers project.

#pragma once


#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "UI_Layout.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UISubsystem.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LOG_UI, Log, All)

class UUI_Layout;
/**
 *  UI Subsystem to allow ease of access to UI-related functionality
 *  throughout the game. This subsystem can be used to manage UI elements, handle input,
 *  and provide a centralized location for UI-related logic.
 *  It is designed to be used within the game instance, allowing it to persist
 *  across different levels and game states.
 */
UCLASS()
class LOSTKEEPERS_API UUISubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	// Begin Subsystem Interface
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	UFUNCTION(BlueprintCallable)
	void CreateBaseLayout();
	UFUNCTION(BlueprintCallable)
	void RegisterLayer(FGameplayTag LayerTag, UUI_Layer* Layer);
	UFUNCTION(BlueprintCallable)
	void UnregisterLayer(FGameplayTag LayerTag);
	UFUNCTION(BlueprintCallable)
	void PushToLayer(FGameplayTag LayerTag, UUserWidget* Widget);
	UFUNCTION(BlueprintCallable)
	void PopFromLayer(FGameplayTag LayerTag);
	UFUNCTION(BlueprintCallable)
	void ClearLayer(FGameplayTag LayerTag);
	UFUNCTION(BlueprintCallable)
	void ClearAllLayers();
	void RetrySetUIOwner();
	UFUNCTION(BlueprintCallable)
	void SetUIOwner(APlayerController* OwningController);
private:
	UPROPERTY()
	UUI_Layout* LayoutWidget;

	UPROPERTY()
	APlayerController* Owner;

	bool LayoutCreated = false;
};
