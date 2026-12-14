// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144682f70); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144683220); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144683500); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446842f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144702710): cited-game function CHANGED since CL 22284 (0x1446846c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144686fd0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446877a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144707b60): cited-game function CHANGED since CL 22284 (0x144688bd0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144689030); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468a4d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468a4f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14470a170): cited-game function CHANGED since CL 22284 (0x14468abf0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14470aa10): cited-game function CHANGED since CL 22284 (0x14468ae70); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14470b6b0): owned function CHANGED since CL 22284 (0x14468bae0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14468bb87); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14468bcdd); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468c710); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447170b0): cited-game function CHANGED since CL 22284 (0x144693ee0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447186d0): cited-game function CHANGED since CL 22284 (0x144695450); re-reconstruct from the 31419 binary
// NOTE: Done: ShouldCreateSubsystem, GetPlayerQuestComponent (0x14470a170), UpdateQuests (0x144717720), GetQuestDataByID (= ISharedProgression's, 0x14470aa10).
// NOTE: Initialize: the dependency, MasterQuestTag, then (mc #37) the shipping read of a local FAAQuestFullTable from an EMPTY byte array
// NOTE:   through an FMemoryReader (vtable 0x147403fa8) with SerializeTaggedProperties; the table is discarded, so no state changes.
// NOTE: Done: the server quest engine on PlayerInstances (+0x350): InitializePlayerQuests 0x14470ba40, ClearProgress 0x144707b60, SetProgress 0x144712d10,
// NOTE:   SetQuests 0x144712d10, TurnInQuests 0x1447170b0. Original source: A2\Source\AAProgression\Private\Core\ServerProgression.cpp.
#include "UServerProgression.h"
#include "UA2PlayerQuestComponent.h"
#include "UNetEventsManager.h"
#include "Engine/World.h"
#include "UProgressionLeaderboardSystem.h"
#include "GameFramework/Controller.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/Pawn.h"
#include "Subsystems/SubsystemCollection.h"
#include "Serialization/MemoryReader.h"
#include "Net/Core/PushModel/PushModel.h"

// slot 87 0x144716070
bool UServerProgression::ShouldCreateSubsystem(UObject* Outer) const
{
	if (const UWorld* World = Cast<UWorld>(Outer))
	{
		return World->GetNetMode() != NM_Client && Super::ShouldCreateSubsystem(Outer);
	}
	UE_LOG(LogA2Progression, Error, TEXT("UServerProgression::ShouldCreateSubsystem: GetWorld() failed, returning Super()."));
	return Super::ShouldCreateSubsystem(Outer);
}

// slot 88 0x14470b6b0
void UServerProgression::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency<UNetEventsManager>();
	MasterQuestTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Quest.Type.Master")), true);
	// 0x14468bb87[22284]..0x14468bcdd[22284]: locals Table (rsp+0x38, 0x20 bytes) and Bytes (rsp+0x58, empty, never filled in shipping).
	// FMemoryReader: FArchive ctor 0x141131950, vtable 0x147403fa8 (its GetArchiveName literal L"FMemoryReader" sits at 0x147357e88[22284]),
	// SetIsLoading(true) 0x1411353a0, vt+0xF0 SetIsPersistent(false). The FArchive& SerializeTaggedProperties overload is the inline
	// FStructuredArchiveFromArchive(Ar).GetSlot() wrapper (0x1411380d0 / 0x14109c450 / dtor 0x141138230) around vt+0x2E8.
	FAAQuestFullTable Table;
	TArray<uint8> Bytes;
	FMemoryReader Reader(Bytes);
	FAAQuestFullTable::StaticStruct()->SerializeTaggedProperties(Reader, (uint8*)&Table, FAAQuestFullTable::StaticStruct(), nullptr);
}

// 0x14470a170
UA2PlayerQuestComponent* UServerProgression::GetPlayerQuestComponent(APawn* Pawn)
{
	if (!Pawn)
	{
		UE_LOG(LogA2Progression, Error, TEXT("UServerProgression::GetPlayerQuestComponent can't get player quest component from an invalid pawn."));
		return nullptr;
	}

	UServerProgression* ServerProgression = Pawn->GetWorld()->GetSubsystem<UServerProgression>();
	if (!ServerProgression)
	{
		UE_LOG(LogA2Progression, Error, TEXT("UServerProgression::GetPlayerQuestComponent can't get the server progression system instance."));
		return nullptr;
	}

	if (const TObjectPtr<UA2PlayerQuestComponent>* Found = ServerProgression->PawnMapping.Find(Pawn))
	{
		if (*Found)
		{
			return *Found;
		}
	}
	UE_LOG(LogA2Progression, Error, TEXT("UServerProgression::GetPlayerQuestComponent can't find the pawn in the pawn mapping to return the player quest component."));
	return nullptr;
}

