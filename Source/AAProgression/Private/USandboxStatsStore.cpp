// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14470da20): owned function CHANGED since CL 22284 (0x14468d1b0); re-reconstruct from the 31419 binary
// NOTE: Done: all 6 UFUNCTIONs, OnWorldBeginPlay (0x14470da20), Deinitialize (0x144708740), RecordEvent (0x14470b0c0), SaveStats (0x144711460),
// NOTE:   LoadStats (0x14470ae80), NotifySubscribers (0x14470b260), RebuildSortedTotals (0x1447078f0), BuildStorage (0x144709ac0).
// NOTE: Layout: +0x50 SaveTimerHandle, +0x58 Subscriptions (TMap<FString, 0x30-byte {Instant, Total, Timespan}>), +0xA8 Events (TArray<FStatEvent>),
// NOTE:   +0xB8 Totals (TMap<FString,int32>), +0x108 bKeepSortedTotals, +0x110 SortedTotals. The IImGuiDebuggable base (+0x30..+0x4F) is modelled in UImGuiDebuggable.h.
// NOTE: The three Subscribe* thunks share the FindOrAdd helper 0x144702a30 (IDA misnames it SubscribeStatInstant) and append to one of the 3 arrays.
// NOTE: SortedTotals is sorted by Total, highest first (0x1447036b0). Uncertain: bKeepSortedTotals writer not identified.
#include "USandboxStatsStore.h"
#include "USandboxStatsSaveGame.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "HAL/PlatformProcess.h"
#include "UObject/Package.h"
#include "UClientProgression.h"
#include "UA2PlayerQuestComponent.h"

namespace
{
	// Inlined in LoadStats and SaveStats.
	FString GetSandboxStatsSlotName()
	{
		return FString(FPlatformProcess::UserName(true)) + FString(TEXT("_SandboxStats")); // 0x141173d30 = UserName (GetUserNameW + iswalnum)
	}
}

// native thunk 0x144718970 (body inlined; the same code is 0x14470acc0)
int32 USandboxStatsStore::GetStatTotal(const FString& EventName)
{
	if (Totals.Contains(EventName))
	{
		return Totals[EventName];
	}
	return 0;
}

// native thunk 0x144718af0, impl 0x14470ad90
int32 USandboxStatsStore::GetStatTotalTimespan(const FString& EventName, const FTimespan& Timespan)
{
	int32 Total = 0;
	const FDateTime Since = FDateTime::UtcNow() - Timespan; // 0x141105e50
	for (int32 Index = Events.Num() - 1; Index >= 0; --Index)
	{
		const FStatEvent& Event = Events[Index];
		if (Event.Timestamp < Since)
		{
			break;
		}
		if (Event.EventID == EventName)
		{
			Total += Event.Number;
		}
	}
	return Total;
}

// native thunk 0x144718f50
void USandboxStatsStore::OnEvent(int32 PlayerID, const FString& String, int32 I)
{
	if (PlayerID == -1)
	{
		RecordEvent(String, I);
	}
}

// native thunk 0x14471a400 (FindOrAdd 0x144702a30)
void USandboxStatsStore::SubscribeStatInstant(const FString& EventName, FStatEventDelegate Event)
{
	Subscriptions.FindOrAdd(EventName).Instant.Add(Event);
}

// native thunk 0x14471a5a0
void USandboxStatsStore::SubscribeStatTotal(const FString& EventName, FStatEventDelegate Event)
{
	Subscriptions.FindOrAdd(EventName).Total.Add(Event);
}

// native thunk 0x14471a740
void USandboxStatsStore::SubscribeStatTotalTimespan(const FString& EventName, FStatEventDelegate Event, const FTimespan& Timespan)
{
	Subscriptions.FindOrAdd(EventName).Timespan.Add(TPair<FTimespan, FStatEventDelegate>(Timespan, Event));
}

// slot 91 0x14470da20
void USandboxStatsStore::OnWorldBeginPlay(UWorld& InWorld)
{
	GetWorld(); // shipping calls 0x143f71200 and discards the result
	Events.Empty();

	const FSandboxStatsStorage Storage = LoadStats(); // 0x14470ae80
	for (const FSandboxStatsStorage_Entry& Entry : Storage.Entries)
	{
		if (const FString* EventName = Storage.EventsLookupTable.Find(Entry.EventID))
		{
			FStatEvent& Event = Events.AddDefaulted_GetRef();
			Event.Timestamp = Entry.DateTime;
			Event.EventID = *EventName;
			Event.Number = Entry.Value;
			Totals.FindOrAdd(*EventName) += Entry.Value;
		}
	}

	GetWorld()->GetTimerManager().SetTimer(SaveTimerHandle, this, &USandboxStatsStore::SaveStats, 10.0f, true, -1.0f); // 0x143fb9430
}

// slot 89 0x144708740
void USandboxStatsStore::Deinitialize()
{
	GetWorld()->GetTimerManager().ClearTimer(SaveTimerHandle); // inline: FindTimer 0x143fada60, InternalClearTimer 0x143fb8fa0, Invalidate
}

