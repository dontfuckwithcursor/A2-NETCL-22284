// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1447d7670): owned function CHANGED since CL 22284 (0x14472b760); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: Tick (slot 158, 0x1447d7670). No native UFUNCTIONs.
#include "ATicketDispenser.h"
#include "Components/StaticMeshComponent.h"
#include "UPrefabComponent.h"

// slot 158, 0x1447d7670: spins the ticket visual while rotateTicket is set. Shipping does not call AActor::Tick.
void ATicketDispenser::Tick(float DeltaSeconds)
{
	if (TicketVisual == nullptr || !rotateTicket) // +0x2D0, +0x2C8
	{
		return;
	}
	// Both rotator reads go through the component's cached quat -> rotator conversion (+0x1C0 cache, 0x1440cfa20[22284]).
	FRotator Target = TicketVisual->GetComponentRotation();
	Target.Yaw += DeltaSeconds * 3500.0f;
	const FRotator Current = TicketVisual->GetComponentRotation();
	const FRotator NewRotation = FMath::RInterpTo(Current, Target, DeltaSeconds, 2.0f); // UKismetMathLibrary::RInterpTo body
	TicketVisual->SetWorldRotation(NewRotation, false, nullptr, ETeleportType::None);  // 0x1437e2000
}

// ctor 0x1447a27e0 (shipping; AActor() first). Interface vptrs / TSet at +0x310.. are native.
ATicketDispenser::ATicketDispenser()
{
	PrimaryActorTick.bCanEverTick = true; // byte +0x3A |= 2
}

// 0x1447afca0
void ATicketDispenser::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	objectPrefabComponent = FindComponentByClass<UPrefabComponent>(); // vtable +0x6F0 with UPrefabComponent::StaticClass(); +0x2C8
}
