// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1453ba4b0): owned function CHANGED since CL 22284 (0x145363b80); re-reconstruct from the 31419 binary
// NOTE: done: ctor (0x1453b7db0), BeginPlay (0x1453ba4b0), OnGrab (0x1453ca440), OnRelease (0x1453ca840). Tick slot = default.
// NOTE: sub_14371DC70 = GetOwnerRole(); sub_145361B00 = FMulticastScriptDelegate AddUnique (AddUniqueDynamic).
#include "UA2GrabSync.h"
#include "AVRPawn.h"
#include "UGrabbableComponent.h"
#include "UGrabComponent.h"

UA2GrabSync::UA2GrabSync()
{
	PrimaryComponentTick.bCanEverTick = false;
	bSyncRelease = false;
}

void UA2GrabSync::BeginPlay()
{
	Super::BeginPlay();

	if (GetOwnerRole() == ROLE_Authority)
	{
		if (UGrabbableComponent* Grabbable = GetOwner()->FindComponentByClass<UGrabbableComponent>())
		{
			Grabbable->OnGrabbed.AddUniqueDynamic(this, &UA2GrabSync::OnGrab);
			if (bSyncRelease)
			{
				Grabbable->OnReleased.AddUniqueDynamic(this, &UA2GrabSync::OnRelease);
			}
			grabbableComponent = Grabbable;
		}
	}
}

// native thunk 0x14531df10
void UA2GrabSync::OnGrab(UGrabComponent* grabComponent)
{
	if (grabComponent)
	{
		if (AVRPawn* Pawn = Cast<AVRPawn>(grabComponent->GetOwner()))
		{
			Pawn->ServerBroadcastGrabbed(grabbableComponent, grabComponent->isLeftHand);
		}
	}
}

// native thunk 0x14531e0c0
void UA2GrabSync::OnRelease(UGrabComponent* grabComponent)
{
	if (grabComponent)
	{
		if (AVRPawn* Pawn = Cast<AVRPawn>(grabComponent->GetOwner()))
		{
			Pawn->ServerBroadcastReleased(grabbableComponent, grabComponent->isLeftHand);
		}
	}
}
