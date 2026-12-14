#include "UA2MassMinableMinerProcessor.h"
#include "MassExecutionContext.h"
#include "MassEntityManager.h"

// 0x145462690
UA2MassMinableMinerProcessor::UA2MassMinableMinerProcessor()
{
	bAutoRegisterWithProcessingPhases = false;
}

// slot 95, 0x145473b10
void UA2MassMinableMinerProcessor::ConfigureQueries()
{
	EntityQuery.AddRequirement<FA2MassMinableFragment>(EMassFragmentAccess::ReadWrite); // 0x145460970
	EntityQuery.AddTagRequirement<FA2MassMinableIsVisible>(EMassFragmentPresence::All);   // 0x145461760, RequiredAllTags
	EntityQuery.AddTagRequirement<FA2MassMinableIsFloating>(EMassFragmentPresence::None); // 0x1454616c0, RequiredNoneTags
}

// slot 96, 0x145477dd0
void UA2MassMinableMinerProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
	// TODO(ida31419 0x145477dd0): body pending
}

