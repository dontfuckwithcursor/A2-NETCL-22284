// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145431360): cited-game function CHANGED since CL 22284 (0x1453db020); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453db122); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145431b20): cited-game function CHANGED since CL 22284 (0x1453db380); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14543e2c0): owned function CHANGED since CL 22284 (0x1453e8f00); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454b3c90): cited-game function CHANGED since CL 22284 (0x14541ae90); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454deeb0): cited-game function CHANGED since CL 22284 (0x14544ba30); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: mc helper #22: ctor 0x14542f560 (ictor 0x145326490), ConfigureQueries 0x14543b6b0, Execute 0x14543e2c0 with its two
// NOTE:   chunk lambdas 0x145431360 (invoker 0x145439280) and 0x145431b20 (parallel, invoker 0x1454392a0) are reconstructed.
// NOTE:   Dtor (slot 0, 0x1453275a0) is the implicit one.
// NOTE: mc helper #23: per-entity helpers wired: 0x1454deeb0 = UA2PlayerEntity::CopyReplicatedFrequentDataToFragment (the float WorldTime
// NOTE:   capture is widened to double at the call, cvtps2pd 0x1453db122[22284]), 0x1454b3c90 = static UA2PlayerEntity::UpdateExtrapolatedTransforms.
#include "UA2MassFrequentDataProcessor.h"
#include "UA2PlayerEntity.h"
#include "AVRPawn.h"
#include "MassExecutionContext.h"
#include "MassEntityManager.h"
#include "Engine/World.h"

// shipping 0x14542f560
UA2MassFrequentDataProcessor::UA2MassFrequentDataProcessor()
	: EntityQuery(*this)
{
	ExecutionOrder.ExecuteInGroup = GetClass()->GetFName();
	bRequiresGameThreadExecution = true;
	bAutoRegisterWithProcessingPhases = false;

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
	static_assert(STRUCT_OFFSET(UA2MassFrequentDataProcessor, EntityQuery) == 0x360, "shipping +0x360");
	static_assert(sizeof(UA2MassFrequentDataProcessor) == 0x600, "UA2MassFrequentDataProcessor shipping size 0x600");
#endif
}

// shipping 0x14543b6b0 (same body as UA2MassRemotePlayerProcessor::ConfigureQueries; ICF-folded)
void UA2MassFrequentDataProcessor::ConfigureQueries()
{
	EntityQuery.AddRequirement<FA2EntityFragment>(EMassFragmentAccess::ReadWrite); // 0x145424520
	EntityQuery.AddRequirement<FA2PlayerTransformsFragment>(EMassFragmentAccess::ReadWrite); // 0x1454247c0
	EntityQuery.AddRequirement<FA2PlayerReplicatedDataFragment>(EMassFragmentAccess::ReadWrite); // 0x1454246e0
	EntityQuery.AddTagRequirement<FA2MassLocalPlayerTag>(EMassFragmentPresence::None);
}

// shipping 0x14543e2c0
void UA2MassFrequentDataProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
	UWorld* World = GetWorld(); // first call; the result is unused in shipping
	(void)World;
	const float WorldTime = GetWorld()->TimeSeconds;
	double ServerWorldTime = 0.0;
	if (AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld())) // impl 0x1455b2040
	{
		ServerWorldTime = LocalPawn->GetServerWorldTime(); // 0x1455b35f0
	}

	// chunk lambda 0x145431360
	EntityQuery.ForEachEntityChunk(EntityManager, Context, [this, ServerWorldTime, WorldTime](FMassExecutionContext& ChunkContext)
	{
		const int32 NumEntities = ChunkContext.GetNumEntities();
		const TArrayView<FA2EntityFragment> EntityFragments = ChunkContext.GetMutableFragmentView<FA2EntityFragment>();
		const TArrayView<FA2PlayerTransformsFragment> TransformFragments = ChunkContext.GetMutableFragmentView<FA2PlayerTransformsFragment>(); // unused in shipping
		(void)TransformFragments;
		const TArrayView<FA2PlayerReplicatedDataFragment> ReplicatedDataFragments = ChunkContext.GetMutableFragmentView<FA2PlayerReplicatedDataFragment>();
		for (int32 Index = 0; Index < NumEntities; ++Index)
		{
			UActorComponent* EntityComp = EntityFragments[Index].EntityComp;
			if (!IsValid(EntityComp))
			{
				continue;
			}
			if (UA2PlayerEntity* Entity = Cast<UA2PlayerEntity>(EntityComp))
			{
				Entity->CopyReplicatedFrequentDataToFragment(ReplicatedDataFragments[Index], WorldTime); // 0x1454deeb0 (mc helper #23)
			}
		}
	});

	// chunk lambda 0x145431b20, forced parallel
	EntityQuery.ParallelForEachEntityChunk(EntityManager, Context, [this, ServerWorldTime](FMassExecutionContext& ChunkContext)
	{
		const int32 NumEntities = ChunkContext.GetNumEntities();
		const TArrayView<FA2EntityFragment> EntityFragments = ChunkContext.GetMutableFragmentView<FA2EntityFragment>(); // unused in shipping
		(void)EntityFragments;
		const TArrayView<FA2PlayerTransformsFragment> TransformFragments = ChunkContext.GetMutableFragmentView<FA2PlayerTransformsFragment>();
		const TArrayView<FA2PlayerReplicatedDataFragment> ReplicatedDataFragments = ChunkContext.GetMutableFragmentView<FA2PlayerReplicatedDataFragment>();
		for (int32 Index = 0; Index < NumEntities; ++Index)
		{
			UA2PlayerEntity::UpdateExtrapolatedTransforms(TransformFragments[Index], ReplicatedDataFragments[Index], ServerWorldTime); // 0x1454b3c90 (mc helper #23)
		}
	}, FMassEntityQuery::ForceParallelExecution);
}
