// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144683360); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446837a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446842f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447027c0): cited-game function CHANGED since CL 22284 (0x144684770); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144704620): cited-game function CHANGED since CL 22284 (0x144686110); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144705d80): cited-game function CHANGED since CL 22284 (0x144687440); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468ae10); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14470aa10): cited-game function CHANGED since CL 22284 (0x14468ae70); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468af00); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468c4f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468d700); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468d9b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468da70); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14470e660): cited-game function CHANGED since CL 22284 (0x14468dd20); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468eda0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468eea0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468f0c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468f830); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144691880); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144691a9c); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144693840); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144716a30): cited-game function CHANGED since CL 22284 (0x144693ad0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447186d0): owned function CHANGED since CL 22284 (0x144695450); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454e10e0): cited-game function CHANGED since CL 22284 (0x145450410); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454ec3e0): cited-game function CHANGED since CL 22284 (0x14545e470); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454f9000): cited-game function CHANGED since CL 22284 (0x1454684e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145500340): cited-game function CHANGED since CL 22284 (0x145471a10); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145471ba0); re-reconstruct from the 31419 binary
// NOTE: Done: GetQuestState 0x14468af00[22284], GetQuestDataByID (ISharedProgression vtable slot 2 = 0x14470aa10, shared by UServerProgression and
// NOTE:   UClientProgression) and the quest engine: FindQuestEntry 0x14468ae10[22284], ResolveProgress 0x14468d700[22284], ResolveState 0x14468f830[22284],
// NOTE:   MarkQuestProgressDirty 0x14468c4f0[22284], UpdateQuestInstance 0x14470e660, AddQuestBundle 0x144691880[22284].
// NOTE: QuestEntries lives in the interface subobject: +0x120 in ISharedProgression = +0x150 in both subsystems.
#include "USharedProgression.h"
#include "UQuestAssets.h"
#include "Engine/Texture2D.h"
#include "GameplayTagContainer.h"

// native thunk 0x1447186d0 -> 0x14470aa10
bool ISharedProgression::GetQuestDataByID(const FGuid& QuestID, FAAQuestEntry& QuestEntry)
{
	if (const FAAQuestEntry* Found = QuestEntries.Find(QuestID))
	{
		QuestEntry = *Found; // 0x144705d80 FAAQuestEntry copy-assign
		return true;
	}
	return false;
}

// 0x14468af00[22284]
FAARuntimeQuestState ISharedProgression::GetQuestState(FAAPlayerQuestInstance& Instance, const FGuid& QuestID)
{
	if (!Instance.CalculatedState.Contains(QuestID))
	{
		ResolveProgress(Instance, QuestID, false, false, TSet<FGuid>());
		if (!Instance.CalculatedState.Contains(QuestID))
		{
			return FAARuntimeQuestState();
		}
	}
	return Instance.CalculatedState[QuestID];
}

// 0x14468ae10[22284]
FAAQuestEntry* ISharedProgression::FindQuestEntry(const FGuid& QuestID)
{
	return QuestEntries.Find(QuestID); // 0x1447027c0
}

