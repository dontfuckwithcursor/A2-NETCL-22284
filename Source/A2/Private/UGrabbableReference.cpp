// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 2 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=offsets).
// NOTE: Complete: no native UFUNCTIONs and no overrides besides the destructor; ctor 0x1455602e0 (default ctor) reconstructed.
// NOTE:   The proxy behaviour lives in AGrabConveyor::ConnectToGrabbable (see that file).
#include "UGrabbableReference.h"

// shipping 0x1455602e0 (default ctor: FObjectInitializer::Get())
UGrabbableReference::UGrabbableReference()
{
	PrimaryComponentTick.bCanEverTick = false;
	bUseAttachParentBound = true;
	bFollowRefEvenIfAlreadyGrabbed = false;
}
