// Copyright Epic Games, Inc. All Rights Reserved.

#include "ClockSubsystem.h"

void UClockSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	CurrentGameHours = 8.f; // Start at 8:00 AM
}

void UClockSubsystem::Tick(float DeltaTime)
{
	if (CycleDurationSeconds > 0.f)
	{
		CurrentGameHours += (24.f / CycleDurationSeconds) * DeltaTime;
		if (CurrentGameHours >= 24.f)
			CurrentGameHours -= 24.f;
	}
}

FString UClockSubsystem::GetFormattedTime() const
{
	const int32 TotalMinutes = FMath::FloorToInt(CurrentGameHours * 60.f);
	const int32 Hour24 = (TotalMinutes / 60) % 24;
	const int32 Minute = TotalMinutes % 60;

	const bool bPM = Hour24 >= 12;
	int32 Hour12 = Hour24 % 12;
	if (Hour12 == 0) Hour12 = 12;

	return FString::Printf(TEXT("%d:%02d %s"), Hour12, Minute, bPM ? TEXT("PM") : TEXT("AM"));
}

bool UClockSubsystem::IsTimeBetween(float StartHour24, float EndHour24) const
{
	if (StartHour24 <= EndHour24)
		return CurrentGameHours >= StartHour24 && CurrentGameHours < EndHour24;

	// Wraps midnight (e.g. 22.0 to 2.0)
	return CurrentGameHours >= StartHour24 || CurrentGameHours < EndHour24;
}

void UClockSubsystem::SetCycleDuration(float Seconds)
{
	CycleDurationSeconds = FMath::Max(Seconds, 0.1f);
}
