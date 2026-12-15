#include "UProgressionLeaderboardSystem.h"
#include "AProgressionLeaderboardMainActor.h"
#include "Engine/World.h"

// slot 91, 0x14470d930 (no Super call): default FActorSpawnParameters (0x144016810), zero location and rotation (UWorld::SpawnActor
// 0x143aabd40); SetReplicates(true) (0x143510af0) is not null-checked.
void UProgressionLeaderboardSystem::OnWorldBeginPlay(UWorld& InWorld)
{
	if (InWorld.GetNetMode() == NM_Client) // 0x14402cf90
	{
		return;
	}
	const FActorSpawnParameters SpawnParameters;
	const FVector Location(0.0, 0.0, 0.0);
	const FRotator Rotation(0.0, 0.0, 0.0);
	SpawnedMainActor = static_cast<AProgressionLeaderboardMainActor*>(InWorld.SpawnActor(AProgressionLeaderboardMainActor::StaticClass(), &Location, &Rotation, SpawnParameters)); // +0x50
	SpawnedMainActor->SetReplicates(true);
}

// native thunk 0x144718dd0
void UProgressionLeaderboardSystem::OnCompletion(const FGuid& QuestID, const FString& PlayerName, const FTimespan& Duration)
{
	// TODO: reconstruct from IDA
}

