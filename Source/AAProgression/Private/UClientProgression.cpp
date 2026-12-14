// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144683220); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144703210): owned function CHANGED since CL 22284 (0x144684fb0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144705990): cited-game function CHANGED since CL 22284 (0x144687070); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446888f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14470aa10): cited-game function CHANGED since CL 22284 (0x14468ae70); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14470ca30): cited-game function CHANGED since CL 22284 (0x14468c8e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468de20); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468de4f); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468df9c); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14470ede0): cited-game function CHANGED since CL 22284 (0x14468e1a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468ec70); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447108e0): cited-game function CHANGED since CL 22284 (0x14468f600); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144690bf0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144692cc0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144714f70): cited-game function CHANGED since CL 22284 (0x144692ec0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144693840); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144716590): owned function CHANGED since CL 22284 (0x144693a10); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144716a30): cited-game function CHANGED since CL 22284 (0x144693ad0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447176c0): cited-game function CHANGED since CL 22284 (0x144694210); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447186d0): cited-game function CHANGED since CL 22284 (0x144695450); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144718d00): owned function CHANGED since CL 22284 (0x1446959b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144719aa0): owned function CHANGED since CL 22284 (0x144696290); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14471a9e0): owned function CHANGED since CL 22284 (0x144697290); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454ff340): cited-game function CHANGED since CL 22284 (0x145470530); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: ApplyQuestProgression 0x14470ca30, SetCoreQuestBundle 0x14468de20[22284], SetPersistedQuestProgression 0x144692cc0[22284]. Glyph registration helpers done (RegisterGlyphMeshComponent 0x14470ede0, UnregisterGlyphMeshComponent 0x1447176c0).
// NOTE: Non-reflected members added: GlyphMeshComponentsLock (+0x3F8, FCriticalSection). QuestEntries (+0x150) now comes from ISharedProgression.
// NOTE: SetPlayerQuestComponent (0x144712c30) done. UFUNCTIONs done: ClearProgress, GetQuestInstance, IsQuestRunning, SetProgress, TurnInQuests, TurnInTargetQuests;
// NOTE:   StopQuest 0x144716a30 and StartQuest 0x144716110 (QuestDelegates broadcasts); done: ResetQuests (-> UA2PlayerQuestComponent::ResetQuests 0x1447108e0), SetGlyphMeshComponentColors 0x144690bf0[22284]. RunningQuests is TMap<FGuid, FDateTime> at +0x4F0 in CL 31419. GetQuestDataByID done (forwards to the shared ISharedProgression body).
#include "UClientProgression.h"
#include "Misc/ScopeLock.h"
#include "UA2PlayerQuestComponent.h"
#include "UA2GlyphMeshComponent.h"
#include "AAProgressionTypes.h"
#include "Engine/World.h"

// slot 87, 0x144716000: logs when the outer is not a world, then always returns the parent result (UWorldSubsystem 0x143f77170).
bool UClientProgression::ShouldCreateSubsystem(UObject* Outer) const
{
	if (Cast<UWorld>(Outer) == nullptr)
	{
		// log record 0x1480f0ba8 (LogA2Progression, Error)
		UE_LOG(LogA2Progression, Error, TEXT("UClientProgression::ShouldCreateSubsystem: GetWorld() failed, returning Super()."));
	}
	return Super::ShouldCreateSubsystem(Outer);
}

// 0x14470ede0
void UClientProgression::RegisterGlyphMeshComponent(const FGuid& QuestID, UA2GlyphMeshComponent* Glyph)
{
	FScopeLock Lock(&GlyphMeshComponentsLock);
	GlyphMeshComponents.Add(QuestID, Glyph);
}

// 0x1447176c0
void UClientProgression::UnregisterGlyphMeshComponent(const FGuid& QuestID)
{
	FScopeLock Lock(&GlyphMeshComponentsLock);
	GlyphMeshComponents.Remove(QuestID);
}

// native thunk 0x144717cf0
void UClientProgression::ClearProgress(const FGuid& QuestID)
{
	if (PlayerQuestComponent)
	{
		PlayerQuestComponent->Server_ClearProgress(QuestID);
	}
}

// native thunk 0x144718940
FAAPlayerQuestInstance UClientProgression::GetQuestInstance()
{
	return QuestInstance; // copy (0x144705990 = FAAPlayerQuestInstance copy-assign)
}

// native thunk 0x144718c30
bool UClientProgression::HasQuestLoaded(const FGuid& QuestID) const
{

	return QuestEntries.Contains(QuestID); // +0x1F0, FindIdByHash 0x1447027c0
}

// native thunk 0x144718d00
bool UClientProgression::IsQuestRunning(const FGuid& QuestID) const
{

	return RunningQuests.Contains(QuestID); // +0x4F0, FindId 0x1412bef50
}

// native thunk 0x144719230
void UClientProgression::ResetQuests() const
{
	if (PlayerQuestComponent)
	{
		PlayerQuestComponent->ResetQuests(); // 0x1447108e0
	}
}