// 0x144717720
void UServerProgression::UpdateQuests(APawn* Pawn, EA2QuestRepetition Repetition)
{
	UA2PlayerQuestComponent* QuestComponent = GetPlayerQuestComponent(Pawn);
	if (!QuestComponent)
	{
		// log record 0x1480f1a48
		UE_LOG(LogA2Progression, Error, TEXT("ServerProgression, UpdateQuests: Invalid component %s or quest data table."), *GetNameSafe(QuestComponent));
		return;
	}
	// 0x144702710: PlayerInstances lookup whose result is discarded; Repetition is not read either. Nothing else happens in shipping.
	PlayerInstances.Find(QuestComponent);
}

// 0x14470ba40
void UServerProgression::InitializePlayerQuests(UA2PlayerQuestComponent* Component, const FA2QuestProgression& Progression)
{
	Component->ProgressionTags.Reset(); // 0x143387f30 (+0x110)
	Component->QuestProgression = Progression; // 0x1447058a0 (+0x130)
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerQuestComponent, QuestProgression, Component); // 0x141e31d10, rep index 2
	Component->bIsInitialized = true; // +0x160
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerQuestComponent, bIsInitialized, Component); // rep index 3
	// CL 31419: a standalone or listen server applies the stored progression locally right away
	const ENetMode NetMode = Component->GetNetMode(); // 0x14370de70
	if (NetMode == NM_Standalone || NetMode == NM_ListenServer)
	{
		Component->OnRep_QuestProgression(); // 0x14470d8a0
	}

	const TWeakObjectPtr<UA2PlayerQuestComponent> Key(Component);
	PlayerInstances.Add(Key, FAAPlayerQuestInstance()); // 0x1447011e0 (replaces an existing instance)
	FAAPlayerQuestInstance& Instance = PlayerInstances.FindChecked(Key);
	Instance.bIsInitialized = true;
	for (const FA2QuestStorage& Quest : Component->QuestProgression.Quests) // stride 0x30
	{
		Instance.QuestProgression.Add(Quest.ID, Quest); // 0x144700fd0
	}
	for (const FA2TransmissionEchoStorage& Echo : Component->QuestProgression.TransmissionEchos) // CL 31419, stride 0x14
	{
		Instance.TransmissionEchoes.Add(Echo.ID, Echo); // 0x1417bba60
	}

	// delegate instance vtable 0x1480f1e20, Execute 0x144709620 -> 0x144706110
	Instance.OnGrantQuestRewards.BindLambda([this, Component](const FGuid& QuestID)
	{
		// CL 31419: the entry's optional Reward (+0x80, IsSet +0xA0) grants the tag of each item reward. Shipping reads the entry without a
		// null check (FindQuestEntry 0x1447027c0 miss -> reads address 0xA0).
		if (const FAAQuestEntry* Entry = QuestEntries.Find(QuestID))
		{
			if (Entry->Reward.IsSet())
			{
				for (const FItemReward Reward : Entry->Reward->QuestRewards) // stride 0xC, copied
				{
					Component->ProgressionTags.AddTag(Reward.Tag); // 0x14337f070
				}
			}
		}
	});
	// delegate instance vtable 0x1480f1e88, Execute 0x144709640 -> 0x1447061e0
	Instance.OnQuestProgressionChanged.BindLambda([this, Component]()
	{
		const FAAPlayerQuestInstance& Current = PlayerInstances.FindChecked(TWeakObjectPtr<UA2PlayerQuestComponent>(Component));
		FA2QuestProgression NewProgression;
		NewProgression.LastUpdate = Current.LastUpdate;
		NewProgression.SavedQuestProgressionVersion = 3;
		for (const TPair<FGuid, FA2QuestStorage>& Pair : Current.QuestProgression)
		{
			NewProgression.Quests.Add(Pair.Value);
		}
		for (const TPair<FGuid, FA2TransmissionEchoStorage>& Pair : Current.TransmissionEchoes) // CL 31419
		{
			NewProgression.TransmissionEchos.Add(Pair.Value);
		}
		Component->QuestProgression = MoveTemp(NewProgression); // 0x1447058a0
		MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerQuestComponent, QuestProgression, Component); // 0x141e31d10
	});

	UpdateQuestInstance(PlayerInstances.FindChecked(Key), false, false, TSet<FGuid>());

	for (const TPair<FString, FAAQuestBundle>& Pair : QuestBundles) // +0x38 (interface +0x08)
	{
		Component->Client_SetQuests(Pair.Value, false); // 0x144707f30
	}

	Component->ReplicateQuestProgression();
}

