#include "AA2SpawnCheckpointActor.h"
#include "Net/UnrealNetwork.h"

void AA2SpawnCheckpointActor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AA2SpawnCheckpointActor, bUnlocked);
}

// native thunk 0x14533c3c0
void AA2SpawnCheckpointActor::LockFromServer()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14533c930
void AA2SpawnCheckpointActor::OnRep_Unlocked()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14533cd20
void AA2SpawnCheckpointActor::UnlockFromClient(AVRPawn* Pawn)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14533cdb0
void AA2SpawnCheckpointActor::UnlockFromClientTest()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14533cdd0
void AA2SpawnCheckpointActor::UnlockFromServer()
{
	// TODO: reconstruct from IDA
}

