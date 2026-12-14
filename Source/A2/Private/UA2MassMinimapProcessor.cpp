#include "UA2MassMinimapProcessor.h"
#include "MassExecutionContext.h"
#include "MassEntityManager.h"
#include "UA2MassLocalPlayerProcessor.h"

// 0x14542f680
UA2MassMinimapProcessor::UA2MassMinimapProcessor()
	: EntityQuery(*this)
{
	ExecutionOrder.ExecuteInGroup = GetClass()->GetFName();
	ExecutionOrder.ExecuteAfter.Add(UA2MassLocalPlayerProcessor::StaticClass()->GetFName());
	bRequiresGameThreadExecution = true;
	bAutoRegisterWithProcessingPhases = false;
}

// slot 95, 0x14543b760
void UA2MassMinimapProcessor::ConfigureQueries()
{
	EntityQuery.AddRequirement<FA2PlayerTransformsFragment>(EMassFragmentAccess::ReadOnly); // 0x1454247c0
	EntityQuery.AddRequirement<FA2PlayerCosmeticsFragment>(EMassFragmentAccess::ReadOnly);  // 0x145424600
	EntityQuery.AddRequirement<FA2PlayerStateFragment>(EMassFragmentAccess::ReadOnly);      // inlined, RequiredAllFragments 0x145425990
}

// slot 96, 0x14543e4e0
void UA2MassMinimapProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
	// TODO(ida31419 0x14543e4e0): UA2MinimapSubsystem (0x145425750) entry reset, then EntityQuery.ForEachEntityChunk with the chunk lambda
	// 0x145430d30 -> 0x145431ea0 (transforms / cosmetics / state views); the subsystem layout is not reconstructed yet.
}

