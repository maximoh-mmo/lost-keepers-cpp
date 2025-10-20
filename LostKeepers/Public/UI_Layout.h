// //// Copyright 2025 Max Heinze. All Rights Reserved.//// This file is part of the Lost Keepers project.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "NativeGameplayTags.h"
#include "UI_Layer.h"
#include "Blueprint/UserWidget.h"
#include "UI_Layout.generated.h"

/**
 * 
 */

UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_UILayerGame)
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_UILayerGameMenu)
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_UILayerMenu)
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_UILayerConfirm)
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_UILayerDebug)
UCLASS()
class LOSTKEEPERS_API UUI_Layout : public UUserWidget
{
	GENERATED_BODY()
	
	virtual TSharedRef<SWidget> RebuildWidget() override;

	public:
	void TryAddToViewport();
	void SetOwningController(APlayerController* LocalPlayerController);
	void RegisterLayer(FGameplayTag LayerTag, UUI_Layer* Widget);
	void UnregisterLayer(FGameplayTag LayerTag);
	void PushToLayer(FGameplayTag LayerTag, UUserWidget* Content) const;
	void ClearLayer(FGameplayTag LayerTag);
	void ClearAllLayers();
	void PopFromLayer(FGameplayTag LayerTag);

private:
	UPROPERTY()
	TArray<FGameplayTag> LayerTags;
	UPROPERTY(EditAnywhere, Category = "UI", meta = (AllowPrivateAccess = true))
	TMap<FGameplayTag, UUI_Layer*> Layers;
};
