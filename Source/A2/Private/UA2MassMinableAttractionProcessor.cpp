#include "UA2MassMinableAttractionProcessor.h"
#include "MassExecutionContext.h"
#include "MassEntityManager.h"

// 0x145462610: UAxMassProcessorBase() (UMassProcessor() + EntityQuery(*this) at +0xC0), then +0x58 = 0.
UA2MassMinableAttractionProcessor::UA2MassMinableAttractionProcessor()
{
	bAutoRegisterWithProcessingPhases = false;
}

// slot 95, 0x145473ad0: the base EntityQuery (+0xC0).
void UA2MassMinableAttractionProcessor::ConfigureQueries()
{
	EntityQuery.AddRequirement<FA2MassMinableFragment>(EMassFragmentAccess::ReadWrite); // 0x145460970
	EntityQuery.AddTagRequirement<FA2MassMinableIsFloating>(EMassFragmentPresence::All); // tag index 0x1454616c0, RequiredAllTags (+0x100)
}

// slot 96, 0x145477ad0
void UA2MassMinableAttractionProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
	// TODO(ida31419 0x145477ad0): minable attraction update (world subsystem 0x1454613a0, chunk lambda via 0x145460cb0); body pending
}

