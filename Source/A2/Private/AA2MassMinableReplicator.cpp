#include "AA2MassMinableReplicator.h"
#include "UA2MassMinableSystem.h"
#include "Engine/World.h"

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
void AA2MassMinableReplicator::Broadcast_CreateNode_Implementation(uint64 ID, const FVector& Position, int32 Amount)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145493e50
void AA2MassMinableReplicator::Broadcast_NotifyNodesCollected_Implementation(const TArray<uint64>& IDs)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145493ef0
void AA2MassMinableReplicator::Broadcast_NotifyNodesMined_Implementation(const TArray<uint64>& IDs)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145493f90
void AA2MassMinableReplicator::Broadcast_NotifyScan_Implementation(const UA2MassAttractorComponent* Attractor, int32 Mode, const FVector& Position, float Radius, float Duration)
{
	// TODO: reconstruct from IDA
}

