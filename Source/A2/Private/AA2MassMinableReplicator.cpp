#include "AA2MassMinableReplicator.h"
#include "UA2MassMinableSystem.h"
#include "Engine/World.h"

// ctor 0x145462410
AA2MassMinableReplicator::AA2MassMinableReplicator(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bReplicates = true;     // +0x67 |= 8
	ForceNetRelevant();     // 0x1434f5750
	bAlwaysRelevant = true; // +0x64 |= 8
}

// CL 31419 BeginPlay override (bp1.c): clients route minable broadcasts through this replicator.
void AA2MassMinableReplicator::BeginPlay()
{
	Super::BeginPlay();
	UWorld* World = GetWorld();
	if (World && World->GetNetMode() == NM_Client)
	{
		GetWorld()->GetSubsystem<UA2MassMinableSystem>()->Root = this; // 0x1454613a0, +0x50
	}
}

// native thunk 0x145493d40
// TODO(ida31419 stub): vtable slot 227 0x145470150 calls the minable system's node create 0x145485a20(Position, Amount, ID), which
// is not reconstructed.
void AA2MassMinableReplicator::Broadcast_CreateNode_Implementation(uint64 ID, const FVector& Position, int32 Amount)
{
}

// native thunk 0x145493e50
// vtable slot 228 0x1454701a0
void AA2MassMinableReplicator::Broadcast_NotifyNodesCollected_Implementation(const TArray<uint64>& IDs)
{
	if (UA2MassMinableSystem* System = GetWorld()->GetSubsystem<UA2MassMinableSystem>()) // 0x1454613a0
	{
		System->ReplicatedCollectedNodes.Append(IDs); // +0x70, 0x141bdc450
	}
}

// native thunk 0x145493ef0
// vtable slot 229 0x1454701e0
void AA2MassMinableReplicator::Broadcast_NotifyNodesMined_Implementation(const TArray<uint64>& IDs)
{
	if (UA2MassMinableSystem* System = GetWorld()->GetSubsystem<UA2MassMinableSystem>()) // 0x1454613a0
	{
		System->ReplicatedMinedNodes.Append(IDs); // +0x60, 0x141bdc450
	}
}

// native thunk 0x145493f90
// TODO(ida31419 stub): vtable slot 230 0x145470220: for a live Attractor, builds its effect (0x145476c60), sets Mode, Position,
// Duration (twice; Radius is not read), -1.0f and a true byte, and adds it through the minable system (0x14546b340); neither helper is reconstructed.
void AA2MassMinableReplicator::Broadcast_NotifyScan_Implementation(const UA2MassAttractorComponent* Attractor, int32 Mode, const FVector& Position, float Radius, float Duration)
{
}

