// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// NOTE: bin1b: added ctor, ConfigureQueries/Execute overrides and the non-reflected members.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UAxMassProcessorBase.h"
#include "MassEntityQuery.h"
#include "UA2MassApplyRenderDataProcessor.generated.h"


// shipping size 0x610
UCLASS(Blueprintable, BlueprintType, Config=Mass, DefaultConfig, EditInlineNew)
class A2_API UA2MassApplyRenderDataProcessor : public UAxMassProcessorBase
{
	GENERATED_BODY()
public:
	UA2MassApplyRenderDataProcessor(); // ictor 0x145326480

protected:
	virtual void ConfigureQueries() override; // 0x14543b660
	virtual void Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context) override; // 0x14543e0d0

	// Non-reflected (shipping offsets; names are guesses)
	FMassEntityQuery EntityQuery; // +0x360
	int32 EntitiesPerFrame = 3; // +0x600 (added to the subsystem's round-robin cursor each Execute)
	float UnknownFloat604 = 12500.0f; // +0x604 (ctor 0x14542f4a0 default 0x46435000; use is inside the per-chunk lambda 0x1453e2860[22284])
};
