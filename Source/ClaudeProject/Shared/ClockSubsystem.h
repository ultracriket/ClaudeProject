// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Tickable.h"
#include "ClockSubsystem.generated.h"

/**
 * Tracks in-game time and exposes it to Blueprints.
 * One full 24-hour cycle takes CycleDurationSeconds real-world seconds (default: 60).
 */
UCLASS()
class CLAUDEPROJECT_API UClockSubsystem : public UGameInstanceSubsystem, public FTickableGameObject
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	// FTickableGameObject interface
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override { RETURN_QUICK_DECLARE_CYCLE_STAT(UClockSubsystem, STATGROUP_Tickables); }
	virtual bool IsTickable() const override { return !IsTemplate(); }

	/** How many real-world seconds a full 24-hour in-game cycle takes. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Clock")
	float CycleDurationSeconds = 60.f;

	/** Current in-game time in hours (0.0–24.0). Read-only from Blueprints; use SetCycleDuration to adjust speed. */
	UPROPERTY(BlueprintReadOnly, Category="Clock")
	float CurrentGameHours = 8.f;

	/** Returns a formatted 12-hour time string, e.g. "3:45 PM". */
	UFUNCTION(BlueprintCallable, Category="Clock")
	FString GetFormattedTime() const;

	/**
	 * Returns true if the current in-game time falls between StartHour24 and EndHour24.
	 * Use 24-hour values: 0.0 = midnight, 14.0 = 2:00 PM, 23.5 = 11:30 PM.
	 * Handles midnight wrap-around (e.g. StartHour=22, EndHour=2).
	 */
	UFUNCTION(BlueprintCallable, Category="Clock")
	bool IsTimeBetween(float StartHour24, float EndHour24) const;

	/** Changes how many real-world seconds one full 24-hour cycle takes. */
	UFUNCTION(BlueprintCallable, Category="Clock")
	void SetCycleDuration(float Seconds);
};
