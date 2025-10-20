// //// Copyright 2025 Max Heinze. All Rights Reserved.//// This file is part of the Lost Keepers project.

#include "UISubsystem.h"
#include "UI_Layout.h"
#include "Blueprint/UserWidget.h"


DEFINE_LOG_CATEGORY(LOG_UI);

void UUISubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
}

void UUISubsystem::Deinitialize()
{
	Super::Deinitialize();
}

void UUISubsystem::CreateBaseLayout()
{
	// Initialization logic including loading UI assets, setting up default widgets, etc.
	if (LayoutWidget != nullptr)
	{
		UE_LOG(LOG_UI, Warning, TEXT("Layout Widget Exists Already"));
		return;
	}
	if (UUI_Layout* Layout = CreateWidget<UUI_Layout>(GetWorld(), UUI_Layout::StaticClass(),"Base Layout"))
	{
		LayoutWidget = Layout;
		LayoutWidget->SetDisplayLabel("Base Layout");
		LayoutWidget->TryAddToViewport();
		UE_LOG(LOG_UI, Warning, TEXT("UISubsystem::Initialized"));
	}
	else
	{
		UE_LOG(LOG_UI, Warning, TEXT("Failed to create UUI_Layout widget!"));
	}
}


void UUISubsystem::RegisterLayer(FGameplayTag LayerTag, UUI_Layer* Layer)
{
	if (!LayoutWidget) return;
	LayoutWidget->RegisterLayer(LayerTag, Layer);
}

void UUISubsystem::UnregisterLayer(FGameplayTag LayerTag)
{
	if (!LayoutWidget) return;
	LayoutWidget->UnregisterLayer(LayerTag);
}

void UUISubsystem::PushToLayer(FGameplayTag LayerTag, UUserWidget* Widget)
{
	if (!LayoutWidget) return;
	if (!Widget)
	{
		UE_LOG(LOG_UI, Error, TEXT("UUISubsystem::PushToLayer, Widget not recieved"));
		return;
	}
	LayoutWidget->PushToLayer(LayerTag, Widget);
}

void UUISubsystem::PopFromLayer(FGameplayTag LayerTag)
{
	if (!LayoutWidget) return;
	LayoutWidget->PopFromLayer(LayerTag);
}

void UUISubsystem::ClearLayer(FGameplayTag LayerTag)
{
	if (!LayoutWidget) return;
	LayoutWidget->ClearLayer(LayerTag);
}

void UUISubsystem::ClearAllLayers()
{
	if (!LayoutWidget) return;
	LayoutWidget->ClearAllLayers();
}

void UUISubsystem::SetUIOwner(APlayerController* OwningController)
{
	if (!LayoutWidget)
	{
		UE_LOG(LOG_UI, Error, TEXT("Layout Widget not yet created"));
		return;
	}
	LayoutWidget->SetOwningController(OwningController);
	this->Owner = OwningController;
}
