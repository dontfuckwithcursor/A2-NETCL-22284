// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// NOTE: mc helper #22: ctor, ConfigureQueries/Execute overrides and the +0x360 query (vtable 0x14855ba20). Per-entity calls wired by mc helper #34.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UAxMassProcessorBase.h"
#include "MassEntityQuery.h"
#include "UA2MassRemotePlayerProcessor.generated.h"


// shipping size 0x600
UCLASS(Blueprintable, BlueprintType, Config=Mass, DefaultConfig, EditInlineNew)
class A2_API UA2MassRemotePlayerProcessor : public UAxMassProcessorBase
{
	GENERATED_BODY()
public:
	UA2MassRemotePlayerProcessor(); // ictor 0x145326510 -> ctor 0x14542f740

protected:
	virtual void ConfigureQueries() override; // slot 95, 0x14543b6b0 (ICF-shared with UA2MassFrequentDataProcessor)
	virtual void Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context) override; // slot 96, 0x14543e640

	// Non-reflected (name inferred; hides UAxMassProcessorBase::EntityQuery at +0xC0, as in shipping).
	FMassEntityQuery EntityQuery; // shipping +0x360
};
