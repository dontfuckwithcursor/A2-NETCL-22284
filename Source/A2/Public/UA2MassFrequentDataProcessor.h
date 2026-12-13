// @wip (CL 31419 delta)
// NOTE: mc helper #22: ctor, ConfigureQueries/Execute overrides and the +0x360 query (vtable 0x14855b718). Not marked: see .cpp.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UAxMassProcessorBase.h"
#include "MassEntityQuery.h"
#include "UA2MassFrequentDataProcessor.generated.h"


// shipping size 0x600
UCLASS(Blueprintable, BlueprintType, Config=Mass, DefaultConfig, EditInlineNew)
class A2_API UA2MassFrequentDataProcessor : public UAxMassProcessorBase
{
	GENERATED_BODY()
public:
	UA2MassFrequentDataProcessor(); // ictor 0x145326490 -> ctor 0x14542f560

protected:
	virtual void ConfigureQueries() override; // slot 95, 0x14543b6b0 (ICF-shared with UA2MassRemotePlayerProcessor)
	virtual void Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context) override; // slot 96, 0x14543e2c0

	// Non-reflected (name inferred; hides UAxMassProcessorBase::EntityQuery at +0xC0, as in shipping).
	FMassEntityQuery EntityQuery; // shipping +0x360
};