// native thunk 0x144719980
void UClientProgression::SetCompletionTime(const FGuid& QuestID, const FTimespan& Timespan)
{

	if (PlayerQuestComponent != nullptr) // +0x540
	{
		PlayerQuestComponent->Server_SetCompletionTime(QuestID, Timespan.GetTicks()); // inlined RPC thunk
	}
}

// native thunk 0x144719aa0
void UClientProgression::SetGlyphMeshComponentColors(const FGuid& MasterQuestID, const FA2GlyphColors& Colors)
{
	// No GlyphMeshComponentsLock here in shipping.
	if (TObjectPtr<UA2GlyphMeshComponent>* Found = GlyphMeshComponents.Find(MasterQuestID))
	{
		if (UA2GlyphMeshComponent* Glyph = *Found)
		{
			Glyph->SetColors(Colors); // inlined
		}
	}
	FAAQuestEntry QuestEntry;
	if (GetQuestDataByID(MasterQuestID, QuestEntry)) // ISharedProgression vtable +0x10
	{
		for (const FAAQuestRelationship& Child : QuestEntry.ChildQuests)
		{
			SetGlyphMeshComponentColors(Child.ID, Colors);
		}
	}
}

// native thunk 0x144719c50
void UClientProgression::SetProgress(const FGuid& QuestID, const uint8 Progress)
{
	if (PlayerQuestComponent)
	{
		PlayerQuestComponent->Server_SetProgress(QuestID, Progress);
	}
}

// native thunk 0x14471a170
void UClientProgression::SetTransmissionEchoCollected(const FGuid& EchoSeriesID, const int32 EchoSeriesValue) const
{

	// impl 0x144715360
	if (PlayerQuestComponent != nullptr) // +0x540
	{
		PlayerQuestComponent->Server_SetTransmissionEchoCollected(EchoSeriesID, EchoSeriesValue);
	}
}

// native thunk 0x14471a290
void UClientProgression::StopAllActiveQuests(EQuestDelegateEndReason EndReason)
{

	// 0x144716680
	for (const TPair<FGuid, FDateTime> Pair : RunningQuests)
	{
		if (FA2QuestDelegateSet* Delegates = QuestDelegates.Find(Pair.Key)) // +0x260 in CL 31419
		{
			Delegates->OnQuestEnded.Broadcast(EndReason); // inlined Broadcast
		}
	}
	RunningQuests.Empty(); // 0x1412d5940
}

// native thunk 0x14471a310
void UClientProgression::StopQuest(const FGuid& QuestID, EQuestDelegateEndReason EndReason)
{

	// 0x144716a30 (6 callers)
	if (!IsQuestRunning(QuestID))
	{
		return;
	}
	if (RunningQuests.Find(QuestID) != nullptr)
	{
		const FTimespan Elapsed = FDateTime::UtcNow() - RunningQuests.FindChecked(QuestID); // 0x1410fb4e0
		if (EndReason == EQuestDelegateEndReason::Succeeded)
		{
			SetCompletionTime(QuestID, Elapsed);               // 0x144712520
			OnQuestCompletedWithTime.Broadcast(QuestID, Elapsed); // +0x310, 0x141364a70
		}
	}
	RunningQuests.Remove(QuestID); // 0x1412d5fe0
	if (FA2QuestDelegateSet* Delegates = QuestDelegates.Find(QuestID)) // 0x143ab4160
	{
		Delegates->OnQuestEnded.Broadcast(EndReason); // value +0x20, 0x14141f220
	}
}

// 0x144716110
void UClientProgression::StartQuest(const FGuid& QuestID)
{

	// 0x144716110
	if (IsQuestRunning(QuestID))
	{
		return;
	}
	if (RunningQuests.Num() != 0)
	{
		for (const TPair<FGuid, FDateTime> Pair : TMap<FGuid, FDateTime>(RunningQuests)) // copy 0x1417c5d90
		{
			StopQuest(Pair.Key, EQuestDelegateEndReason::Canceled);
		}
	}
	RunningQuests.Add(QuestID, FDateTime::UtcNow()); // 0x1412be730
	if (FA2QuestDelegateSet* Delegates = QuestDelegates.Find(QuestID))
	{
		Delegates->OnQuestStarted.Broadcast(); // value +0x00
	}
}

// native thunk 0x14471a980
void UClientProgression::TurnInQuests() const
{
	if (PlayerQuestComponent)
	{
		// 0x1447172f0: Server_TurnInQuests(Set.Array()) on an empty set
		PlayerQuestComponent->Server_TurnInQuests(TSet<FGuid>().Array());
	}
}

// native thunk 0x14471a9e0
void UClientProgression::TurnInTargetQuests(const TSet<FGuid>& TargetQuests) const
{
	if (PlayerQuestComponent)
	{
		// 0x1447172f0 with a copy of TargetQuests
		PlayerQuestComponent->Server_TurnInQuests(TargetQuests.Array());
	}
}

