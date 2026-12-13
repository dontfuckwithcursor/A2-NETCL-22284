#include "AProgressionLeaderboardMainActor.h"
#include "Net/UnrealNetwork.h"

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

