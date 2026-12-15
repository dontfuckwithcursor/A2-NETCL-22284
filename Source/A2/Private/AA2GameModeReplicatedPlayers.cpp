#include "AA2GameModeReplicatedPlayers.h"
#include "AVRPawn.h"
#include "UA2PawnNetInputComponent.h"
#include "Net/UnrealNetwork.h"
#include "Net/Iris/ReplicationSystem/ReplicationSystemUtil.h"
#include "Net/Iris/ReplicationSystem/ActorReplicationBridge.h"
#include "Iris/ReplicationSystem/ReplicationSystem.h"
#include "Iris/ReplicationSystem/Filtering/NetObjectFilter.h"

// ctor 0x1454a57d0
AA2GameModeReplicatedPlayers::AA2GameModeReplicatedPlayers()
{
	bReplicates = true;                    // +0x67 |= 8
	bAlwaysRelevant = true;                // +0x64 |= 8
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= 0xFD
}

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

// native thunk 0x145329a60, impl 0x1454cb530: feeds each replicated input to the matching player's net input buffer.
void AA2GameModeReplicatedPlayers::OnRep_Inputs()
{
	const int32 Num = FMath::Min(PlayerIndices.Num(), PlayerInputs.Num()); // +0x2B0, +0x2C0
	for (int32 Index = 0; Index < Num; ++Index)
	{
		FBallSimPlayerInputs Input = PlayerInputs[Index]; // 0x168-byte copy
		AVRPawn* Pawn = AVRPawn::GetPlayerByID(GetWorld(), PlayerIndices[Index]); // 0x1434fbf50, 0x1455b26f0
		if (IsValid(Pawn) && IsValid(Pawn->NetInputComponent)) // +0x1668
		{
			bool bReplacedReal = false;
			Pawn->NetInputComponent->AddInput(Input, false, bReplacedReal); // 0x1454eaa60
		}
	}
}

