#include "URollbackGrabberRef.h"

#include "UA2RollbackPlayer.h"
#include "URollbackPlayerConfig.h"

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
	// FA2RollbackGrabbingMovement::ReleaseGrab 0x145554e00 on the owning player's state; Hand 1 uses RightGrabber (+0xD50), any other the left (+0xCC0).
	const int32 HandIndex = (int32)Hand.GetValue(); // +0x28
	FRollbackPlayerGrabberState& Grabber = HandIndex == 1 ? Player->State.RightGrabber : Player->State.LeftGrabber;
	Player->GrabbingMovement.ReleaseGrab(Player->State, HandIndex, Grabber, Player->Config, bForced); // +0x10C0, +0xB0, +0xFE8
}

// 0x14552c850. Hand 1 uses RightGrabber (+0xD50), any other the left (+0xCC0); the config is Player +0xFE8.
bool URollbackGrabberRef::ForceGrab(UGrabbableComponent* Grabbable)
{
	const int32 HandIndex = (int32)Hand.GetValue(); // +0x28
	FRollbackPlayerGrabberState& Grabber = HandIndex == 1 ? Player->State.RightGrabber : Player->State.LeftGrabber;
	if (Grabber.CurrentGrabbable != nullptr)
	{
		if (Grabber.CurrentGrabbable == Grabbable)
		{
			return true;
		}
		Player->GrabbingMovement.ReleaseGrab(Player->State, HandIndex, Grabber, Player->Config, true); // 0x145554e00
	}
	return Player->GrabbingMovement.BeginGrab(Player->State, HandIndex, Grabber, Player->Config, Grabbable); // 0x145554510
}

// 0x14552dfa0
FVector URollbackGrabberRef::GetHandLocation() const
{
	return Player->State.GetHandTransform((int32)Hand.GetValue(), true).GetTranslation(); // +0x30 -> +0xB0, 0x14552e0e0
}
