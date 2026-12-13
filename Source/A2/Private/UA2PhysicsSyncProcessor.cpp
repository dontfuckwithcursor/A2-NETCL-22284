// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1454689e0): cited-game function CHANGED since CL 22284 (0x14540ecd0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: mc helper #22: complete. ctor 0x145466370 (ictor 0x1453265c0), ConfigureQueries 0x145473bb0, Execute 0x145478330
// NOTE:   with its chunk lambda 0x1454689e0 (TFunction invoker 0x145470500). Dtor (slot 0, 0x145327a30) is the implicit one.
// NOTE: Findings: the lambda ticks each fragment's UA2PhysicsSync via UActorComponent::TickComponent (slot 121, +0x3C8) with
// NOTE:   (Context.GetDeltaTimeSeconds(), LEVELTICK_All, nullptr). 0x145461800 / 0x145461870 = type-bit index of
// NOTE:   FA2PhysicsSyncFragment / FA2PhysicsSyncTickDisabledTag (RequiredAllFragments +0xA0, RequiredNoneTags +0x80).
#include "UA2PhysicsSyncProcessor.h"
#include "UA2PhysicsSync.h"
#include "MassExecutionContext.h"
#include "MassEntityManager.h"

// shipping 0x145466370
UA2PhysicsSyncProcessor::UA2PhysicsSyncProcessor()
	: EntityQuery(*this)
{
	ExecutionOrder.ExecuteInGroup = GetClass()->GetFName();
	bRequiresGameThreadExecution = true;
	bAutoRegisterWithProcessingPhases = false;

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
	static_assert(STRUCT_OFFSET(UA2PhysicsSyncProcessor, EntityQuery) == 0x360, "shipping +0x360");
	static_assert(sizeof(UA2PhysicsSyncProcessor) == 0x600, "UA2PhysicsSyncProcessor shipping size 0x600");
#endif
}

// shipping 0x145473bb0 (AddRequirement<FA2PhysicsSyncFragment> inlined)
void UA2PhysicsSyncProcessor::ConfigureQueries()
{
	EntityQuery.AddRequirement<FA2PhysicsSyncFragment>(EMassFragmentAccess::ReadWrite);
	EntityQuery.AddTagRequirement<FA2PhysicsSyncTickDisabledTag>(EMassFragmentPresence::None);
}

// shipping 0x145478330
void UA2PhysicsSyncProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
	// chunk lambda 0x1454689e0
	EntityQuery.ForEachEntityChunk(EntityManager, Context, [this](FMassExecutionContext& ChunkContext)
	{
		const int32 NumEntities = ChunkContext.GetNumEntities();
		const float DeltaTime = ChunkContext.GetDeltaTimeSeconds();
		const TArrayView<FA2PhysicsSyncFragment> SyncFragments = ChunkContext.GetMutableFragmentView<FA2PhysicsSyncFragment>();
		for (int32 Index = 0; Index < NumEntities; ++Index)
		{
			if (UA2PhysicsSync* Sync = SyncFragments[Index].Component)
			{
				Sync->TickComponent(DeltaTime, LEVELTICK_All, nullptr);
			}
		}
	});
}