// 0x144707b60
void UServerProgression::ClearProgress(APawn* Pawn, const FGuid& QuestID)
{
	UA2PlayerQuestComponent* Component = GetPlayerQuestComponent(Pawn);
	if (!Component)
	{
		// log record 0x14802F530[22284] (shipping reuses the SetProgress text)
		UE_LOG(LogA2Progression, Error, TEXT("ServerProgression, SetProgress: Invalid component %s or quest data table."), *GetNameSafe(Component));
		return;
	}
	FAAPlayerQuestInstance* Instance = PlayerInstances.Find(Component);
	if (!Instance)
	{
		// log record 0x14802F550[22284]
		UE_LOG(LogA2Progression, Error, TEXT("ServerProgression, SetProgress: PlayerInstances does not contain Component."));
		return;
	}
	const FAAQuestEntry* Entry = FindQuestEntry(QuestID);
	if (!Entry)
	{
		// log record 0x14802F570[22284]
		UE_LOG(LogA2Progression, Error, TEXT("%s, %s could not find %s quest, cannot set progress."), *GetNameSafe(this), *GetNameSafe(Pawn), *QuestID.ToString());
		return;
	}
	MarkQuestProgressDirty(*Instance, QuestID);
	FA2QuestStorage* Storage = Instance->QuestProgression.Find(QuestID);
	if (!Storage)
	{
		FA2QuestStorage NewStorage;
		NewStorage.ID = QuestID;
		Storage = &Instance->QuestProgression.Add(QuestID, NewStorage); // 0x1446842f0[22284]
	}
	if (Entry->ChildQuests.Num() == 0)
	{
		Storage->Progress = 0;
	}
	Storage->CompletedVersion = 0;
	Storage->CompletedTime = FDateTime(0);
	UpdateQuestInstance(*Instance, true, false, TSet<FGuid>());
	Component->ReplicateQuestProgression(); // 0x14468c710[22284]
}

// 0x144712d10
void UServerProgression::SetProgress(APawn* Pawn, const FGuid& QuestID, uint8 Progress)
{

	// CL 31419 rewrite: A2_LOG_FL-style records, ProgressVersion stamped from the entry, no Display log.
	UA2PlayerQuestComponent* Component = GetPlayerQuestComponent(Pawn); // 0x14470a170
	if (!IsValid(Component))
	{
		UE_LOG(LogA2Progression, Error, TEXT("%s(%s): %s"), *FString("UServerProgression::SetProgress"), *FString::FromInt(156), *FString::Printf(TEXT("Could not get player quest component for pawn %s."), *GetNameSafe(Pawn))); // :156
		return;
	}
	FAAPlayerQuestInstance* Instance = PlayerInstances.Find(Component);
	if (!Instance)
	{
		UE_LOG(LogA2Progression, Error, TEXT("%s(%s): %s"), *FString("UServerProgression::SetProgress"), *FString::FromInt(162), *FString::Printf(TEXT("PlayerInstances does not contain player quest component for pawn %s."), *GetNameSafe(Pawn))); // :162
		return;
	}
	const FAAQuestEntry* Entry = FindQuestEntry(QuestID); // 0x14470a9b0
	if (!Entry)
	{
		UE_LOG(LogA2Progression, Error, TEXT("%s(%s): %s"), *FString("UServerProgression::SetProgress"), *FString::FromInt(188), *FString::Printf(TEXT("For pawn %s, could not find quest %s - cannot set progress."), *GetNameSafe(Pawn), *QuestID.ToString())); // :188
		return;
	}
	MarkQuestProgressDirty(*Instance, QuestID); // 0x14470c170
	FA2QuestStorage* Storage = Instance->QuestProgression.Find(QuestID);
	if (!Storage)
	{
		FA2QuestStorage NewStorage;
		NewStorage.ID = QuestID;
		Storage = &Instance->QuestProgression.Add(QuestID, NewStorage); // 0x144702330
	}
	Storage->Progress = Progress;
	Storage->ProgressVersion = Entry->VersionNumber; // entry +0x30
	UpdateQuestInstance(*Instance, true, false, TSet<FGuid>()); // 0x14470e660
	Component->ReplicateQuestProgression(); // 0x14470c3c0
}

