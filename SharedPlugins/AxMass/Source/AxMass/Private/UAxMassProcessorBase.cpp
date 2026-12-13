// @wip (CL 31419: carried from CL 22284 A2ImGui/AAMass, classes renamed; not yet verified against the 31419 binary)
// CL 22284 marker was: @reconstructed
// NOTE: mc helper #22: ctor (ictor 0x14521b0c0) complete; dtor (slot 0, 0x14521b2d0) is the implicit one (destroys the +0xC0
// NOTE:   query, then ~UMassProcessor 0x144af4f40). No other own virtuals: vtable 0x1484a0990 slots 95/96 are UMassProcessor's.
// NOTE: Layout: EntityQuery +0xC0, sizeof 0x360 (asserted for the shipping configuration).
#include "UAxMassProcessorBase.h"

// shipping ictor 0x14521b0c0
UAxMassProcessorBase::UAxMassProcessorBase()
	: EntityQuery(*this)
{
	bAutoRegisterWithProcessingPhases = false;

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
	static_assert(sizeof(UMassProcessor) == 0xC0, "UMassProcessor shipping size 0xC0");
	static_assert(sizeof(FMassEntityQuery) == 0x2A0, "FMassEntityQuery shipping size 0x2A0");
	static_assert(STRUCT_OFFSET(UAxMassProcessorBase, EntityQuery) == 0xC0, "shipping +0xC0");
	static_assert(sizeof(UAxMassProcessorBase) == 0x360, "UAxMassProcessorBase shipping size 0x360");
#endif
}
