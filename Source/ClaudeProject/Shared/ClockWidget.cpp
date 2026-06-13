// Copyright Epic Games, Inc. All Rights Reserved.

#include "ClockWidget.h"
#include "Components/TextBlock.h"
#include "ClockSubsystem.h"

void UClockWidget::NativeConstruct()
{
	Super::NativeConstruct();
	if (UGameInstance* GI = GetGameInstance())
		ClockSubsystem = GI->GetSubsystem<UClockSubsystem>();
}

void UClockWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (ClockSubsystem && ClockText)
		ClockText->SetText(FText::FromString(ClockSubsystem->GetFormattedTime()));
}