// 0x144712580
void UServerProgression::SetCompletionTime(APawn* Pawn, const FGuid& QuestID, uint64 TimespanTicks)
{
	if (UProgressionLeaderboardSystem* Leaderboard = GetWorld()->GetSubsystem<UProgressionLeaderboardSystem>()) // 0x144702b80
	{
		Leaderboard->OnCompletion(QuestID, Pawn->GetController()->PlayerState->GetPlayerName(), FTimespan((int64)TimespanTicks)); // pawn +0x2D8, controller +0x2A8, 0x143d69880
	}
	UA2PlayerQuestComponent* Component = GetPlayerQuestComponent(Pawn);
	if (!Component)
	{
		// log record 0x1480f1208 (:204)
		UE_LOG(LogA2Progression, Error, TEXT("ServerProgression, SetCompletionTime: Invalid component %s or quest data table."), *GetNameSafe(Component));
		return;
	}
	FAAPlayerQuestInstance* Instance = PlayerInstances.Find(Component);
	if (!Instance)
	{
		// log record 0x1480f12d0 (:210)
		UE_LOG(LogA2Progression, Error, TEXT("ServerProgression, SetCompletionTime: PlayerInstances does not contain Component."));
		return;
	}
	if (!FindQuestEntry(QuestID))
	{
		// log record 0x1480f14d8 (:250)
		UE_LOG(LogA2Progression, Error, TEXT("%s, %s could not find %s quest, cannot set progress."), *GetNameSafe(this), *GetNameSafe(Pawn), *QuestID.ToString());
		return;
	}
	if (FA2QuestStorage* Storage = Instance->QuestProgression.Find(QuestID))
	{
		if (TimespanTicks != 0)
		{
			// shipping truncates through int32 on both sides of the compare and on the store
			const double Milliseconds = (double)(int32)TimespanTicks * 0.0001;
			if (Storage->BestTimeMilliseconds == 0 || Milliseconds < (double)(int32)Storage->BestTimeMilliseconds)
			{
				Storage->BestTimeMilliseconds = (uint32)(int32)Milliseconds;
			}
		}
	}
	else
	{
		// log record 0x1480f1398 (:239)
		UE_LOG(LogA2Progression, Error, TEXT("ServerProgression, SetCompletionTime: Cannot set the completion time of a quest we have not marked as complete or have saved progress on."));
	}
	Component->ReplicateQuestProgression(); // 0x14470c3c0
	Instance->OnQuestProgressionChanged.ExecuteIfBound(); // value +0xB0, vtable +0x30 IsBound then +0x58 Execute
}

