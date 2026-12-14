// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446888f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144707b60): cited-game function CHANGED since CL 22284 (0x144688bd0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144711a80): cited-game function CHANGED since CL 22284 (0x1446892b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14470a0e0): owned function CHANGED since CL 22284 (0x14468ab90); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14470ba40): cited-game function CHANGED since CL 22284 (0x14468be60); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468c710); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14470ca30): cited-game function CHANGED since CL 22284 (0x14468c8e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447108e0): cited-game function CHANGED since CL 22284 (0x14468f600); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144690190); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144712c30): cited-game function CHANGED since CL 22284 (0x144690ff0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144691880); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144714f70): cited-game function CHANGED since CL 22284 (0x144692ec0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447170b0): cited-game function CHANGED since CL 22284 (0x144693ee0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144717af0): owned function CHANGED since CL 22284 (0x1446945c0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144717dc0): owned function CHANGED since CL 22284 (0x144694880); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447194b0): owned function CHANGED since CL 22284 (0x144695ec0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144719570): owned function CHANGED since CL 22284 (0x144695f70); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: CacheAndSendQuestProgression (0x144714f70, non-reflected helper; added members +0xC8/+0xD0/+0xF8), ResetQuests, ReplicateQuestProgression
// NOTE:   0x14468c710[22284], all six RPC bodies and OnRep_QuestProgression (the quest engine is in USharedProgression/UServerProgression/UClientProgression).
#include "UA2PlayerQuestComponent.h"
#include "USandboxStatsStore.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "UClientProgression.h"
#include "UServerProgression.h"
#include "GameFramework/Pawn.h"

// slot 62, 0x14470a0e0: only QuestProgression is registered (rep index 2, COND_OwnerOnly, push based). IsInitialized is CPF_Net
// (slot 84 0x144717af0, the UHT-generated ValidateGeneratedRepEnums, names it) but shipping never registers it.
void UA2PlayerQuestComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UA2PlayerQuestComponent, QuestProgression);
	DOREPLIFETIME(UA2PlayerQuestComponent, bIsInitialized);
	Super::GetLifetimeReplicatedProps(OutLifetimeProps); // UActorComponent 0x14370a370
	FDoRepLifetimeParams Params;
	Params.Condition = COND_OwnerOnly;
	Params.bIsPushBased = true;
	DOREPLIFETIME_WITH_PARAMS_FAST(UA2PlayerQuestComponent, QuestProgression, Params);
}

// native thunk 0x144717dc0, impl 0x144711a80
void UA2PlayerQuestComponent::Client_SetQuests_Implementation(const FAAQuestBundle& FullTable, bool IsRemoving)
{
	UWorld* World = GetWorld();
	UClientProgression* ClientProgression = World ? World->GetSubsystem<UClientProgression>() : nullptr; // 0x144702b00
	if (!IsValid(ClientProgression))
	{
		// log record 0x14802E5C8[22284]
		UE_LOG(LogA2Progression, Error, TEXT("UA2PlayerQuestComponent::Client_SetQuests: failed to get client progression for %s."), *GetName());
		return;
	}
	ClientProgression->AddQuestBundle(FullTable, IsRemoving); // 0x144691880[22284] on the interface subobject
	if (ClientProgression->QuestInstance.bIsInitialized) // +0x3D9
	{
		for (const FAAQuestEntry& Entry : FullTable.Table.Entries)
		{
			ClientProgression->MarkQuestProgressDirty(ClientProgression->QuestInstance, Entry.ID);
		}
		for (const FGuid& Root : ClientProgression->RootQuests)
		{
			ClientProgression->MarkQuestProgressDirty(ClientProgression->QuestInstance, Root);
		}
		ClientProgression->UpdateQuestInstance(ClientProgression->QuestInstance, true, false, TSet<FGuid>());
		ClientProgression->OnQuestProgressionUpdated.Broadcast(ClientProgression->QuestInstance); // 0x1446888f0[22284]
	}
}

// native thunk 0x144719210, impl 0x14470d8a0
void UA2PlayerQuestComponent::OnRep_QuestProgression() const
{
	UWorld* World = GetWorld();
	if (!World || !bIsClientProgressionComponent) // +0xF8
	{
		return;
	}
	if (UClientProgression* ClientProgression = World->GetSubsystem<UClientProgression>()) // 0x144702b00
	{
		ClientProgression->ApplyQuestProgression(QuestProgression); // 0x14470ca30
	}
	else
	{
		// log record 0x1480f0248
		UE_LOG(LogA2Progression, Error, TEXT("UA2PlayerQuestComponent::OnRep_QuestProgression: Could not get client progression."));
	}
}

// native thunk 0x144719260, impl 0x1447116f0
void UA2PlayerQuestComponent::Server_ClearProgress_Implementation(const FGuid& QuestID)
{
	if (UWorld* World = GetWorld())
	{
		if (UServerProgression* Server = World->GetSubsystem<UServerProgression>()) // 0x144702c80
		{
			Server->ClearProgress(Cast<APawn>(GetOwner()), QuestID); // 0x144707b60
		}
	}
}

