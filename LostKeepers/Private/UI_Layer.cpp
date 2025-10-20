// //// Copyright 2025 Max Heinze. All Rights Reserved.//// This file is part of the Lost Keepers project.


#include "UI_Layer.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"

void UUI_Layer::AddChild(UUserWidget* Content)
{
	if (!Container)
	{
		UE_LOG(LogTemp, Error, TEXT("UUI_Layer::AddChild - Container is null"));
		return;
	}

	if (UOverlaySlot* addedChild = Container->AddChildToOverlay(Content))
	{
		addedChild->SetHorizontalAlignment(HAlign_Fill);
		addedChild->SetVerticalAlignment(VAlign_Fill);
		ChildWidgets.Add(Content);
	}
}

void UUI_Layer::PopChild()
{
	if (ChildWidgets.IsEmpty())
	{
		UE_LOG(LogTemp, Error, TEXT("No child to pop"))
		return;
	}
	UUserWidget* ChildWidget = ChildWidgets.Pop();
	Container->RemoveChild(ChildWidget);
	ChildWidget->RemoveFromParent();
	ChildWidget = nullptr;
	UE_LOG(LogTemp, Warning, TEXT("Popped Child, Queue Length: %d"), ChildWidgets.Num())
}
TSharedRef<SWidget> UUI_Layer::RebuildWidget()
{
	UOverlay* RootWidget = Cast<UOverlay>(GetRootWidget());
	if (!RootWidget)
	{
		RootWidget = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass(), "Layer");
	}
	WidgetTree->RootWidget = RootWidget;
	Container = RootWidget;

	if (!ChildWidgets.IsEmpty())
	{
		for (int i =0; i < ChildWidgets.Num() ;++i)
		{
			auto child = ChildWidgets[i];
			UOverlaySlot* addedChild = Container->AddChildToOverlay(child);
			addedChild->SetHorizontalAlignment(HAlign_Fill);
			addedChild->SetVerticalAlignment(VAlign_Fill);
		}
	}
	return Super::RebuildWidget();
}

void UUI_Layer::ClearLayer()
{
	while (!ChildWidgets.IsEmpty())
	{
		PopChild();
	}
}

UUI_Layer* UUI_Layer::ForceRebuildWidget()
{
	RebuildWidget();
	return this;
}
