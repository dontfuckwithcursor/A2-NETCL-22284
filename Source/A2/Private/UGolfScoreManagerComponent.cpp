// @reconstructed CL 31419 (golf bodies from raw disassembly of the impls the thunks call).
#include "UGolfScoreManagerComponent.h"
#include "Serialization/MemoryWriter.h"
#include "Serialization/MemoryReader.h"
#include "UGolfScoreboardComponent.h"
#include "UGolfScoreboardWidget.h"
#include "Components/WidgetComponent.h"
#include "NetVarStore.h"
#include "NetVarSubscriptionRegistry.h"
#include "NetworkedVariable.h"
#include "UNetVarSystem.h"
#include "UNetVarsManager.h"
#include "Engine/World.h"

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


// 0x145408fb0
void UGolfScoreManagerComponent::OnPlayerScoresChanged(const TArray<uint8>& Bytes)
{
	FMemoryReader Reader(Bytes); // 0x141135370
	Reader << ReceivedPlayerScores; // +0x470, 0x1453d9230
	for (UGolfScoreboardComponent* Scoreboard : ScoreboardComponents)
	{
		if (Scoreboard->WidgetComponent != nullptr) // +0x458
		{
			if (UGolfScoreboardWidget* Widget = Cast<UGolfScoreboardWidget>(Scoreboard->WidgetComponent->GetUserWidgetObject())) // 0x1432a16b0
			{
				Widget->UpdateScores(ReceivedPlayerScores, Scoreboard->HoleNumber); // +0x450, 0x1455753b0
			}
		}
	}
}

// 0x1454072c0
void UGolfScoreManagerComponent::OnParDataChanged(const TArray<uint8>& Bytes)
{
	FMemoryReader Reader(Bytes);
	TArray<int32> Pars;
	Reader << Pars; // 0x1419942b0
	for (UGolfScoreboardComponent* Scoreboard : ScoreboardComponents)
	{
		if (Scoreboard->WidgetComponent != nullptr)
		{
			if (UGolfScoreboardWidget* Widget = Cast<UGolfScoreboardWidget>(Scoreboard->WidgetComponent->GetUserWidgetObject()))
			{
				Widget->SetPars(Pars); // 0x145584240 (by value)
			}
		}
	}
}

namespace
{
	FNetworkedVariable* GolfLeafNode(const FNetVarRef& Ref)
	{
		return (Ref.Id.Local.PoolSelect == 0 ? Ref.Id.StoreData->Records0 : Ref.Id.StoreData->Records1).GetData()[Ref.Id.Local.Index]->Node;
	}
}

// slot 200, 0x1453e95f0: Super, then for "playerScores" and "parData" in game data a bytes subscription (0x1453dabe0) whose handler is also
// run once now with the current bytes (node +0x38, no type check). Shipping names both subscriptions after UDataTableComponent
// ("UDataTableComponent::OnTableDataChanged" / "UDataTableComponent::OnParDataChanged"); this engine's value subscription carries no name.
void UGolfScoreManagerComponent::LuauSlot200_BindGameData()
{
	Super::LuauSlot200_BindGameData(); // 0x144751f70
	const TPair<const TCHAR*, void (UGolfScoreManagerComponent::*)(const TArray<uint8>&)> Fields[] = {
		{ TEXT("playerScores"), &UGolfScoreManagerComponent::OnPlayerScoresChanged },
		{ TEXT("parData"), &UGolfScoreManagerComponent::OnParDataChanged } };
	for (const TPair<const TCHAR*, void (UGolfScoreManagerComponent::*)(const TArray<uint8>&)>& Field : Fields)
	{
		if (TOptional<FNetVarRef> Leaf = GameDataRef.FindLeaf(FName(Field.Key), false)) // +0x290, 0x14473aa40
		{
			TWeakObjectPtr<UGolfScoreManagerComponent> WeakThis(this);
			void (UGolfScoreManagerComponent::*Method)(const TArray<uint8>&) = Field.Value;
			GameDataRef.Holder->SubscriptionManager->SubscribeValue<FNetworkedBytes, TArray<uint8>>(Leaf.GetValue(), this, GNetVarTypeId_Type6,
				[WeakThis, Method](const TArray<uint8>& Bytes) { if (UGolfScoreManagerComponent* Self = WeakThis.Get()) { (Self->*Method)(Bytes); } });
			(this->*Method)(static_cast<FNetworkedBytes*>(GolfLeafNode(Leaf.GetValue()))->Value);
		}
	}
}

// slot 201, 0x1453efd10: Super, every subscription of this component dropped, then PlayerScores emptied.
void UGolfScoreManagerComponent::LuauSlot201_UnbindNetVars()
{
	Super::LuauSlot201_UnbindNetVars(); // 0x1447534f0
	if (GetWorld() != nullptr) // vtable +0x188
	{
		if (UNetVarSystem* System = UNetVarsManager::Get(GetWorld())->netVarSystem) // 0x1446e0de0, +0x58
		{
			System->SubscriptionRegistry->UnregisterAll(this); // +0x80, 0x1446f7fe0
		}
	}
	PlayerScores.Empty(); // +0x460
}

// slot 203, 0x1453fe960: Super (0x144767990), then the Properties children "playerScores" (an empty score list) and "parData" (an empty
// int32 list) as bytes (Malloc 0x50, type 6, 0x144744600, child add 0x144736f70).
void UGolfScoreManagerComponent::LuauSlot203_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties)
{
	Super::LuauSlot203_ApplyDefaults(Defaults, Properties);
	auto AddBytes = [Properties](const TCHAR* Name, const TArray<uint8>& Bytes)
	{
		FNetworkedBytes* Node = new FNetworkedBytes(FName(Name), Bytes);
		NetVarTrackBytesAllocation(Node);
		const int32 Index = Properties->Children.Add(FNetVarNodePtr(Node));
		Properties->ChildIndices.Add(Node->Name, Index);
	};
	{
		TArray<FGolfPlayerScores> NoScores;
		TArray<uint8> Bytes;
		FMemoryWriter Writer(Bytes);
		Writer << NoScores; // 0x1453d9230
		AddBytes(TEXT("playerScores"), Bytes);
	}
	{
		TArray<int32> NoPars;
		TArray<uint8> Bytes;
		FMemoryWriter Writer(Bytes);
		Writer << NoPars; // 0x1419942b0
		AddBytes(TEXT("parData"), Bytes);
	}
}

// slot 192, 0x1453fac70: one 0x1447d5f50 call per property (UGolfScoreManagerComponent::StaticClass() = Z_Construct_UClass_UGolfScoreManagerComponent_NoRegister each time).
void UGolfScoreManagerComponent::LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out)
{
	Out.AddNetworkedProperty(UGolfScoreManagerComponent::StaticClass(), "ScoreboardComponents", "ScoreboardComponents", false);
}
