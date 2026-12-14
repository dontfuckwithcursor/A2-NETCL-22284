#include "UA2PledgeCoreComponent.h"
#include "AVRPawn.h"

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

