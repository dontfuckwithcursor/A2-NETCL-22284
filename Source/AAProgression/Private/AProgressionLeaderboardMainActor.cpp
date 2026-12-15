#include "AProgressionLeaderboardMainActor.h"
#include "Net/UnrealNetwork.h"
#include "UProgressionLeaderboardSystem.h"
#include "Engine/World.h"

// ctor 0x144702f20
AProgressionLeaderboardMainActor::AProgressionLeaderboardMainActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = true; // +0x3A |= 2
}

void AProgressionLeaderboardMainActor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AProgressionLeaderboardMainActor, LeaderboardMap);
}

// native thunk 0x1447191f0
void AProgressionLeaderboardMainActor::OnRep_Leaderboard()
{
	// TODO: reconstruct from IDA
}


// 0x144707180: links itself with the world's leaderboard system (no null check in shipping).
void AProgressionLeaderboardMainActor::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	LeaderboardSystem = GetWorld()->GetSubsystem<UProgressionLeaderboardSystem>(); // 0x144702b80
	LeaderboardSystem->SpawnedMainActor = this; // +0x50
}
