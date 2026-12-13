#include "AA2PlayerEntityNetManager.h"
#include "Net/UnrealNetwork.h"

void AA2PlayerEntityNetManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AA2PlayerEntityNetManager, ReplicatedGameModes);
	DOREPLIFETIME(AA2PlayerEntityNetManager, ReplicatedPlayers);
}

