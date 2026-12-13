// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1454427f0): owned function CHANGED since CL 22284 (0x1453ee140); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f2e90); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145404120); re-reconstruct from the 31419 binary
// NOTE: No UFUNCTIONs. decomp/virtuals is wrong here (the ctor was inlined; the real vtable is 0x14855b420).
// NOTE: Done (bin1c): slot 88 Initialize 0x1454427f0, slot 89 Deinitialize 0x14543cae0 (neither calls Super in shipping).
// NOTE: Findings: 0x14521af80 = UWorld::GetSubsystem<UAxMassEntitySystem>; 0x14544c440 = remove every processor whose Outer is
// NOTE:   this subsystem (reverse RemoveAt loop).
// NOTE: mc helper #23: +0x30 is TArray<UA2PlayerEntity*> PlayerEntities; Register/UnregisterPlayerEntity 0x1453f2e90[22284] / 0x145404120[22284] (folded bodies).
#include "UA2PlayerEntitySubsystem.h"
#include "UAxMassEntitySystem.h"
#include "MassProcessor.h"
#include "UA2MassFrequentDataProcessor.h"
#include "UA2MassRemotePlayerProcessor.h"
#include "UA2MassLocalPlayerProcessor.h"
#include "UA2MassApplyRenderDataProcessor.h"
#include "Engine/World.h"

// slot 88, shipping 0x1454427f0
void UA2PlayerEntitySubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	UAxMassEntitySystem* AAMass = UWorld::GetSubsystem<UAxMassEntitySystem>(GetWorld());
	AAMass->PrePhysicsProcessors.Add(NewObject<UA2MassFrequentDataProcessor>(this));
	AAMass->PostPhysicsProcessors.Add(NewObject<UA2MassRemotePlayerProcessor>(this));
	if ((GetWorld() && GetWorld()->GetNetMode() == NM_Client) || (GetWorld() && GetWorld()->GetNetMode() == NM_Standalone))
	{
		AAMass->PostPhysicsProcessors.Add(NewObject<UA2MassLocalPlayerProcessor>(this));
		AAMass->PostPhysicsProcessors.Add(NewObject<UA2MassApplyRenderDataProcessor>(this));
	}
}

// shipping 0x14544c440 (inlined twice into Deinitialize)
static void RemoveProcessorsOwnedBy(UObject* Owner, TArray<TObjectPtr<UMassProcessor>>& Processors)
{
	for (int32 Index = Processors.Num() - 1; Index >= 0; --Index)
	{
		UMassProcessor* Processor = Processors[Index];
		if (Processor && Processor->GetOuter() == Owner)
		{
			Processors.RemoveAt(Index);
		}
	}
}

// shipping 0x1453f2e90[22284] (COMDAT-folded with UA2AudioSubsystem::RegisterSoundComponent / UA2ReplaySystem::RegisterPlayer:
// ++Num, ResizeGrow when over Max, store at the end; no uniqueness check). mc helper #23.
void UA2PlayerEntitySubsystem::RegisterPlayerEntity(UA2PlayerEntity* PlayerEntity)
{
	PlayerEntities.Add(PlayerEntity);
}

// shipping 0x145404120[22284] (folded: stable compaction removing every element == PlayerEntity = TArray::Remove). mc helper #23.
void UA2PlayerEntitySubsystem::UnregisterPlayerEntity(UA2PlayerEntity* PlayerEntity)
{
	PlayerEntities.Remove(PlayerEntity);
}

// slot 89, shipping 0x14543cae0
void UA2PlayerEntitySubsystem::Deinitialize()
{
	if (UAxMassEntitySystem* AAMass = UWorld::GetSubsystem<UAxMassEntitySystem>(GetWorld()))
	{
		RemoveProcessorsOwnedBy(this, AAMass->PrePhysicsProcessors);
		RemoveProcessorsOwnedBy(this, AAMass->PostPhysicsProcessors);
	}
}