// 0x14468d700[22284]
uint8 ISharedProgression::ResolveProgress(FAAPlayerQuestInstance& Instance, const FGuid& QuestID, bool bCanComplete, bool bTurnInMasterQuests, const TSet<FGuid>& TurnInTargets)
{
	const FAAQuestEntry* Entry = QuestEntries.Find(QuestID);
	if (!Entry)
	{
		// log record 0x14802F8D0[22284], LogA2Progression Error
		UE_LOG(LogA2Progression, Error, TEXT("ISharedProgression::QuestResolveProgressRecursive: Invalid Quest. %s"), *QuestID.ToString());
		return 0;
	}

	if (!Instance.CalculatedState.Contains(QuestID))
	{
		FAARuntimeQuestState NewState;
		NewState.ID = QuestID;
		Instance.CalculatedState.Add(QuestID, NewState); // 0x1446837a0[22284]

		if (Entry->ChildQuests.Num() != 0)
		{
			float WeightedProgress = 0.f;
			float TotalWeight = 0.f;
			for (const FAAQuestRelationship& Child : Entry->ChildQuests)
			{
				TotalWeight += Child.Weight;
				WeightedProgress += ((float)ResolveProgress(Instance, Child.ID, bCanComplete, bTurnInMasterQuests, TurnInTargets) * (1.f / 255.f)) * Child.Weight;
			}
			Instance.CalculatedState[QuestID].Progress = (uint8)(int32)FMath::Max(FMath::Min((WeightedProgress / TotalWeight) * 255.f, 255.f), 0.f);
			if (const FA2QuestStorage* Stored = Instance.QuestProgression.Find(QuestID))
			{
				Instance.CalculatedState[QuestID].CompletedVersion = Stored->CompletedVersion;
				// 0x14468d9b0[22284]..0x14468da70[22284]: when Stored->CompletedVersion > 0 and equals Entry->VersionNumber shipping takes FDateTime::Now()
				// and compares CompletedTime with it per Entry->Repetition (Daily: year + day of year, Weekly: 0x14470c0a0, Monthly: year +
				// month), but every result is discarded, so nothing observable happens. Not reproduced.
			}
		}
		else if (const FA2QuestStorage* Stored = Instance.QuestProgression.Find(QuestID))
		{
			Instance.CalculatedState[QuestID].CompletedVersion = Stored->CompletedVersion;
			// an outdated completion (stored version set and below the entry's version) restarts the quest
			if (Stored->CompletedVersion <= 0 || Entry->VersionNumber <= Stored->CompletedVersion)
			{
				Instance.CalculatedState[QuestID].Progress = Stored->Progress;
			}
			else
			{
				Instance.CalculatedState[QuestID].Progress = 0;
			}
		}
		else
		{
			Instance.CalculatedState[QuestID].Progress = 0;
		}

		ResolveState(Instance, QuestID, bCanComplete, bTurnInMasterQuests, TurnInTargets);
	}

	const FAARuntimeQuestState* State = Instance.CalculatedState.Find(QuestID);
	return State ? State->Progress : 0;
}

// 0x14468f830[22284]
uint8 ISharedProgression::ResolveState(FAAPlayerQuestInstance& Instance, const FGuid& QuestID, bool bCanComplete, bool bTurnInMasterQuests, const TSet<FGuid>& TurnInTargets)
{
	const FAAQuestEntry* Entry = QuestEntries.Find(QuestID);
	const FDateTime Now = FDateTime::Now(); // 0x1410fb4e0 (GetLocalTime)

	if (!Instance.CalculatedState.Contains(QuestID))
	{
		// log record 0x14802F980[22284]
		UE_LOG(LogA2Progression, Error, TEXT("ISharedProgression, ResolveState: Quest missing in Caculated State. %s"), *QuestID.ToString());
		return 0;
	}
	if (!Entry)
	{
		// log record 0x14802FA30[22284]
		UE_LOG(LogA2Progression, Error, TEXT("ISharedProgression, ResolveState: Quest missing in QuestData %s"), *QuestID.ToString());
		return 0;
	}

	const uint8 Progress = Instance.CalculatedState[QuestID].Progress;
	Instance.CalculatedState[QuestID].State = EA2QuestState::Inactive;

	if (Now < Entry->StartDate)
	{
		Instance.CalculatedState[QuestID].State = EA2QuestState::Inactive;
		return (uint8)EA2QuestState::Inactive;
	}
	if (Now > Entry->EndDate)
	{
		Instance.CalculatedState[QuestID].State = EA2QuestState::Archived;
		return (uint8)EA2QuestState::Archived;
	}

	bool bPrerequisitesMet = true;
	for (const FGuid& Prerequisite : Entry->PrerequisiteQuests)
	{
		const uint8 PrerequisiteProgress = ResolveProgress(Instance, Prerequisite, bCanComplete, bTurnInMasterQuests, TurnInTargets);
		const uint8 PrerequisiteState = ResolveState(Instance, Prerequisite, bCanComplete, bTurnInMasterQuests, TurnInTargets);
		if (PrerequisiteState != (uint8)EA2QuestState::Completed
			&& (PrerequisiteState != (uint8)EA2QuestState::Archived || PrerequisiteProgress != 0xFF))
		{
			bPrerequisitesMet = false;
		}
	}

	const FA2QuestStorage* Stored = Instance.QuestProgression.Find(QuestID);
	const bool bCompletedThisVersion = Stored && Stored->CompletedVersion == Entry->VersionNumber;

	bool bComplete = bCompletedThisVersion;
	bool bActive = bPrerequisitesMet;
	if (Progress == 0xFF && !bCompletedThisVersion && bPrerequisitesMet && bCanComplete
		&& (TurnInTargets.Num() == 0 || TurnInTargets.Contains(QuestID)))
	{
		// Master quests are only turned in when the caller asks for it (Server_TurnInQuests); everything else completes right away.
		const FGameplayTag MasterTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Quest.Type.Master")), true);
		const bool bIsMasterQuest = MasterTag.IsValid() && Entry->QuestType.HasTag(MasterTag);
		if (!bIsMasterQuest || bTurnInMasterQuests)
		{
			FA2QuestStorage& Storage = Instance.QuestProgression.FindOrAdd(QuestID); // 0x1446842f0[22284] with {QuestID, 0, 0, 0}
			Storage.ID = Storage.ID.IsValid() ? Storage.ID : QuestID;
			Storage.CompletedVersion = Entry->VersionNumber;
			Storage.Progress = 0xFF;
			Storage.CompletedTime = Now;
			bComplete = true;
		}
	}

	if (bComplete)
	{
		Instance.CalculatedState[QuestID].State = EA2QuestState::Completed;
		Instance.CompletedQuests.Add(QuestID);
		return (uint8)EA2QuestState::Completed;
	}
	if (bActive)
	{
		Instance.CalculatedState[QuestID].State = EA2QuestState::Active;
		Instance.ActiveQuests.Add(QuestID);
		return (uint8)EA2QuestState::Active;
	}
	Instance.CalculatedState[QuestID].State = EA2QuestState::Locked;
	return 1; // shipping returns 1 for Locked
}

