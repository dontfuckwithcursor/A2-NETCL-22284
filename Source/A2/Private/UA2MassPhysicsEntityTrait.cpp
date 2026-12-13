// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 7 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: Complete: BuildTemplate (slot 87, 0x145470360). ctor is inlined into the ictor (initializer forwarded, nothing else).
// NOTE: Findings: 0x144b06790 = UE::Mass::Utils::GetEntityManagerChecked(World) (result unused here);
// NOTE:   0x1411bdb90 + 0x144af6d90 = inlined FMassEntityTemplateBuildContext::AddFragment<T>() (TypeAdded + Fragments bitset add);
// NOTE:   0x1454257d0 / 0x145461800 = FMassFragmentBitSet struct-tracker index of FA2EntityFragment / FA2PhysicsSyncFragment.
#include "UA2MassPhysicsEntityTrait.h"
#include "MassEntityTemplateRegistry.h"
#include "MassEntityUtils.h"

// slot 87, shipping 0x145470360
void UA2MassPhysicsEntityTrait::BuildTemplate(FMassEntityTemplateBuildContext& BuildContext, const UWorld& World) const
{
	FMassEntityManager& EntityManager = UE::Mass::Utils::GetEntityManagerChecked(World);
	(void)EntityManager;

	BuildContext.AddFragment<FA2EntityFragment>();
	BuildContext.AddFragment<FA2PhysicsSyncFragment>();
}
