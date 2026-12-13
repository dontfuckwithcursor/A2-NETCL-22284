#include "AA2GameModeReplicatedPlayers.h"
#include "Net/UnrealNetwork.h"

void AA2GameModeReplicatedPlayers::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AA2GameModeReplicatedPlayers, PlayerIndices);
	DOREPLIFETIME(AA2GameModeReplicatedPlayers, PlayerInputs);
}

// native thunk 0x145329a60
void AA2GameModeReplicatedPlayers::OnRep_Inputs()
{
	// TODO: reconstruct from IDA
}