// 0x14468c4f0[22284]
void ISharedProgression::MarkQuestProgressDirty(FAAPlayerQuestInstance& Instance, const FGuid& QuestID)
{
	if (!Instance.CalculatedState.Contains(QuestID))
	{
		return;
	}
	Instance.IsDirty = true;
	const FAAQuestEntry* Entry = QuestEntries.Find(QuestID);
	if (!Entry)
	{
		// log record 0x14802F7D8[22284]
		UE_LOG(LogA2Progression, Error, TEXT("ISharedProgression::MarkQuestProgressDirty: Invalid Quest. %s"), *QuestID.ToString());
		return;
	}
	Instance.CalculatedState.Remove(QuestID); // 0x145610ab0
	Instance.CompletedQuests.Remove(QuestID);
	Instance.ActiveQuests.Remove(QuestID);

	TArray<FGuid> Affected = Entry->ParentQuests;
	Affected.Append(Entry->DependentQuests);
	for (const FGuid& Other : Affected)
	{
		MarkQuestProgressDirty(Instance, Other);
	}
}

// 0x14470e660
void ISharedProgression::UpdateQuestInstance(FAAPlayerQuestInstance& Instance, bool bCanComplete, bool bTurnInMasterQuests, const TSet<FGuid>& TurnInTargets)
{
	for (const FGuid& Root : RootQuests) // +0x170
	{
		ResolveProgress(Instance, Root, bCanComplete, bTurnInMasterQuests, TurnInTargets);
	}
	Instance.IsDirty = false;
	Instance.OnQuestProgressionChanged.ExecuteIfBound(); // vt+0x30 IsSafeToExecute, vt+0x58 Execute
}

