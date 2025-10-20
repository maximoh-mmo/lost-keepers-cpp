// //// Copyright 2025 Max Heinze. All Rights Reserved.//// This file is part of the Lost Keepers project.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Overlay.h"
#include "UI_Layer.generated.h"

/**
 * 
 */
UCLASS()
class LOSTKEEPERS_API UUI_Layer : public UUserWidget
{
	GENERATED_BODY()
	virtual TSharedRef<SWidget> RebuildWidget() override;
	public:
	void AddChild(UUserWidget* Content);
	void PopChild();
	void ClearLayer();
	UUI_Layer* ForceRebuildWidget();

private:
	UPROPERTY()
	TArray<UUserWidget*> ChildWidgets;
	UPROPERTY()
	UOverlay* Container;
};
