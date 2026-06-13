// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ClockWidget.generated.h"

class UTextBlock;
class UClockSubsystem;

/**
 * HUD widget that displays the current in-game time from UClockSubsystem.
 *
 * To use:
 *   1. Create a Widget Blueprint subclassing this class.
 *   2. Add a TextBlock named exactly "ClockText" — set its font to your digital/green style.
 *   3. Add the widget to your HUD and anchor it to the upper-right corner.
 */
UCLASS(abstract)
class CLAUDEPROJECT_API UClockWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	// Must be named "ClockText" in the Widget Blueprint designer.
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ClockText;

	UPROPERTY()
	TObjectPtr<UClockSubsystem> ClockSubsystem;
};
