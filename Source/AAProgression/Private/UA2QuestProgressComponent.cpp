// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x144707430): owned function CHANGED since CL 22284 (0x1446885b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14468a540); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14470d2a0): cited-game function CHANGED since CL 22284 (0x14468d070); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144691070); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144712580): cited-game function CHANGED since CL 22284 (0x1446910d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446915a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144691710); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144718600): owned function CHANGED since CL 22284 (0x1446950b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144718630): owned function CHANGED since CL 22284 (0x1446951d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x144695240); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x144695253); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x144695260); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144719d70): owned function CHANGED since CL 22284 (0x144696540); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144719e40): owned function CHANGED since CL 22284 (0x144696760); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144719f10): owned function CHANGED since CL 22284 (0x144696980); re-reconstruct from the 31419 binary
// NOTE: Done: GetProgressOnLocalClient (thunk 0x144718600, A2QuestProgressComponent.cpp:83), OnQuestProgressionUpdated (impl 0x14470d2a0),
// NOTE:   SetQuestID (inlined in thunk 0x144719f10). Partial: GetProgressOnServerForPawn (invalid-pawn log done, A2QuestProgressComponent.cpp:91;
// NOTE:   server lookup done). Done: SetProgressFromLocalClient (impl 0x1446915a0[22284]). Done: SetProgressFromServer (impl 0x144691710[22284]). Left: BeginPlay 0x144707430,
// NOTE:   EndPlay 0x1447094a0 (decomp in C:\RE\A2\decomp\virtuals\AAProgression__UA2QuestProgressComponent.c).
#include "UA2QuestProgressComponent.h"
#include "UClientProgression.h"
#include "UServerProgression.h"
#include "UA2PlayerQuestComponent.h"
#include "UA2GlyphMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Pawn.h"

// native thunk 0x144718600
uint8 UA2QuestProgressComponent::GetProgressOnLocalClient() const
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	return {};
}

// native thunk 0x144718630 (body inlined)
uint8 UA2QuestProgressComponent::GetProgressOnServerForPawn(APawn* Pawn) const
{
	// 0x144695240[22284]..0x144695253[22284]: Pawn null test + ObjectFlags RF_MirroredGarbage (0x40000000) = UE 5.4's inlined IsValid() exactly.
	if (!IsValid(Pawn))
	{
		// log record 0x14802ebe8[22284], category 0x149d24120 (LogA2Progression), verbosity Error
		UE_LOG(LogA2Progression, Error, TEXT("%s, %s cannot get progress, input pawn is invalid."), *GetNameSafe(GetOwner()), *GetNameSafe(this));
		return 0;
	}
	// 0x144695260[22284]..: Server = Pawn->GetWorld()->GetSubsystem<UServerProgression>(); PawnMapping (+0x260) probed only when non-empty; the
	// component's QuestProgression.Quests (+0x128) searched by ID (0x14468a540[22284]) and the entry's Progress (+0x10) returned. Otherwise 0.
	if (UServerProgression* Server = Pawn->GetWorld()->GetSubsystem<UServerProgression>())
	{
		if (const TObjectPtr<UA2PlayerQuestComponent>* Found = Server->PawnMapping.Find(Pawn))
		{
			if (const UA2PlayerQuestComponent* Component = *Found)
			{
				for (const FA2QuestStorage& Quest : Component->QuestProgression.Quests)
				{
					if (Quest.ID == QuestID)
					{
						return Quest.Progress;
					}
				}
			}
		}
	}
	return 0;
}

// native thunk 0x144719120, impl 0x14470d2a0
void UA2QuestProgressComponent::OnQuestProgressionUpdated(const FAAPlayerQuestInstance& QuestProgression)
{
	if (QuestProgression.CalculatedState.Contains(QuestID))
	{
		OnLocalQuestUpdated.Broadcast(QuestProgression.CalculatedState[QuestID]);
	}
}

