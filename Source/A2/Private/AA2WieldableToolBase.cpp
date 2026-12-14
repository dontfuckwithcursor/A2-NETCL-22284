#include "AA2WieldableToolBase.h"

// native thunk 0x143313f30
AVRPawn* AA2WieldableToolBase::GetVRPawn() const
{
	return HoldingPawn; // +0x2B0 (read inline by the thunk)
}

// native thunk 0x14534d290
void AA2WieldableToolBase::Multicast_TriggerAction_Implementation(AVRPawn* OwnerPawn, UGrabComponent* InGrabber, bool ActionState, EControllerHand Hand)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145353390
void AA2WieldableToolBase::OnGrabbed(UGrabComponent* GrabComponent)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x143bc8380
void AA2WieldableToolBase::OnReleased(UGrabComponent* GrabComponent)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145353d60
void AA2WieldableToolBase::OnThrown(UGrabComponent* GrabComponent, const FVector& ThrowVelocity, const FVector& ThrowAngularVelocity)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145353f50
void AA2WieldableToolBase::SetHoldingPawn(AVRPawn* NewPawn)
{

	// impl 0x145581ef0
	HoldingPawn = NewPawn; // +0x2B0
}

// native thunk 0x145353fe0
void AA2WieldableToolBase::TriggerAction(AVRPawn* OwnerPawn, UGrabComponent* InGrabber, bool ActionState, EControllerHand Hand)
{
	// TODO: reconstruct from IDA
}

