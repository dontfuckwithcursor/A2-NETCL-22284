// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "Engine/TimerHandle.h"
#include "UExclusionVolumeManagerComponent.generated.h"

class AA2ExclusionVolume;
class ULevel;

// shipping size 0x158
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UExclusionVolumeManagerComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWorldReady);
	UPROPERTY()
	FOnWorldReady OnWorldReady; // 0x00A8
	// CL 31419 layout (ctor 0x14542f820, TickComponent 0x145458c60, ProcessLevel 0x14544a760, EndPlay 0x14543ddf0).
	// shipping +0xB8: "inclusion/exclusion system disabled" (set by EnableInclusionExclusionSystem(false), cleared by (true));
	// while set, volume overlap events are ignored and inclusion volumes always enter. (formerly bFlagC0).
	bool bInclusionExclusionSystemDisabled = false;
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bIsWorldReady = false; // 0x00B9 (CL 31419: also the native world-ready flag, formerly bWorldReady +0xC1)
	TArray<TObjectPtr<AA2ExclusionVolume>> ExclusionVolumes; // shipping +0xC0
	TArray<TObjectPtr<AA2ExclusionVolume>> InclusionVolumes; // shipping +0xD0
	uint16 UnknownE0 = 0;             // shipping +0xE0 (zeroed by the ctor, no reader found)
	int32 ReadyCheckFrameCounter = 0; // shipping +0xE4 (the world-ready check runs every 360th tick)
	int32 MaxActorsPerTick = 50;      // shipping +0xE8 (ctor and BeginPlay store 50)
	int32 ActorsProcessedThisTick = 0; // shipping +0xEC
	uint16 LevelProcessCounter = 0;   // shipping +0xF0 (incremented per ProcessLevel call, never read)
	int32 CurrentActorIndex = 0;      // shipping +0xF4 (resume index into LastLevelProcessed->Actors)
	UPROPERTY()
	TObjectPtr<ULevel> LastLevelProcessed; // 0x00F8
	bool bLastLevelIncluding = false; // shipping +0x100
	FTimerHandle UnknownTimerHandle;  // shipping +0x108 (cleared in EndPlay; no setter found)
	UPROPERTY()
	TArray<TObjectPtr<ULevel>> LevelAssetsLeftToExclude; // 0x0110
	UPROPERTY()
	TArray<TObjectPtr<ULevel>> LevelAssetsLeftToInclude; // 0x0120
	UPROPERTY()
	TArray<TObjectPtr<ULevel>> LevelAssetsOnExclusionList; // 0x0130
	UPROPERTY()
	TArray<TObjectPtr<ULevel>> LevelAssetsThatExistOnInclusionVolumes; // 0x0140
	UPROPERTY()
	bool bShouldBeIncludingLevels = false; // 0x0150

	UExclusionVolumeManagerComponent(); // 0x14542f820

	virtual void BeginPlay() override; // slot 118, 0x1454375f0
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 119, 0x14543ddf0
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x145458c60

	/** 0x1453e7db0[22284] (name from its log line). false: every exclusion volume is exited, every inclusion volume entered, the vista
	 *  levels hidden, and bInclusionExclusionSystemDisabled set; true: bInclusionExclusionSystemDisabled cleared, volumes re-evaluated against the local pawn. Called by 0x1454c6750[22284]. */
	void EnableInclusionExclusionSystem(bool bEnable);
	/** 0x14544a760: shows (bInclude) / hides the static meshes of up to MaxActorsPerTick actors of Level, resumable. */
	void ProcessLevel(ULevel* Level, bool bInclude);
	/** 0x1453ee9b0[22284]: ProcessLevel over a copy of a level list until the per-tick budget is used up. */
	void ProcessLevelList(TArray<ULevel*> Levels, bool bInclude);
	/** 0x145452820: ProcessLevel on every loaded TKB_/CLB_/PKR_Vista streaming level. */
	void ProcessVistaLevels(bool bInclude);
	/** 0x1453f5990[22284]: like ProcessVistaLevels but sorted by distance to Location, skipping the closest one. */
	void ProcessVistaLevelsExceptClosest(bool bInclude, FVector Location);
};