// 0x14470b030
void USandboxStatsStore::SetQuestCompleted(const FString& QuestID)
{
	FGuid Guid;
	if (!FGuid::Parse(QuestID, Guid)) // 0x1410fbde0
	{
		return;
	}
	UWorld* World = Cast<UWorld>(GetOuter()); // 0x143f71200 (outer +0x20 checked against UWorld)
	UClientProgression* Progression = World != nullptr ? World->GetSubsystem<UClientProgression>() : nullptr; // 0x144702b00
	if (Progression != nullptr && Progression->PlayerQuestComponent != nullptr) // +0x3F0
	{
		Progression->PlayerQuestComponent->Server_SetProgress(Guid, 0xFF); // ProcessEvent NAME_Server_SetProgress, progress byte -1
	}
}

// 0x14470b0c0
void USandboxStatsStore::RecordEvent(const FString& EventID, int32 Count)
{
	FStatEvent& Event = Events.AddDefaulted_GetRef();
	Event.Timestamp = FDateTime::UtcNow();
	Event.EventID = EventID;
	Event.Number = Count;

	Totals.FindOrAdd(EventID) += Count;
	if (bKeepSortedTotals)
	{
		RebuildSortedTotals(); // 0x1447078f0
	}
	NotifySubscribers(EventID, Count); // 0x14470b260
}

// 0x14470b260
void USandboxStatsStore::NotifySubscribers(FString EventID, int32 Count)
{
	if (!Subscriptions.Contains(EventID)) // 0x1410e2730
	{
		return;
	}
	for (const FStatEventDelegate& Delegate : Subscriptions[EventID].Instant)
	{
		Delegate.Execute(Count);
	}

	const int32 Total = GetStatTotal(EventID); // 0x14470acc0
	for (const FStatEventDelegate& Delegate : Subscriptions[EventID].Total)
	{
		Delegate.Execute(Total);
	}

	// Totals per distinct timespan are computed once per notification.
	TMap<FTimespan, int32> TimespanTotals;
	for (const TPair<FTimespan, FStatEventDelegate>& Entry : Subscriptions[EventID].Timespan)
	{
		int32 Value;
		if (const int32* Cached = TimespanTotals.Find(Entry.Key))
		{
			Value = *Cached;
		}
		else
		{
			Value = GetStatTotalTimespan(EventID, Entry.Key);
			TimespanTotals.Add(Entry.Key, Value); // 0x144701f50
		}
		Entry.Value.Execute(Value);
	}
}

// 0x1447078f0
void USandboxStatsStore::RebuildSortedTotals()
{
	SortedTotals.Empty();
	for (const TPair<FString, int32>& Pair : Totals)
	{
		FStatTotal& Entry = SortedTotals.AddDefaulted_GetRef();
		Entry.EventID = Pair.Key;
		Entry.Total = Pair.Value;
	}
	SortedTotals.Sort([](const FStatTotal& A, const FStatTotal& B) { return A.Total > B.Total; }); // introsort 0x1447036b0: highest total first
}

// 0x14470ae80
FSandboxStatsStorage USandboxStatsStore::LoadStats() const
{
	USandboxStatsSaveGame* SaveGame = Cast<USandboxStatsSaveGame>(UGameplayStatics::LoadGameFromSlot(GetSandboxStatsSlotName(), 0)); // 0x143913cb0
	if (SaveGame)
	{
		return SaveGame->SandboxStatsStorage;
	}
	return FSandboxStatsStorage();
}

// 0x144711460
void USandboxStatsStore::SaveStats()
{
	USandboxStatsSaveGame* SaveGame = Cast<USandboxStatsSaveGame>(UGameplayStatics::LoadGameFromSlot(GetSandboxStatsSlotName(), 0));
	if (!SaveGame)
	{
		SaveGame = NewObject<USandboxStatsSaveGame>(); // GetTransientPackage() outer (0x1412e75f0)
	}
	SaveGame->SandboxStatsStorage = BuildStorage(); // 0x144709ac0
	UGameplayStatics::SaveGameToSlot(SaveGame, GetSandboxStatsSlotName(), 0); // 0x143921370
}

// 0x144709ac0
FSandboxStatsStorage USandboxStatsStore::BuildStorage() const
{
	FSandboxStatsStorage Storage;
	// Event names are interned; IDs start at 1 in order of first appearance.
	TMap<FString, int32> EventIDs;
	int32 LastEventID = 0;
	TArray<FSandboxStatsStorage_Entry> Entries;
	for (const FStatEvent Event : Events) // copied per iteration in shipping
	{
		if (!EventIDs.Contains(Event.EventID))
		{
			EventIDs.Add(Event.EventID, ++LastEventID); // 0x1419e9cb0
		}
		FSandboxStatsStorage_Entry& Entry = Entries.AddDefaulted_GetRef();
		Entry.EventID = EventIDs[Event.EventID];
		Entry.DateTime = Event.Timestamp;
		Entry.Value = Event.Number;
	}
	for (const TPair<FString, int32>& Pair : EventIDs)
	{
		Storage.EventsLookupTable.Add(Pair.Value, Pair.Key); // 0x1410e16e0
	}
	Storage.Entries = MoveTemp(Entries);
	return Storage;
}
