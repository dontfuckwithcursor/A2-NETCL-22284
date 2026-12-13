// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1454b4040): cited-game function CHANGED since CL 22284 (0x14541b290); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: mc helper #22: ctor 0x14542f5d0 (ictor 0x1453264a0), ConfigureQueries 0x14543b720, Execute 0x14543e460 and its chunk
// NOTE:   lambda 0x1454306e0 (invoker 0x145439220) are reconstructed. Dtor (slot 0, 0x145327610) is the implicit one.
// NOTE: mc helper #23: the per-entity call 0x1454b4040 is now UA2PlayerEntity::UpdateGrabChainDiscDebuff (grab-chain disc debuff,
// NOTE:   log "Found disc in grab chain, applying debuff!" A2PlayerEntity.cpp:615); its two debuff calls are still open on the UA2PlayerEntity side.
// NOTE: Findings: 0x145425840 = type-bit index of FA2MassLocalPlayerTag (RequiredAllTags, query +0x40).
#include "UA2MassLocalPlayerProcessor.h"
#include "UA2MassRemotePlayerProcessor.h"
#include "UA2PlayerEntity.h"
#include "MassExecutionContext.h"
#include "MassEntityManager.h"

// shipping 0x14542f5d0
UA2MassLocalPlayerProcessor::UA2MassLocalPlayerProcessor()
	: EntityQuery(*this)
{
	ExecutionOrder.ExecuteInGroup = GetClass()->GetFName();
	ExecutionOrder.ExecuteAfter.Add(UA2MassRemotePlayerProcessor::StaticClass()->GetFName());
	bRequiresGameThreadExecution = true;
	bAutoRegisterWithProcessingPhases = false;

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
	static_assert(STRUCT_OFFSET(UA2MassLocalPlayerProcessor, EntityQuery) == 0x360, "shipping +0x360");
	static_assert(sizeof(UA2MassLocalPlayerProcessor) == 0x600, "UA2MassLocalPlayerProcessor shipping size 0x600");
#endif
}

// shipping 0x14543b720
void UA2MassLocalPlayerProcessor::ConfigureQueries()
{
	EntityQuery.AddRequirement<FA2EntityFragment>(EMassFragmentAccess::ReadWrite); // 0x145424520
	EntityQuery.AddTagRequirement<FA2MassLocalPlayerTag>(EMassFragmentPresence::All);
}

// shipping 0x14543e460
void UA2MassLocalPlayerProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
	// chunk lambda 0x1454306e0
	EntityQuery.ForEachEntityChunk(EntityManager, Context, [this](FMassExecutionContext& ChunkContext)
	{
		const int32 NumEntities = ChunkContext.GetNumEntities();
		const TArrayView<FA2EntityFragment> EntityFragments = ChunkContext.GetMutableFragmentView<FA2EntityFragment>();
		for (int32 Index = 0; Index < NumEntities; ++Index)
		{
			UActorComponent* EntityComp = EntityFragments[Index].EntityComp;
			if (!IsValid(EntityComp))
			{
				continue;
			}
			if (UA2PlayerEntity* Entity = Cast<UA2PlayerEntity>(EntityComp))
			{
				Entity->UpdateGrabChainDiscDebuff(); // 0x1454b4040 (mc helper #23)
			}
		}
	});
}