// native thunk 0x1447186d0
bool UClientProgression::GetQuestDataByID(const FGuid& QuestID, FAAQuestEntry& QuestEntry)
{
	// ISharedProgression vtable slot 2 = 0x14470aa10 (shared body)
	return ISharedProgression::GetQuestDataByID(QuestID, QuestEntry);
}


// 0x144712c30
void UClientProgression::SetPlayerQuestComponent(UA2PlayerQuestComponent* NewPlayerQuestComponent)
{
	if (NewPlayerQuestComponent == PlayerQuestComponent)
	{
		return;
	}

	NewPlayerQuestComponent->bIsClientProgressionComponent = true;
	if (UA2PlayerQuestComponent* OldPlayerQuestComponent = PlayerQuestComponent)
	{
		OldPlayerQuestComponent->bIsClientProgressionComponent = false;
		if (OldPlayerQuestComponent->bIsInitialized) // +0x160
		{
			NewPlayerQuestComponent->CacheAndSendQuestProgression(OldPlayerQuestComponent->QuestProgression);
		}
		else if (OldPlayerQuestComponent->bHasCachedQuestProgression)
		{
			// shipping passes the TOptional's storage directly (no IsSet check)
			NewPlayerQuestComponent->CacheAndSendQuestProgression(OldPlayerQuestComponent->CachedQuestProgression.GetValue());
		}
	}
	PlayerQuestComponent = NewPlayerQuestComponent;
}

// 0x14470ca30
void UClientProgression::ApplyQuestProgression(const FA2QuestProgression& Progression)
{
	QuestInstance.bIsInitialized = true; // +0x3D9

	for (const FA2QuestStorage& Quest : Progression.Quests)
	{
		if (FA2QuestStorage* Existing = QuestInstance.QuestProgression.Find(Quest.ID))
		{
			if (Existing->Progress == Quest.Progress && Existing->CompletedVersion == Quest.CompletedVersion)
			{
				continue;
			}
			*Existing = Quest;
		}
		else
		{
			QuestInstance.QuestProgression.Add(Quest.ID, Quest); // 0x144683220[22284]
		}
		if (QuestEntries.Contains(Quest.ID))
		{
			MarkQuestProgressDirty(QuestInstance, Quest.ID);
		}
	}

	TSet<FGuid> ReplicatedIDs;
	for (const FA2QuestStorage& Quest : Progression.Quests)
	{
		ReplicatedIDs.Add(Quest.ID);
	}
	for (auto It = QuestInstance.QuestProgression.CreateIterator(); It; ++It)
	{
		const FGuid QuestID = It.Key();
		if (ReplicatedIDs.Contains(QuestID))
		{
			continue;
		}
		if (QuestEntries.Contains(QuestID))
		{
			MarkQuestProgressDirty(QuestInstance, QuestID);
		}
		It.RemoveCurrent(); // 0x14468ec70[22284]
		QuestInstance.CompletedQuests.Remove(QuestID);
		QuestInstance.ActiveQuests.Remove(QuestID);
	}

	UpdateQuestInstance(QuestInstance, false, false, TSet<FGuid>());
	OnQuestProgressionUpdated.Broadcast(QuestInstance); // 0x1446888f0[22284]
}

// 0x14468de20[22284]
void UClientProgression::SetCoreQuestBundle(const FAAQuestBundle& Bundle)
{
	AddQuestBundle(Bundle, false);
	// 0x14468de4f[22284]..0x14468df9c[22284]: shipping then copies every entry of Entries and resolves its GlyphID against QuestAssets into the COPY,
	// which is destroyed right away (no effect; AddQuestBundle already set Runtime_Glyph on QuestEntries). Not reproduced.
	if (QuestInstance.bIsInitialized)
	{
		UpdateQuestInstance(QuestInstance, false, false, TSet<FGuid>());
		OnQuestProgressionUpdated.Broadcast(QuestInstance); // 0x1446888f0[22284]
	}
}

// 0x144692cc0[22284]
void UClientProgression::SetPersistedQuestProgression(const FA2QuestProgression& Progression)
{
	FA2QuestProgression Filtered;
	Filtered.LastUpdate = Progression.LastUpdate;
	Filtered.SavedQuestProgressionVersion = Progression.SavedQuestProgressionVersion;
	for (const FA2QuestStorage& Quest : Progression.Quests)
	{
		if ((Quest.Progress != 0 || Quest.CompletedVersion != 0 || Quest.CompletedTime.GetYear() > 1) && Quest.ID.IsValid())
		{
			Filtered.Quests.Add(Quest);
		}
	}
	if (PlayerQuestComponent) // +0x3F0
	{
		PlayerQuestComponent->CacheAndSendQuestProgression(Filtered); // inlined 0x144714f70
	}
}