// 0x1447153c0
void UServerProgression::SetTransmissionEchoCollected(APawn* Pawn, const FGuid& EchoSeriesID, int32 EchoSeriesValue)
{
	if (!EchoSeriesID.IsValid())
	{
		UE_LOG(LogA2Progression, Error, TEXT("%s(%s): %s"), *FString("UServerProgression::SetTransmissionEchoCollected"), *FString::FromInt(322), *FString::Printf(TEXT("Invalid echo series ID."))); // :322
		return;
	}
	if (!IsValid(Pawn))
	{
		UE_LOG(LogA2Progression, Error, TEXT("%s(%s): %s"), *FString("UServerProgression::SetTransmissionEchoCollected"), *FString::FromInt(328), *FString::Printf(TEXT("Invalid Pawn"))); // :328
		return;
	}
	UA2PlayerQuestComponent* Component = GetPlayerQuestComponent(Pawn);
	if (!IsValid(Component))
	{
		UE_LOG(LogA2Progression, Error, TEXT("%s(%s): %s"), *FString("UServerProgression::SetTransmissionEchoCollected"), *FString::FromInt(335), *FString::Printf(TEXT("Invalid quest component on pawn %s."), *GetNameSafe(Pawn))); // :335
		return;
	}
	FAAPlayerQuestInstance* Instance = PlayerInstances.Find(Component);
	if (!Instance)
	{
		UE_LOG(LogA2Progression, Error, TEXT("%s(%s): %s"), *FString("UServerProgression::SetTransmissionEchoCollected"), *FString::FromInt(341), *FString::Printf(TEXT("Player instances does not contain component %s."), *GetNameSafe(Component))); // :341
		return;
	}
	if (FA2TransmissionEchoStorage* Echo = Instance->TransmissionEchoes.Find(EchoSeriesID)) // instance +0x50, pair stride 44
	{
		Echo->Bitmask |= EchoSeriesValue;
	}
	else
	{
		FA2TransmissionEchoStorage NewEcho;
		NewEcho.ID = EchoSeriesID;
		NewEcho.Bitmask = EchoSeriesValue;
		Instance->TransmissionEchoes.Add(EchoSeriesID, NewEcho); // 0x1417bba60
	}
	FA2QuestProgression NewProgression;
	NewProgression.LastUpdate = Instance->LastUpdate; // +0x110
	NewProgression.SavedQuestProgressionVersion = 3;
	for (const TPair<FGuid, FA2QuestStorage>& Pair : Instance->QuestProgression)
	{
		if (Pair.Value.ID.IsValid()) // unlike the 0x1447061e0 lambda, stores with no ID are skipped
		{
			NewProgression.Quests.Add(Pair.Value);
		}
	}
	for (const TPair<FGuid, FA2TransmissionEchoStorage>& Pair : Instance->TransmissionEchoes)
	{
		NewProgression.TransmissionEchos.Add(Pair.Value);
	}
	Component->QuestProgression = MoveTemp(NewProgression); // component +0x130, 0x1447058a0
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerQuestComponent, QuestProgression, Component); // 0x141e31d10
	Component->ReplicateQuestProgression(); // inlined: marks again, then OnRep 0x14470d8a0 on standalone/listen
}

// 0x144714ff0
void UServerProgression::SetQuests(APawn* Pawn, const FAAQuestBundle& Bundle, bool bIsRemoving)
{
	for (TPair<TWeakObjectPtr<UA2PlayerQuestComponent>, FAAPlayerQuestInstance>& Pair : PlayerInstances)
	{
		if (!Pair.Key.IsValid()) // 0x1413ec260[22284]
		{
			continue;
		}
		FAAPlayerQuestInstance& Instance = Pair.Value;
		for (const FGuid& Root : RootQuests)
		{
			MarkQuestProgressDirty(Instance, Root);
		}
		// inlined UpdateQuestInstance(Instance, true, false, {})
		UpdateQuestInstance(Instance, true, false, TSet<FGuid>());
		Pair.Key.Get()->Client_SetQuests(Bundle, bIsRemoving); // 0x144689030[22284]
	}
	AddQuestBundle(Bundle, bIsRemoving);
}

// 0x1447170b0
void UServerProgression::TurnInQuests(APawn* Pawn, const TSet<FGuid>& TargetQuests)
{
	UA2PlayerQuestComponent* Component = GetPlayerQuestComponent(Pawn);
	if (!Component)
	{
		// log record 0x1480f1988
		UE_LOG(LogA2Progression, Error, TEXT("ServerProgression, TurnInQuests: Invalid component %s or quest data table."), *GetNameSafe(Component));
		return;
	}
	if (FAAPlayerQuestInstance* Instance = PlayerInstances.Find(Component))
	{
		Instance->CalculatedState.Reset();
		UpdateQuestInstance(*Instance, true, true, TargetQuests);
		Component->ReplicateQuestProgression(); // inlined 0x14468c710[22284]
	}
}

// native thunk 0x1447186d0 (ISharedProgression vtable slot 2 = 0x14470aa10, shared with UClientProgression)
bool UServerProgression::GetQuestDataByID(const FGuid& QuestID, FAAQuestEntry& QuestEntry)
{
	return ISharedProgression::GetQuestDataByID(QuestID, QuestEntry);
}
