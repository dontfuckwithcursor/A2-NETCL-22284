// @reconstructed (no own code: verified ctor 0x144d0d0a0, vtable 0x14744bdf0)
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 8 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: done: ctor. Verified (mc helper #6, offline capstone): InternalConstructor 0x14537db60 tail-jumps to ctor 0x144d0d0a0 without
// NOTE: forwarding the initializer (default ctor). The ctor is UObject::UObject() 0x141385920 plus the vtable store only.
// NOTE: Vtable 0x14744bdf0 is the shared empty-UObject vtable (also ULuauNetwork's, mc #5): it equals UObject's 0x147449ff8 except slot 0,
// NOTE: the shared implicit dtor 0x1411c8ec0 (vtable store + UObject dtor 0x141385e20). No members beyond UObject (size 0x28),
// NOTE: no interfaces, no UFUNCTIONs, no statics. No code calls UAxHeadlessClientManager::StaticClass 0x14537cbf0.
// NOTE: Cooked data: no asset references AxHeadlessClientManager (asset registry), so there are no CDO deltas to check.
#include "UAxHeadlessClientManager.h"

// 0x144d0d0a0
UAxHeadlessClientManager::UAxHeadlessClientManager()
{
}

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(UAxHeadlessClientManager) == 0x28, "UAxHeadlessClientManager size 0x28");
#endif