// 0x144713800 (CL 31419; 0x144691880[22284])
void ISharedProgression::AddQuestBundle(const FAAQuestBundle& Bundle, bool bIsRemoving)
{
	// Take the previous version of this bundle out first.
	if (const FAAQuestBundle* Existing = QuestBundles.Find(Bundle.UniqueID)) // 0x144702900
	{
		const FAAQuestBundle Old = *Existing; // 0x144704620
		for (const FAAQuestEntry& OldEntry : Old.Table.Entries)
		{
			QuestEntries.Remove(OldEntry.ID); // 0x14468eda0[22284]
		}
		for (const FAAQuestFolder& OldFolder : Old.Table.Folders)
		{
			FolderMap.Remove(OldFolder.ID); // 0x14468eea0[22284]
		}
		QuestBundles.Remove(Bundle.UniqueID); // 0x14468f0c0[22284]
	}

	if (!bIsRemoving)
	{
		for (const FAAQuestEntry& NewEntry : Bundle.Table.Entries)
		{
			QuestEntries.Add(NewEntry.ID, NewEntry); // 0x144683360[22284]
		}
		for (const FAAQuestFolder& NewFolder : Bundle.Table.Folders)
		{
			FolderMap.Add(NewFolder.ID, NewFolder); // 0x144701af0
		}
		QuestBundles.Add(Bundle.UniqueID, Bundle); // 0x144702100
	}

	Entries.Empty();
	Folders.Empty();
	// 0x144691a9c[22284]: shipping then walks Folders (just emptied) adding each to FolderMap again; a no-op, kept for parity.
	for (const FAAQuestFolder& Folder : Folders)
	{
		FolderMap.Add(Folder.ID, Folder);
	}

	// Rebuild the back links (CL 31419 also resets ParentFolders).
	for (TPair<FGuid, FAAQuestEntry>& Pair : QuestEntries)
	{
		Pair.Value.DependentQuests.Reset();
		Pair.Value.ParentQuests.Reset();
		Pair.Value.ParentFolders.Reset();
	}
	for (TPair<FGuid, FAAQuestEntry>& Pair : QuestEntries)
	{
		FAAQuestEntry& QuestEntry = Pair.Value;
		// CL 31419: Runtime_Glyph is the glyph's texture array index (QuestAssets +0xF8, TextureArrayIndexies +0x30).
		if (QuestAssets && QuestAssets->TextureArrayIndexies.Contains(QuestEntry.GlyphID))
		{
			QuestEntry.Runtime_Glyph = QuestAssets->TextureArrayIndexies[QuestEntry.GlyphID];
		}
		for (const FAAQuestRelationship& Child : QuestEntry.ChildQuests)
		{
			if (FAAQuestEntry* ChildEntry = QuestEntries.Find(Child.ID))
			{
				ChildEntry->ParentQuests.Add(QuestEntry.ID);
			}
		}
		for (const FGuid& Prerequisite : QuestEntry.PrerequisiteQuests)
		{
			if (FAAQuestEntry* PrerequisiteEntry = QuestEntries.Find(Prerequisite))
			{
				PrerequisiteEntry->DependentQuests.Add(QuestEntry.ID);
			}
		}
	}
	for (const TPair<FGuid, FAAQuestFolder>& Pair : FolderMap)
	{
		for (const FGuid& SubQuest : Pair.Value.SubQuests)
		{
			if (FAAQuestEntry* SubEntry = QuestEntries.Find(SubQuest))
			{
				SubEntry->ParentFolders.Add(Pair.Value.ID);
			}
		}
	}

	Entries.Empty();
	Folders.Empty();
	RootQuests.Reset();
	for (const TPair<FGuid, FAAQuestEntry>& Pair : QuestEntries)
	{
		if (Pair.Value.ParentQuests.Num() == 0)
		{
			RootQuests.Add(Pair.Key);
		}
		Entries.Add(Pair.Value);
	}
	for (const TPair<FGuid, FAAQuestFolder>& Pair : FolderMap)
	{
		Folders.Add(Pair.Value);
	}
}

// 0x1454f9000
FA2QuestDelegateSet& ISharedProgression::RegisterQuestListener(const FGuid& QuestID, const UObject* Listener)
{
	if (Listener != nullptr)
	{
		QuestListeners.FindOrAdd(Listener).Add(QuestID); // 0x1411bf950 (find-or-add by pointer hash)
		++QuestListenerCounts.FindOrAdd(QuestID);         // 0x1417bcac0 find, 0x1454e1290 add with 0
	}
	return QuestDelegates.FindOrAdd(QuestID);             // 0x143ab4160 find, 0x1454e10e0 emplace default
}

