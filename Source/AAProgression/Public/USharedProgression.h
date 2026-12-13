// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "UObject/Interface.h"
#include "UObject/NoExportTypes.h"
#include "USharedProgression.generated.h"



// Value of ISharedProgression::QuestDelegates (see there). Shipping: two native multicast delegates at +0x00 and +0x20 of the 0x38-byte value.
struct FA2QuestDelegateSet
{
	FSimpleMulticastDelegate OnQuestStarted;                                     // +0x00 (StartQuest 0x144693840[22284])
	TMulticastDelegate<void(EQuestDelegateEndReason)> OnQuestEnded;             // +0x20 (StopQuest 0x144716a30)
};
// shipping size 0x28
UINTERFACE(NotBlueprintable)
class AAPROGRESSION_API USharedProgression : public UInterface
{
	GENERATED_BODY()
};

class AAPROGRESSION_API ISharedProgression
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="A2")
	virtual bool GetQuestDataByID(const FGuid& QuestID, FAAQuestEntry& QuestEntry); // thunk 0x1447186d0

	// 0x14468af00[22284]: Instance.CalculatedState[QuestID], evaluating it first when missing (zeroed state if it still is).
	FAARuntimeQuestState GetQuestState(FAAPlayerQuestInstance& Instance, const FGuid& QuestID);

	// ---- quest engine (non-reflected; names from the log records where shipping has them) ----
	// 0x14468ae10[22284]: &QuestEntries[QuestID] or null.
	FAAQuestEntry* FindQuestEntry(const FGuid& QuestID);
	// 0x14468d700[22284] "QuestResolveProgressRecursive": adds Instance.CalculatedState[QuestID] when missing, fills its Progress (children:
	// weighted average; leaves: the stored progress unless outdated) and CompletedVersion, then ResolveState. Returns the Progress.
	uint8 ResolveProgress(FAAPlayerQuestInstance& Instance, const FGuid& QuestID, bool bCanComplete, bool bTurnInMasterQuests, const TSet<FGuid>& TurnInTargets);
	// 0x14468f830[22284] "ResolveState": fills CalculatedState[QuestID].State (dates, prerequisites, completion) and returns the state as uint8
	// (Locked returns 1, as in shipping).
	uint8 ResolveState(FAAPlayerQuestInstance& Instance, const FGuid& QuestID, bool bCanComplete, bool bTurnInMasterQuests, const TSet<FGuid>& TurnInTargets);
	// 0x14468c4f0[22284] "MarkQuestProgressDirty": drops QuestID (and recursively its parent quests and dependent quests) from the calculated
	// state, CompletedQuests and ActiveQuests; marks the instance dirty.
	void MarkQuestProgressDirty(FAAPlayerQuestInstance& Instance, const FGuid& QuestID);
	// 0x14470e660: resolves every root quest, clears IsDirty and executes Instance.OnQuestProgressionChanged.
	void UpdateQuestInstance(FAAPlayerQuestInstance& Instance, bool bCanComplete, bool bTurnInMasterQuests, const TSet<FGuid>& TurnInTargets);
	// 0x144691880[22284]: replaces (or with bIsRemoving only removes) the bundle with Bundle.UniqueID and rebuilds the quest graph.
	void AddQuestBundle(const FAAQuestBundle& Bundle, bool bIsRemoving);

	// Interface subobject layout (UServerProgression/UClientProgression put the subobject at +0x30). +0x00 is the interface vptr.
	TMap<FString, FAAQuestBundle> QuestBundles;        // +0x08 (pair stride 0x58), by UniqueID
	// +0xF8 in CL 31419 (+0x58 in CL 22284): the glyph textures (UA2DataAssetSubsystem::GetQuestAssets), set by UA2ProgressionBinderSystem::OnWorldBeginPlay
	// 0x145500960 on the client (UClientProgression +0x128). A raw pointer in shipping too (the asset is held by the data asset subsystem).
	class UQuestAssets* QuestAssets = nullptr;
	TArray<FAAQuestFolder> Folders;                    // +0x60: flattened FolderMap
	TMap<FGuid, FAAQuestFolder> FolderMap;             // +0x70 (pair stride 0x80)
	// +0xC0: quest listeners -> the quests each one registered for (pair stride 0x20). Maintained by RegisterQuestListener 0x1454f9000
	// (adds) and UnregisterQuestListener 0x145518ad0 (drops the entry); keyed by the listener object pointer (hashed as a pointer).
	TMap<const UObject*, TArray<FGuid>> QuestListeners;
	TArray<FAAQuestEntry> Entries;                     // +0x110: flattened QuestEntries

	// +0x120 (+0x150 in the subsystems): quest definitions by ID (0x138-byte set elements, lookup 0x1447027c0).
	TMap<FGuid, FAAQuestEntry> QuestEntries;
	// +0x170 (+0x1A0 in the subsystems): quests without a parent quest, rebuilt by AddQuestBundle.
	TArray<FGuid> RootQuests;

	// +0x180..+0x190: not identified.
	// Interface subobject +0x190 (non-reflected; +0x1C0 in UClientProgression): per-quest native delegates. Shipping pair stride 0x50 = FGuid key
	// + the 0x38-byte value (the reflected, property-less USTRUCT FQuestDelegates) + hash links. Broadcast by UClientProgression::StartQuest
	// 0x144693840[22284] (value +0x00, no arguments) and StopQuest 0x144716a30 (value +0x20, the end reason). FQuestDelegates itself is left as the
	// empty reflected struct, so the value is the native FA2QuestDelegateSet above. Name INFERRED.
	TMap<FGuid, FA2QuestDelegateSet> QuestDelegates;
	// +0x1E0: number of listener registrations per quest (pair stride 0x1C; ++ by RegisterQuestListener, -- by UnregisterQuestListener, the
	// entry is never removed).
	TMap<FGuid, int32> QuestListenerCounts;

	// 0x1454f9000 (this = interface subobject; callers URockWallQuestComponent slot 196 0x145471ba0[22284] and 0x145500340): when Listener is set,
	// QuestListeners[Listener] gets QuestID appended and QuestListenerCounts[QuestID] is incremented; returns QuestDelegates.FindOrAdd(QuestID).
	FA2QuestDelegateSet& RegisterQuestListener(const FGuid& QuestID, const UObject* Listener);
	// 0x145518ad0 (callers: RockWall slots 196 / 200, 0x145500340, 0x1454ec3e0): for every quest of Listener, QuestListenerCounts[quest]
	// is decremented (FindOrAdd) and both delegates of QuestDelegates[quest] drop Listener's bindings (RemoveAll); then the listener entry
	// is removed.
	void UnregisterQuestListener(const UObject* Listener);
};
