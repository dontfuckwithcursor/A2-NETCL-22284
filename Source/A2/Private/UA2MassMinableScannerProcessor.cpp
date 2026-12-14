#include "UA2MassMinableScannerProcessor.h"
#include "MassExecutionContext.h"
#include "MassEntityManager.h"

// 0x1454626e0
UA2MassMinableScannerProcessor::UA2MassMinableScannerProcessor()
{
	bAutoRegisterWithProcessingPhases = false;
}

// slot 95, 0x145473b70
void UA2MassMinableScannerProcessor::ConfigureQueries()
{
	EntityQuery.AddRequirement<FA2MassMinableFragment>(EMassFragmentAccess::ReadWrite); // 0x145460970
	EntityQuery.AddTagRequirement<FA2MassMinableIsFloating>(EMassFragmentPresence::None); // 0x1454616c0, RequiredNoneTags
}

// slot 96, 0x1454780d0
void UA2MassMinableScannerProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
	// TODO(ida31419 0x1454780d0): body pending
}

