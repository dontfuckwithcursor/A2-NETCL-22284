#include "UGolfScoreManagerComponent.h"

// native thunk 0x14537a5b0
void UGolfScoreManagerComponent::MakeSurePlayerExists(int32 PlayerID, const FString& PlayerName)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14537a9d0
void UGolfScoreManagerComponent::OnNewPlayer(int32 PlayerID, const FString& PlayerName)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14537abd0
void UGolfScoreManagerComponent::OnPlayerLeave(int32 PlayerID)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14537ac60
void UGolfScoreManagerComponent::OnPlayerScore(int32 PlayerID, int32 HoleNumber, int32 Score)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14537ad70
void UGolfScoreManagerComponent::OnPlayerScoreSeconds(int32 PlayerID, int32 HoleNumber, float Score)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14537ae80
void UGolfScoreManagerComponent::OnPlayerStartHole(int32 PlayerID, int32 HoleNumber)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14537ba80
void UGolfScoreManagerComponent::SetParValues(const TArray<int32>& ParValues)
{
	// TODO: reconstruct from IDA
}


// slot 192, 0x1453fac70: one 0x1447d5f50 call per property (UGolfScoreManagerComponent::StaticClass() = Z_Construct_UClass_UGolfScoreManagerComponent_NoRegister each time).
void UGolfScoreManagerComponent::LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out)
{
	Out.AddNetworkedProperty(UGolfScoreManagerComponent::StaticClass(), "ScoreboardComponents", "ScoreboardComponents", false);
}
