#include "UA2PledgeCoreComponent.h"
#include "AVRPawn.h"
#include "UA2AnimationSubsystem.h"

// slot 118, shipping 0x1455645c0. The pawn cast is used unchecked (shipping dereferences it for the delegate and the grabbers).
void UA2PledgeCoreComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x1436f9ba0
	OwningPawn = Cast<AVRPawn>(GetOwner());
	OwningPawn->OnGripAction.AddDynamic(this, &UA2PledgeCoreComponent::ReceiveGripAction); // +0x16D0, 0x1450b8c60
	RightGrabber = OwningPawn->RightGrabber; // +0x19F0
	LeftGrabber = OwningPawn->LeftGrabber;   // +0x19E8
	// 0x1453d6590 = TMap<EControllerHand, bool>::Add, in the order Right, Left, AnyHand for each map.
	InInner.Add(EControllerHand::Right, false);
	InInner.Add(EControllerHand::Left, false);
	InInner.Add(EControllerHand::AnyHand, false);
	InOuter.Add(EControllerHand::Right, false);
	InOuter.Add(EControllerHand::Left, false);
	InOuter.Add(EControllerHand::AnyHand, false);
	OldInInner.Add(EControllerHand::Right, false);
	OldInInner.Add(EControllerHand::Left, false);
	OldInInner.Add(EControllerHand::AnyHand, false);
	OldInOuter.Add(EControllerHand::Right, false);
	OldInOuter.Add(EControllerHand::Left, false);
	OldInOuter.Add(EControllerHand::AnyHand, false);
	AnimSys = GetWorld()->GetSubsystem<UA2AnimationSubsystem>(); // 0x145461320
}

// native thunk 0x14532f460
void UA2PledgeCoreComponent::ReceiveGripAction(AVRPawn* GripOwner, URollbackGrabberRef* Grabber, bool ActionState)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532ff90
void UA2PledgeCoreComponent::SetPledgeEnabled(bool bEnable)
{

	// impl 0x145584a90 (OwningPawn is not null-checked)
	if (bEnable)
	{
		OwningPawn->OnGripAction.AddDynamic(this, &UA2PledgeCoreComponent::ReceiveGripAction); // +0x16D0, 0x1450b8c60
	}
	else
	{
		OwningPawn->OnGripAction.RemoveDynamic(this, &UA2PledgeCoreComponent::ReceiveGripAction);
	}
	SetComponentTickEnabled(bEnable); // vtable +0x3D8
}

