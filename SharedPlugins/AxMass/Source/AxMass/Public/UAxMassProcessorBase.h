// @wip (CL 31419: carried from CL 22284 A2ImGui/AAMass, classes renamed; not yet verified against the 31419 binary)
// CL 22284 marker was: @reconstructed
// NOTE: mc helper #22: ctor + the +0xC0 FMassEntityQuery member; the generator's ConfigureQueries/Execute stubs are removed
// NOTE:   (shipping vtable 0x1484a0990 slots 95/96 = UMassProcessor's own 0x144b011f0/0x144b045f0, i.e. not overridden).
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AxMassTypes.h"
#include "MassProcessor.h"
#include "MassEntityQuery.h"
#include "UAxMassProcessorBase.generated.h"


// shipping size 0x360
UCLASS(Blueprintable, BlueprintType, Abstract, Config=Mass, DefaultConfig, EditInlineNew)
class AXMASS_API UAxMassProcessorBase : public UMassProcessor
{
	GENERATED_BODY()

public:
	UAxMassProcessorBase(); // ictor 0x14521b0c0 (default ctor: UMassProcessor() 0x144af4240 takes only this)

	// ConfigureQueries / Execute: not overridden here (shipping slots 95/96 are UMassProcessor's PURE_VIRTUAL bodies).

protected:
	// Non-reflected (name inferred). Constructed with *this (registers in OwnedQueries); the A2 subclasses declare
	// their own query at +0x360 and configure/execute only that one.
	FMassEntityQuery EntityQuery; // shipping +0xC0 (size 0x2A0)
};
