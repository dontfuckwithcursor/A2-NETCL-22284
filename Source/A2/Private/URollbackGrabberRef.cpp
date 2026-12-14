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

// 0x14552c920
void URollbackGrabberRef::ForceRelease(bool bForced)
{
	// TODO(ida31419 stub): FA2RollbackGrabbingMovement release 0x145554e00 (Player->GrabbingMovement +0x10C0, &Player->State +0xB0, Hand,
	// Player +0xCC0 (left / other) or +0xD50 (right), Player->Config +0xFE8, bForced) is not reconstructed yet.
}

