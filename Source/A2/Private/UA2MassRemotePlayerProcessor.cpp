// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145431490): cited-game function CHANGED since CL 22284 (0x1453db150); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453db200); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145431c00): cited-game function CHANGED since CL 22284 (0x1453db460); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454b4200): cited-game function CHANGED since CL 22284 (0x14541b480); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: mc helper #22: ctor 0x14542f740 (ictor 0x145326510), ConfigureQueries 0x14543b6b0, Execute 0x14543e640 with its two
// NOTE:   chunk lambdas 0x145431490 (parallel, invoker 0x145439290) and 0x145431c00 (invoker 0x1454392b0) are reconstructed.
// NOTE:   Dtor (slot 0, 0x145327740) is the implicit one.
// NOTE: mc helper #34: per-entity calls wired. Lambda 0x145431490 calls 0x1454b47b0 = UA2PlayerEntity::UpdateUnclimbedRemoteTransforms
// NOTE:   unconditionally (call 0x1453db200[22284]). Lambda 0x145431c00 runs IsClimbDriven 0x1454c5d20 -> UpdateClimbDrivenRemoteTransforms 0x1454b4200.
// NOTE:   Both callees also check the gate themselves.
// NOTE: Findings: 0x14543b6b0 is shared by Remote and FrequentData ConfigureQueries (identical bodies).
#include "UA2MassRemotePlayerProcessor.h"
#include "UA2PlayerEntity.h"
#include "MassExecutionContext.h"
#include "MassEntityManager.h"
#include "Engine/World.h"

// shipping 0x14542f740
UA2MassRemotePlayerProcessor::UA2MassRemotePlayerProcessor()
	: EntityQuery(*this)
{
	ExecutionOrder.ExecuteInGroup = GetClass()->GetFName();
	bRequiresGameThreadExecution = true;
	bAutoRegisterWithProcessingPhases = false;

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
	static_assert(STRUCT_OFFSET(UA2MassRemotePlayerProcessor, EntityQuery) == 0x360, "shipping +0x360");
	static_assert(sizeof(UA2MassRemotePlayerProcessor) == 0x600, "UA2MassRemotePlayerProcessor shipping size 0x600");
#endif
}

// shipping 0x14543b6b0
void UA2MassRemotePlayerProcessor::ConfigureQueries()
{
	EntityQuery.AddRequirement<FA2EntityFragment>(EMassFragmentAccess::ReadWrite); // 0x145424520
	EntityQuery.AddRequirement<FA2PlayerTransformsFragment>(EMassFragmentAccess::ReadWrite); // 0x1454247c0
	EntityQuery.AddRequirement<FA2PlayerReplicatedDataFragment>(EMassFragmentAccess::ReadWrite); // 0x1454246e0
	EntityQuery.AddTagRequirement<FA2MassLocalPlayerTag>(EMassFragmentPresence::None);
}

// shipping 0x14543e640
void UA2MassRemotePlayerProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
	const float DeltaTime = Context.GetDeltaTimeSeconds();
	const double TimeSeconds = GetWorld()->TimeSeconds;
	UWorld* World = GetWorld(); // second call; the result is unused in shipping
	(void)World;

	// chunk lambda 0x145431490, forced parallel
	EntityQuery.ParallelForEachEntityChunk(EntityManager, Context, [this, DeltaTime, TimeSeconds](FMassExecutionContext& ChunkContext)
	{
		const int32 NumEntities = ChunkContext.GetNumEntities();
		const TArrayView<FA2PlayerTransformsFragment> TransformFragments = ChunkContext.GetMutableFragmentView<FA2PlayerTransformsFragment>();
		const TArrayView<FA2PlayerReplicatedDataFragment> ReplicatedDataFragments = ChunkContext.GetMutableFragmentView<FA2PlayerReplicatedDataFragment>();
		for (int32 Index = 0; Index < NumEntities; ++Index)
		{
			UA2PlayerEntity::UpdateUnclimbedRemoteTransforms(TransformFragments[Index], DeltaTime, TimeSeconds, ReplicatedDataFragments[Index]); // 0x1454b47b0
		}
	}, FMassEntityQuery::ForceParallelExecution);

	// chunk lambda 0x145431c00
	EntityQuery.ForEachEntityChunk(EntityManager, Context, [this, DeltaTime, TimeSeconds](FMassExecutionContext& ChunkContext)
	{
		const int32 NumEntities = ChunkContext.GetNumEntities();
		const TArrayView<FA2EntityFragment> EntityFragments = ChunkContext.GetMutableFragmentView<FA2EntityFragment>(); // unused in shipping
		(void)EntityFragments;
		const TArrayView<FA2PlayerTransformsFragment> TransformFragments = ChunkContext.GetMutableFragmentView<FA2PlayerTransformsFragment>();
		const TArrayView<FA2PlayerReplicatedDataFragment> ReplicatedDataFragments = ChunkContext.GetMutableFragmentView<FA2PlayerReplicatedDataFragment>();
		for (int32 Index = 0; Index < NumEntities; ++Index)
		{
			if (UA2PlayerEntity::IsClimbDriven(TransformFragments[Index], ReplicatedDataFragments[Index])) // 0x1454c5d20
			{
				UA2PlayerEntity::UpdateClimbDrivenRemoteTransforms(TransformFragments[Index], DeltaTime, TimeSeconds, ReplicatedDataFragments[Index]); // 0x1454b4200
			}
		}
	});
}
