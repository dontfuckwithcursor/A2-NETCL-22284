// @reconstructed CL 31419 (golf bodies from raw disassembly of the impls the thunks call).
#include "UGolfScoreManagerComponent.h"
#include "Serialization/MemoryWriter.h"

// ctor 0x1453e36c0 (Super = ULuauBehavior 0x144748860)
UGolfScoreManagerComponent::UGolfScoreManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;     // +0x42 &= 0xFD
	ComponentName = FString("golfScoreManager");   // +0x368
}

// 0x1453e5b70
FArchive& operator<<(FArchive& Ar, FGolfPlayerScores& Entry)
{
	Ar << Entry.CurrentHole;
	Ar.SerializeIntPacked(reinterpret_cast<uint32&>(Entry.PlayerID)); // vslot +0x188
	uint8 Count = (uint8)Entry.HoleScores.Num();
	Ar << Count;
	Entry.HoleScores.SetNumZeroed(Count);
	for (int32 Index = 0; Index < Count; ++Index)
	{
		Ar.SerializeIntPacked(reinterpret_cast<uint32&>(Entry.HoleScores.GetData()[Index]));
	}
	return Ar;
}

// 0x145421c30
void UGolfScoreManagerComponent::PushPlayerScores()
{
	TArray<uint8> Bytes;
	FMemoryWriter Writer(Bytes);
	Writer << PlayerScores;
	SetGameDataBytes(FName(TEXT("playerScores")), Bytes);
}

// native thunk 0x14537a5b0
// impl 0x1454019c0: nothing when the player is known; otherwise OnNewPlayer inlined, then a second push.
void UGolfScoreManagerComponent::MakeSurePlayerExists(int32 PlayerID, const FString& PlayerName)
{
	for (const FGolfPlayerScores& Entry : PlayerScores)
	{
		if (Entry.PlayerID == PlayerID)
		{
			return;
		}
	}
	OnNewPlayer(PlayerID, PlayerName);
	PushPlayerScores();
}

// native thunk 0x14537a9d0
// impl 0x145406d00: PlayerName is not stored.
void UGolfScoreManagerComponent::OnNewPlayer(int32 PlayerID, const FString& PlayerName)
{
	FGolfPlayerScores& Entry = PlayerScores.AddDefaulted_GetRef();
	Entry.PlayerID = PlayerID;
	PushPlayerScores();
}

// native thunk 0x14537abd0
// impl 0x145407640: the entries of other players are copied (0x1453e18a0) into a new array that replaces PlayerScores.
void UGolfScoreManagerComponent::OnPlayerLeave(int32 PlayerID)
{
	TArray<FGolfPlayerScores> Kept;
	for (const FGolfPlayerScores& Entry : PlayerScores)
	{
		if (Entry.PlayerID != PlayerID)
		{
			Kept.Add(Entry);
		}
	}
	PlayerScores = MoveTemp(Kept);
	PushPlayerScores();
}

// The shared body of 0x1454077a0 / 0x145407890: HoleScores[HoleNumber - 1] = Value for every entry of the player, the array first
// resized (zero-filled) to HoleNumber when that index is out of range.
static void SetGolfHoleScore(TArray<FGolfPlayerScores>& PlayerScores, int32 PlayerID, int32 HoleNumber, int32 Value)
{
	for (FGolfPlayerScores& Entry : PlayerScores)
	{
		if (Entry.PlayerID == PlayerID)
		{
			if (!Entry.HoleScores.IsValidIndex(HoleNumber - 1))
			{
				Entry.HoleScores.SetNumZeroed(HoleNumber);
			}
			Entry.HoleScores.GetData()[HoleNumber - 1] = Value;
		}
	}
}

// native thunk 0x14537ac60
// impl 0x1454077a0
void UGolfScoreManagerComponent::OnPlayerScore(int32 PlayerID, int32 HoleNumber, int32 Score)
{
	SetGolfHoleScore(PlayerScores, PlayerID, HoleNumber, Score);
	PushPlayerScores();
}

// native thunk 0x14537ad70
// impl 0x145407890: stored as 256 - (int32)(Score * -10.0f) (float 0x1474eacac), i.e. tenths of a second above 256.
void UGolfScoreManagerComponent::OnPlayerScoreSeconds(int32 PlayerID, int32 HoleNumber, float Score)
{
	SetGolfHoleScore(PlayerScores, PlayerID, HoleNumber, 0x100 - (int32)(Score * -10.0f));
	PushPlayerScores();
}

// native thunk 0x14537ae80
// impl 0x1454079c0
void UGolfScoreManagerComponent::OnPlayerStartHole(int32 PlayerID, int32 HoleNumber)
{
	for (FGolfPlayerScores& Entry : PlayerScores)
	{
		if (Entry.PlayerID == PlayerID)
		{
			Entry.CurrentHole = (uint8)HoleNumber;
		}
	}
	PushPlayerScores();
}

// native thunk 0x14537ba80
// impl 0x145416720 (ParValues by value): serialized (FMemoryWriter, TArray<int32> operator<< 0x1419942b0) into game data "parData".
void UGolfScoreManagerComponent::SetParValues(const TArray<int32>& ParValues)
{
	TArray<int32> Values = ParValues;
	TArray<uint8> Bytes;
	FMemoryWriter Writer(Bytes);
	Writer << Values;
	SetGameDataBytes(FName(TEXT("parData")), Bytes);
}


// slot 192, 0x1453fac70: one 0x1447d5f50 call per property (UGolfScoreManagerComponent::StaticClass() = Z_Construct_UClass_UGolfScoreManagerComponent_NoRegister each time).
void UGolfScoreManagerComponent::LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out)
{
	Out.AddNetworkedProperty(UGolfScoreManagerComponent::StaticClass(), "ScoreboardComponents", "ScoreboardComponents", false);
}
