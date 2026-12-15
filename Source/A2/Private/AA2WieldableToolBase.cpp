#include "AA2WieldableToolBase.h"
#include "UGrabComponent.h"

// native thunk 0x143313f30
AVRPawn* AA2WieldableToolBase::GetVRPawn() const
{
	return HoldingPawn; // +0x2B0 (read inline by the thunk)
}

// native thunk 0x14534d290
// vtable slot 227, 0x1455721d0
void AA2WieldableToolBase::Multicast_TriggerAction_Implementation(AVRPawn* OwnerPawn, UGrabComponent* InGrabber, bool ActionState, EControllerHand Hand)
{
	OnTriggerAction.Broadcast(OwnerPawn, InGrabber, ActionState, Hand); // +0x2A0 (0x14534c010)
	TriggerAction_BP(OwnerPawn, InGrabber, ActionState, Hand);          // 0x145352bc0
}

// native thunk 0x145353390
// vtable slot 228, 0x145573d20
void AA2WieldableToolBase::OnGrabbed(UGrabComponent* GrabComponent)
{
	if (GrabComponent != nullptr)
	{
		HoldingPawn = GrabComponent->Pawn; // +0xC8
	}
	OnGrabbed_BP(GrabComponent); // 0x145352980
	Grabber = GrabComponent;     // +0x2B8
	bIsGrabbed = true;           // +0x2C0
}

// native thunk 0x143bc8380
// vtable slot 229, 0x145577b90: an "action off" multicast for the holder first (no grabber, hand 0).
void AA2WieldableToolBase::OnReleased(UGrabComponent* GrabComponent)
{
	Multicast_TriggerAction(HoldingPawn, nullptr, false, (EControllerHand)0); // UHT caller 0x145352920
	OnReleased_BP(GrabComponent);                                              // 0x1453529c0
	HoldingPawn = nullptr;
	Grabber = nullptr;
	bIsGrabbed = false;
}

// native thunk 0x145353d60
// vtable slot 230, 0x1455785b0: tail call of slot 229.
void AA2WieldableToolBase::OnThrown(UGrabComponent* GrabComponent, const FVector& ThrowVelocity, const FVector& ThrowAngularVelocity)
{
	OnReleased(GrabComponent);
}

// native thunk 0x145353f50
void AA2WieldableToolBase::SetHoldingPawn(AVRPawn* NewPawn)
{

	// impl 0x145581ef0
	HoldingPawn = NewPawn; // +0x2B0
}

// native thunk 0x145353fe0
// the thunk calls 0x1455721d0 directly (the multicast's local body)
void AA2WieldableToolBase::TriggerAction(AVRPawn* OwnerPawn, UGrabComponent* InGrabber, bool ActionState, EControllerHand Hand)
{
	AA2WieldableToolBase::Multicast_TriggerAction_Implementation(OwnerPawn, InGrabber, ActionState, Hand);
}


// slot 115, 0x14556aa00: a tool still held when it leaves play is released first (vtable slot 229).
void AA2WieldableToolBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (bIsGrabbed) // +0x2C0
	{
		OnReleased(Grabber); // +0x2B8
	}
	Super::EndPlay(EndPlayReason); // 0x1434f09d0
}
