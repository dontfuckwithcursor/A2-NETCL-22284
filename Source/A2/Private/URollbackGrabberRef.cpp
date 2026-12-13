#include "URollbackGrabberRef.h"

// native thunk 0x14533c170
UGrabbableComponent* URollbackGrabberRef::GetCurrentGrabbable() const
{
	// exec 0x14533c170 (inlined): GrabberState->CurrentGrabbable, unchecked
	return GrabberState->CurrentGrabbable; // +0x38 -> +0x08
}

// native thunk 0x14533c390
bool URollbackGrabberRef::IsGrabbing()
{
	// exec 0x14533c390 (inlined)
	return GrabberState->CurrentGrabbable != nullptr;
}