// native thunk 0x144719d70, impl 0x1446915a0[22284]
void UA2QuestProgressComponent::SetProgressFromLocalClient(APawn* Pawn, const uint8 Progress) const
{
	if (IsValid(Pawn) && GetWorld() != nullptr) // null + RF_MirroredGarbage test, then the component's world (+0xA0 or 0x14370bda0)
	{
		if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>()) // 0x144702b00
		{
			// 0x144691070[22284] = UClientProgression::SetProgress (PlayerQuestComponent->Server_SetProgress); 0 means DefaultProgress (+0xB8).
			ClientProgression->SetProgress(QuestID, Progress != 0 ? Progress : DefaultProgress);
		}
		return;
	}
	// log record 0x14808ED18[22284] (line 178), LogA2Progression Error
	UE_LOG(LogA2Progression, Error, TEXT("%s, %s cannot set progress, input pawn or world is invalid."), *GetNameSafe(GetOwner()), *GetNameSafe(this));
}

// native thunk 0x144719e40, impl 0x144691710[22284]
void UA2QuestProgressComponent::SetProgressFromServer(APawn* Pawn, const uint8 Progress) const
{
	if (IsValid(Pawn) && GetWorld() != nullptr)
	{
		if (UServerProgression* Server = GetWorld()->GetSubsystem<UServerProgression>()) // 0x144702c80
		{
			Server->SetProgress(Pawn, QuestID, Progress != 0 ? Progress : DefaultProgress); // 0x144712580
		}
		return;
	}
	// log record 0x14802EC78[22284], LogA2Progression Error
	UE_LOG(LogA2Progression, Error, TEXT("%s, %s cannot set progress, input pawn or world is invalid."), *GetNameSafe(GetOwner()), *GetNameSafe(this));
}

// native thunk 0x144719f10 (body inlined)
void UA2QuestProgressComponent::SetQuestID(const FGuid& Guid)
{
	if (UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>())
	{
		if (AActor* Owner = GetOwner())
		{
			if (UA2GlyphMeshComponent* Glyph = Owner->FindComponentByClass<UA2GlyphMeshComponent>()) // 0x1434f7b60 + inlined Cast
			{
				ClientProgression->UnregisterGlyphMeshComponent(QuestID); // old ID
				ClientProgression->RegisterGlyphMeshComponent(Guid, Glyph);
			}
		}
		QuestID = Guid;
		if (const FAARuntimeQuestState* State = ClientProgression->QuestInstance.CalculatedState.Find(QuestID)) // +0x2E0
		{
			OnLocalQuestUpdated.Broadcast(*State);
		}
	}
}

// ctor 0x1447031a0 (shipping; UActorComponent() first)
UA2QuestProgressComponent::UA2QuestProgressComponent()
{
	PrimaryComponentTick.bCanEverTick = false;          // byte +0x42 &= 0xF9
	PrimaryComponentTick.bStartWithTickEnabled = false;
	DefaultProgress = 0xFF; // +0xB8 = -1
}


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// native thunk 0x144718600
uint8 UA2QuestProgressComponent::GetProgressOnLocalClient() const
{
	if (GetWorld())
	{
		UClientProgression* ClientProgression = GetWorld()->GetSubsystem<UClientProgression>(); // 0x144702b00
		if (ClientProgression && ClientProgression->PlayerQuestComponent && ClientProgression->PlayerQuestComponent->IsInitialized)
		{
			for (const FA2QuestStorage& Quest : ClientProgression->PlayerQuestComponent->QuestProgression.Quests)
			{
				if (Quest.ID == QuestID)
				{
					return Quest.Progress;
				}
			}
		}
		UE_LOG(LogA2Progression, Warning, TEXT("UA2QuestProgressComponent::GetProgressOnLocalClient: Could not get quest progress."));
	}
	return 0;
}
#endif // CL 22284 reference (stubbed)
