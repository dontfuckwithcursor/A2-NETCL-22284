// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1453ba6d0): owned function CHANGED since CL 22284 (0x145364210); re-reconstruct from the 31419 binary
// NOTE: done: ctor 0x1453b8160 (default ctor, bCanEverTick), BeginPlay 0x1453ba6d0, TickComponent (slot 121, jmp to parent),
// NOTE:   OnThrown (thunk 0x14534d780, impl 0x1453cb080).
// NOTE: BeginPlay's net check is 0x14370de70 (owner InternalGetNetMode) == NM_Client.
// NOTE: shipping writes grabbableComponent only after binding OnThrown on the found component.
#include "UA2ThrowSync.h"
#include "AVRPawn.h"
#include "UGrabbableComponent.h"
#include "UGrabComponent.h"

// ctor 0x1453b8160
UA2ThrowSync::UA2ThrowSync()
{
	PrimaryComponentTick.bCanEverTick = true;
}

// slot 118, 0x1453ba6d0
void UA2ThrowSync::BeginPlay()
{
	Super::BeginPlay();

	if (IsNetMode(NM_Client))
	{
		if (UGrabbableComponent* Found = GetOwner()->FindComponentByClass<UGrabbableComponent>())
		{
			Found->OnThrown.AddDynamic(this, &UA2ThrowSync::OnThrown);
			grabbableComponent = Found;
		}
	}
}

// slot 121, 0x142f405a0 (tail-jumps to UActorComponent::TickComponent)
void UA2ThrowSync::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

// native thunk 0x14534d780, impl 0x1453cb080
void UA2ThrowSync::OnThrown(UGrabComponent* grabComponent, const FVector& throwVelocity, const FVector& throwAngularVelocity)
{
	if (grabComponent)
	{
		if (AVRPawn* Pawn = Cast<AVRPawn>(grabComponent->GetOwner()))
		{
			Pawn->ServerBroadcastThrown(grabbableComponent, throwVelocity, throwAngularVelocity, grabComponent->isLeftHand);
		}
	}
}