// native thunk 0x1447192f0
void UA2PlayerQuestComponent::Server_SetCompletionTime_Implementation(const FGuid& QuestID, uint64 TimespanTicks)
{

	// impl 0x144711780 (slot 152)
	if (UWorld* World = GetWorld())
	{
		if (UServerProgression* Server = World->GetSubsystem<UServerProgression>()) // 0x144702c80
		{
			Server->SetCompletionTime(Cast<APawn>(GetOwner()), QuestID, TimespanTicks); // 0x144712580
		}
	}
}

// native thunk 0x1447193d0, impl 0x144711820 (slot 153)
void UA2PlayerQuestComponent::Server_SetProgress_Implementation(const FGuid& QuestID, const uint8 Progress)
{
	if (UWorld* World = GetWorld())
	{
		if (UServerProgression* Server = World->GetSubsystem<UServerProgression>())
		{
			Server->SetProgress(Cast<APawn>(GetOwner()), QuestID, Progress); // 0x144712d10
		}
	}
}

// native thunk 0x1447194b0, impl 0x144711950
void UA2PlayerQuestComponent::Server_SetQuestProgressionAndInitializeQuests_Implementation(const FA2QuestProgression& Progression)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}
	if (UServerProgression* Server = World->GetSubsystem<UServerProgression>())
	{
		Server->InitializePlayerQuests(this, Progression); // 0x14470ba40
	}
	else
	{
		// log record 0x1480f0370, verbosity Warning
		UE_LOG(LogA2Progression, Warning, TEXT("UA2PlayerQuestComponent::InitializeQuests failed to get server progression."));
	}
}

// native thunk 0x144719570, impl 0x1447119e0 (slot 155)
void UA2PlayerQuestComponent::Server_SetQuests_Implementation(const FAAQuestBundle& FullTable, bool IsRemoving)
{
	if (UWorld* World = GetWorld())
	{
		if (UServerProgression* Server = World->GetSubsystem<UServerProgression>())
		{
			Server->SetQuests(Cast<APawn>(GetOwner()), FullTable, IsRemoving); // 0x144714ff0
		}
	}
}

// native thunk 0x144719800
void UA2PlayerQuestComponent::Server_SetTransmissionEchoCollected_Implementation(const FGuid& EchoSeriesID, const int32 EchoSeriesValue)
{

	// impl 0x144711a80 (slot 154)
	if (UWorld* World = GetWorld())
	{
		if (UServerProgression* Server = World->GetSubsystem<UServerProgression>()) // 0x144702c80
		{
			Server->SetTransmissionEchoCollected(Cast<APawn>(GetOwner()), EchoSeriesID, EchoSeriesValue); // 0x1447153c0
		}
	}
}

// native thunk 0x1447198e0, impl 0x144711b20
void UA2PlayerQuestComponent::Server_TurnInQuests_Implementation(const TArray<FGuid>& OptionalRewardQuests)
{
	UWorld* World = GetWorld();
	UServerProgression* Server = World ? World->GetSubsystem<UServerProgression>() : nullptr;
	if (!Server)
	{
		return;
	}
	TSet<FGuid> TargetQuests(OptionalRewardQuests); // 0x144711b20..0x1446905c0[22284] (inlined TSet build)
	Server->TurnInQuests(Cast<APawn>(GetOwner()) /* 0x144702ab0 */, TargetQuests); // 0x1447170b0
}


// 0x14468c710[22284]
void UA2PlayerQuestComponent::ReplicateQuestProgression()
{
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerQuestComponent, QuestProgression, this); // 0x141e31d10, rep index 2
	const ENetMode NetMode = GetNetMode(); // 0x1437cc720
	if (NetMode == NM_Standalone || NetMode == NM_ListenServer)
	{
		OnRep_QuestProgression();
	}
}
// 0x144714f70
void UA2PlayerQuestComponent::CacheAndSendQuestProgression(const FA2QuestProgression& Progression)
{
	bHasCachedQuestProgression = true;
	CachedQuestProgression = Progression;
	Server_SetQuestProgressionAndInitializeQuests(Progression);
}
// 0x1447108e0
void UA2PlayerQuestComponent::ResetQuests()
{
	if (GetWorld())
	{
		if (USandboxStatsStore* StatsStore = GetWorld()->GetSubsystem<USandboxStatsStore>()) // 0x144702c00
		{
			StatsStore->Events.Empty();
			StatsStore->Totals.Empty();
			StatsStore->SortedTotals.Empty();
			StatsStore->SaveStats(); // 0x144711460
		}
		Server_SetQuestProgressionAndInitializeQuests(FA2QuestProgression()); // UHT caller 0x144690190[22284]
	}
}
// ctor 0x1447030c0 (shipping; UActorComponent() first)
UA2PlayerQuestComponent::UA2PlayerQuestComponent()
{
	PrimaryComponentTick.bCanEverTick = false;          // byte +0x42 &= 0xF9
	PrimaryComponentTick.bStartWithTickEnabled = false;
	SetIsReplicatedByDefault(true);                     // 0x1437183b0(this, 1)
}