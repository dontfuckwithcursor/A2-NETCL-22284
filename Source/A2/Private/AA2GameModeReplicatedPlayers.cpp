#include "AA2GameModeReplicatedPlayers.h"
#include "Net/UnrealNetwork.h"
#include "Net/Iris/ReplicationSystem/ReplicationSystemUtil.h"
#include "Net/Iris/ReplicationSystem/ActorReplicationBridge.h"
#include "Iris/ReplicationSystem/ReplicationSystem.h"
#include "Iris/ReplicationSystem/Filtering/NetObjectFilter.h"

// CL 31419 BeginPlay override (bp1.c): the actor starts in an Iris exclusion group that disallows replication to every connection.
// As in shipping, Super::BeginPlay runs only when the actor has a replication bridge.
void AA2GameModeReplicatedPlayers::BeginPlay()
{
#if UE_WITH_IRIS
	UReplicationSystem* ReplicationSystem = UE::Net::FReplicationSystemUtil::GetReplicationSystem(this);
	if (ReplicationSystem == nullptr)
	{
		return;
	}
	UActorReplicationBridge* Bridge = Cast<UActorReplicationBridge>(ReplicationSystem->GetReplicationBridge());
	if (Bridge == nullptr)
	{
		return;
	}
	const UE::Net::FNetObjectGroupHandle Group = ReplicationSystem->CreateGroup();
	ExclusionGroupHandle = Group.GetRawValue(); // +0x2A0
	ReplicationSystem->AddExclusionFilterGroup(Group);
	ReplicationSystem->SetGroupFilterStatus(Group, UE::Net::ENetFilterStatus::Disallow);
	ReplicationSystem->AddToGroup(Group, Bridge->GetReplicatedRefHandle(this));
	Super::BeginPlay();
#endif
}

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

