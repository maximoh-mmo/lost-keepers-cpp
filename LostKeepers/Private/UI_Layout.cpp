// //// Copyright 2025 Max Heinze. All Rights Reserved.//// This file is part of the Lost Keepers project.


#include "UI_Layout.h"

#include "K2Node_GetSubsystem.h"
#include "NativeGameplayTags.h"
#include "UISubsystem.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Overlay.h"
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_UILayerGame, "UI.Layer.Game", "UI Game layer (In game hud)")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_UILayerGameMenu, "UI.Layer.GameMenu", "UI Game Menu, In Game closeable Screens")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_UILayerMenu, "UI.Layer.Menu", "UI Menus, Start/Settings/etc")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_UILayerConfirm, "UI.Layer.Confirm", "UI Popups/Confirmations")
UE_DEFINE_GAMEPLAY_TAG_COMMENT(TAG_UILayerDebug, "UI.Layer.Debug", "UI Debugging Layer")

TSharedRef<SWidget> UUI_Layout::RebuildWidget()
{
	LayerTags = { TAG_UILayerMenu, TAG_UILayerConfirm, TAG_UILayerDebug,
			  TAG_UILayerGame, TAG_UILayerGameMenu };

	UCanvasPanel* RootWidget = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("Layout"));
	WidgetTree->RootWidget = RootWidget;

	for (auto Tag : LayerTags)
	{
		UUI_Layer* Layer = WidgetTree->ConstructWidget<UUI_Layer>(UUI_Layer::StaticClass(), Tag.GetTagLeafName());
		auto addedChild = RootWidget->AddChildToCanvas(Layer);
		addedChild->SetAnchors(FAnchors(0,0,1,1));
		addedChild->SetOffsets(FMargin(0));		
		Layers.Add(Tag, Layer);
	}

	return Super::RebuildWidget();
}

void UUI_Layout::TryAddToViewport()
{
	{
		if (UGameViewportClient* Viewport = GetWorld()->GetGameViewport())
		{
			this->AddToViewport();
			return;
		}
		GetWorld()->GetTimerManager().SetTimerForNextTick(this, &UUI_Layout::TryAddToViewport);
	}
}

void UUI_Layout::SetOwningController(APlayerController* LocalPlayerController)
{
	SetOwningPlayer(LocalPlayerController);
	UE_LOG(LOG_UI, Warning, TEXT("UUI_Layout::SetOwningPlayer"));
}

void UUI_Layout::RegisterLayer(FGameplayTag LayerTag, UUI_Layer* Widget = nullptr)
{
	if (!Widget)
	{
		Widget = WidgetTree->ConstructWidget<UUI_Layer>(UUI_Layer::StaticClass(), LayerTag.GetTagLeafName());
	}
	if (LayerTags.Contains(LayerTag))
	{
		UE_LOG(LOG_UI, Warning, TEXT("Attempted to register existing Layer"));
		return;
	}
	if (!Cast<UUI_Layer>(Widget)) UE_LOG(LOG_UI, Error, TEXT("NonStandard Layer added"));
	
	LayerTags.Add(LayerTag);
	UOverlay* Overlay = Cast<UOverlay>(WidgetTree->FindWidget("Overlay"));
	Overlay->AddChildToOverlay(Widget);
	Layers.Add(LayerTag, Widget);	
}

void UUI_Layout::UnregisterLayer(FGameplayTag LayerTag)
{
	if (!LayerTags.Contains(LayerTag)) return;
	auto toDestroy = Layers.FindAndRemoveChecked(LayerTag);
	toDestroy->RemoveFromParent();
	toDestroy->Destruct();
	toDestroy= nullptr;
}

void UUI_Layout::PushToLayer(FGameplayTag LayerTag, UUserWidget* Content) const
{
	if (!LayerTags.Contains(LayerTag))
	{
		UE_LOG(LOG_UI, Warning, TEXT("Layer Not Found: %s"), *LayerTag.GetTagName().ToString());
		return;
	}
	if (auto value = Layers.FindRef(LayerTag))
	{
		value->AddChild(Content);
	}
}

void UUI_Layout::ClearLayer(FGameplayTag LayerTag)
{
	if (!LayerTags.Contains(LayerTag))
	{
		UE_LOG(LOG_UI, Warning, TEXT("Layer Not Found: %s"), *LayerTag.GetTagName().ToString());
		return;
	}
	if (auto value = Layers.FindRef(LayerTag))
	{
		value->ClearLayer();
	}
}

void UUI_Layout::ClearAllLayers()
{
	for (auto layer : Layers)
	{
		ClearLayer(layer.Key);
	}
}

void UUI_Layout::PopFromLayer(FGameplayTag LayerTag)
{
	if (!LayerTags.Contains(LayerTag))
	{
		UE_LOG(LOG_UI, Warning, TEXT("Layer Not Found: %s"), *LayerTag.GetTagName().ToString());
		return;
	}
	if (auto value = Layers.FindRef(LayerTag))
	{
		value->PopChild();
		//value = value->ForceRebuildWidget();
	}
}
