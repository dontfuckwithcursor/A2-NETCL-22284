// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x144718050): owned function CHANGED since CL 22284 (0x144694b00); re-reconstruct from the 31419 binary
// NOTE: Done: Complete (inlined in thunk 0x144718050), Event / EventNumber (-> USandboxStatsStore::RecordEvent 0x14470b0c0). Class complete.
#include "USandboxStatsLuauAPI.h"
#include "UClientProgression.h"
#include "USandboxStatsStore.h"
#include "Engine/World.h"

// native thunk 0x144718050
void USandboxStatsLuauAPI::Complete(UWorld* World, int32 PlayerID, const FString& QuestID)
{
	UClientProgression* ClientProgression = World->GetSubsystem<UClientProgression>();
	FGuid QuestGuid;
	FGuid::Parse(QuestID, QuestGuid);
	if (ClientProgression->QuestEntries.Contains(QuestGuid))
	{
		// inlined UClientProgression::SetProgress (same RPC FName global 0x149d240f0): progress 0xFF = complete
		World->GetSubsystem<UClientProgression>()->SetProgress(QuestGuid, 255);
	}
}

// native thunk 0x1447182c0
void USandboxStatsLuauAPI::Event(UWorld* World, int32 PlayerID, const FString& EventID)
{
	USandboxStatsStore* StatsStore = World->GetSubsystem<USandboxStatsStore>(); // 0x144702c00
	if (PlayerID == -1)
	{
		StatsStore->RecordEvent(EventID, 1); // 0x14470b0c0 (no null check in shipping)
	}
}

// native thunk 0x144718440
void USandboxStatsLuauAPI::EventNumber(UWorld* World, int32 PlayerID, const FString& EventID, int32 Number)
{
	USandboxStatsStore* StatsStore = World->GetSubsystem<USandboxStatsStore>(); // 0x144702c00
	if (PlayerID == -1)
	{
		StatsStore->RecordEvent(EventID, Number); // 0x14470b0c0
	}
}