// 0x145518ad0
void ISharedProgression::UnregisterQuestListener(const UObject* Listener)
{
	const TArray<FGuid>* Quests = QuestListeners.Find(Listener);
	if (Quests == nullptr)
	{
		return;
	}
	for (const FGuid& QuestID : *Quests)
	{
		--QuestListenerCounts.FindOrAdd(QuestID);
		if (FA2QuestDelegateSet* Delegates = QuestDelegates.Find(QuestID))
		{
			// inlined RemoveAll (HasSameObject or compactable entries dropped; compaction deferred while broadcasting)
			Delegates->OnQuestStarted.RemoveAll(Listener);
			Delegates->OnQuestEnded.RemoveAll(Listener);
		}
	}
	QuestListeners.Remove(Listener); // 0x1411d76c0
}


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// 0x144691880[22284]
void ISharedProgression::AddQuestBundle(const FAAQuestBundle& Bundle, bool bIsRemoving)
{
	// Take the previous version of this bundle out first.
	if (const FAAQuestBundle* Existing = QuestBundles.Find(Bundle.UniqueID)) // 0x144702900
	{
		const FAAQuestBundle Old = *Existing; // 0x144704620
		for (const FAAQuestEntry& OldEntry : Old.Table.Entries)
		{
			QuestEntries.Remove(OldEntry.ID); // 0x14468eda0[22284]
		}
		for (const FAAQuestFolder& OldFolder : Old.Table.Folders)
		{
			FolderMap.Remove(OldFolder.ID); // 0x14468eea0[22284]
		}
		QuestBundles.Remove(Bundle.UniqueID); // 0x14468f0c0[22284]
	}

	if (!bIsRemoving)
	{
		for (const FAAQuestEntry& NewEntry : Bundle.Table.Entries)
		{
			QuestEntries.Add(NewEntry.ID, NewEntry); // 0x144683360[22284]
		}
		for (const FAAQuestFolder& NewFolder : Bundle.Table.Folders)
		{
			FolderMap.Add(NewFolder.ID, NewFolder); // 0x144701af0
		}
		QuestBundles.Add(Bundle.UniqueID, Bundle); // 0x144702100
	}

	Entries.Empty();
	Folders.Empty();
	// 0x144691a9c[22284]: shipping then walks Folders (just emptied) adding each to FolderMap again; a no-op, kept for parity.
	for (const FAAQuestFolder& Folder : Folders)
	{
		FolderMap.Add(Folder.ID, Folder);
	}

	// Rebuild the back links. ParentFolders is not reset in shipping (it only grows).
	for (TPair<FGuid, FAAQuestEntry>& Pair : QuestEntries)
	{
		Pair.Value.DependentQuests.Reset();
		Pair.Value.ParentQuests.Reset();
	}
	for (TPair<FGuid, FAAQuestEntry>& Pair : QuestEntries)
	{
		FAAQuestEntry& QuestEntry = Pair.Value;
		if (QuestAssets) // +0x58
		{
			if (const TObjectPtr<UTexture2D>* Glyph = QuestAssets->TextureIcons.Find(QuestEntry.GlyphID))
			{
				QuestEntry.Runtime_Glyph = *Glyph;
			}
		}
		for (const FAAQuestRelationship& Child : QuestEntry.ChildQuests)
		{
			if (FAAQuestEntry* ChildEntry = QuestEntries.Find(Child.ID))
			{
				ChildEntry->ParentQuests.Add(QuestEntry.ID);
			}
		}
		for (const FGuid& Prerequisite : QuestEntry.PrerequisiteQuests)
		{
			if (FAAQuestEntry* PrerequisiteEntry = QuestEntries.Find(Prerequisite))
			{
				PrerequisiteEntry->DependentQuests.Add(QuestEntry.ID);
			}
		}
	}
	for (const TPair<FGuid, FAAQuestFolder>& Pair : FolderMap)
	{
		for (const FGuid& SubQuest : Pair.Value.SubQuests)
		{
			if (FAAQuestEntry* SubEntry = QuestEntries.Find(SubQuest))
			{
				SubEntry->ParentFolders.Add(Pair.Value.ID);
			}
		}
	}

	Entries.Empty();
	Folders.Empty();
	RootQuests.Reset();
	for (const TPair<FGuid, FAAQuestEntry>& Pair : QuestEntries)
	{
		if (Pair.Value.ParentQuests.Num() == 0)
		{
			RootQuests.Add(Pair.Key);
		}
		Entries.Add(Pair.Value);
	}
	for (const TPair<FGuid, FAAQuestFolder>& Pair : FolderMap)
	{
		Folders.Add(Pair.Value);
	}
}
#endif // CL 22284 reference (stubbed)
