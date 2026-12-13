// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 6 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: Complete: ToJson (thunk 0x145372380, impl 0x145516e30 = FReplayPlayer's own ToJson, original source
// NOTE:   Replays/ReplayFormat/FReplayPlayer.cpp:422): FJsonObjectConverter::UStructToJsonObjectString(FReplayPlayer::StaticStruct(),
// NOTE:   &Player, Out, 0, 0, 0, nullptr, true) (0x141fad3b0); logs on LogA2ReplaySystem (0x149d7c578, pedis-verified) and returns "".
// NOTE:   No virtual overrides (ctor inlined into the ictor 0x1411c1c90).
#include "UFReplayPlayer_LuauAPI.h"
#include "JsonObjectConverter.h"
#include "A2ReplaySystemLog.h"

// native thunk 0x145372380, impl 0x145516e30
FString UFReplayPlayer_LuauAPI::ToJson(FReplayPlayer& Player)
{
	FString JsonString;
	const bool bOk = FJsonObjectConverter::UStructToJsonObjectString(FReplayPlayer::StaticStruct(), &Player, JsonString, 0, 0, 0, nullptr, true);
	if (bOk)
	{
		return JsonString;
	}

	UE_LOG(LogA2ReplaySystem, Error, TEXT("Failed to serialize replay player to JSON"));
	return FString(TEXT(""));
}
