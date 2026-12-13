// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1453264e0): owned function CHANGED since CL 22284 (0x1452ec4e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145408350); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454083c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145419720); re-reconstruct from the 31419 binary
// NOTE: Complete: BuildTemplate (slot 87, 0x145419720[22284]; real vtable 0x14855a100, the decomp\virtuals entry is a sibling's).
// NOTE: Same shape as UA2MassPhysicsEntityTrait: 0x144b06790 = UE::Mass::Utils::GetEntityManagerChecked(World) (result unused);
// NOTE:   each 0x1411bdb90 (TypeAdded) + 0x144af6d90 (Fragments bitset add) pair is an inlined FMassEntityTemplateBuildContext::AddFragment<T>().
// NOTE:   Bit-index getters (FMassFragmentBitSet struct tracker): FA2EntityFragment 0x1454257d0, FA2PlayerReplicatedDataFragment 0x145425920,
// NOTE:   FA2PlayerCosmeticsFragment 0x145408350[22284], FA2PlayerTransformsFragment 0x145425a00, FA2PlayerStateFragment 0x1454083c0[22284].
#include "UA2MassPlayerEntityTrait.h"
#include "MassEntityTemplateRegistry.h"
#include "MassEntityUtils.h"

// slot 87, shipping 0x145419720[22284]
void UA2MassPlayerEntityTrait::BuildTemplate(FMassEntityTemplateBuildContext& BuildContext, const UWorld& World) const
{
	FMassEntityManager& EntityManager = UE::Mass::Utils::GetEntityManagerChecked(World);
	(void)EntityManager;

	BuildContext.AddFragment<FA2EntityFragment>();
	BuildContext.AddFragment<FA2PlayerReplicatedDataFragment>();
	BuildContext.AddFragment<FA2PlayerCosmeticsFragment>();
	BuildContext.AddFragment<FA2PlayerTransformsFragment>();
	BuildContext.AddFragment<FA2PlayerStateFragment>();
}
