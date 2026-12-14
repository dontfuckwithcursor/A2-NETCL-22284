#include "AA2PlayerEntityNetManager.h"
#include "Net/UnrealNetwork.h"

// CL 31419 BeginPlay override (bp1.c)
void AA2PlayerEntityNetManager::BeginPlay()
{
	Super::BeginPlay();
	SetActorTickEnabled(false); // vtable slot 144
}

void AA2PlayerEntityNetManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AA2PlayerEntityNetManager, ReplicatedGameModes);
	DOREPLIFETIME(AA2PlayerEntityNetManager, ReplicatedPlayers);
}

