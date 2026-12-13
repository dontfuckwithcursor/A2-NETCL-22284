// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "Engine/TimerHandle.h"
#include "UImGuiDebuggable.h"
#include "UObject/NoExportTypes.h"
#include "USandboxStatsStore.generated.h"


// shipping size 0x120
UCLASS(Blueprintable, BlueprintType)
class AAPROGRESSION_API USandboxStatsStore : public UWorldSubsystem, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_DELEGATE_OneParam(FStatEventDelegate, int32, Value);

	UFUNCTION(BlueprintCallable, Category="A2")
	int32 GetStatTotal(const FString& EventName); // thunk 0x144718970
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 GetStatTotalTimespan(const FString& EventName, const FTimespan& Timespan); // thunk 0x144718af0
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnEvent(int32 PlayerID, const FString& String, int32 I); // thunk 0x144718f50
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeStatInstant(const FString& EventName, FStatEventDelegate Event); // thunk 0x14471a400
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeStatTotal(const FString& EventName, FStatEventDelegate Event); // thunk 0x14471a5a0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeStatTotalTimespan(const FString& EventName, FStatEventDelegate Event, const FTimespan& Timespan); // thunk 0x14471a740

	virtual void OnWorldBeginPlay(UWorld& InWorld) override; // slot 91 0x14470da20
	virtual void Deinitialize() override;                    // slot 89 0x144708740

	// Non-reflected natives (helper #4, 2026-12-05).
	struct FStatSubscriptions // 0x30-byte map value (FindOrAdd 0x144702a30)
	{
		TArray<FStatEventDelegate> Instant;                           // +0x00
		TArray<FStatEventDelegate> Total;                             // +0x10
		TArray<TPair<FTimespan, FStatEventDelegate>> Timespan;        // +0x20
	};
	struct FStatTotal // 0x18 (RebuildSortedTotals 0x1447078f0: stride 0x18; EventID +0x00, Total +0x10)
	{
		FString EventID;
		int32 Total = 0;
	};

	void RecordEvent(const FString& EventID, int32 Count);   // 0x14470b0c0
	/** 0x14470b030 (caller AVRPawn::SetQuestCompletedFromLocalClient 0x1455abae0): parses QuestID as an FGuid and, on success, sends
	 *  Server_SetProgress(Guid, 0xFF) through the world's UClientProgression PlayerQuestComponent (+0x3F0). */
	void SetQuestCompleted(const FString& QuestID);
	void NotifySubscribers(FString EventID, int32 Count);    // 0x14470b260
	void RebuildSortedTotals();                              // 0x1447078f0
	FSandboxStatsStorage LoadStats() const;                  // 0x14470ae80
	void SaveStats();                                        // 0x144711460 (also the 10 s looping timer callback)
	FSandboxStatsStorage BuildStorage() const;               // 0x144709ac0

	// Layout (nfix #1): UWorldSubsystem 0x30 + IImGuiDebuggable base +0x30..+0x4F (its +0x08 FImGuiDebuggableRegistration and +0x18
	// path conversion are built by the inlined interface ctor in ctor 0x1447034e0; see UImGuiDebuggable.h).
	FTimerHandle SaveTimerHandle;                            // shipping +0x50
	TMap<FString, FStatSubscriptions> Subscriptions;         // shipping +0x58
	TArray<FStatEvent> Events;                               // shipping +0xA8
	TMap<FString, int32> Totals;                             // shipping +0xB8
	bool bKeepSortedTotals = false;                          // shipping +0x108 (writer not identified)
	TArray<FStatTotal> SortedTotals;                         // shipping +0x110
};
