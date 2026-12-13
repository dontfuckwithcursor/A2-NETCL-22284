// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 5 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: done: ToJson (thunk 0x1453724b0, impl 0x145516f00): FJsonObjectConverter::UStructToJsonObjectString(FReplaySpectator::StaticStruct(),
// NOTE:   &Spectator, Out, 0, 0, 0, nullptr, true) (sub_141FAC1B0). No virtual overrides (vtables.json showed the shared UObject vtable).
// NOTE: Log category LogA2ReplaySystem (global 0x149d7c578), source Replays/ReplayFormat/FReplaySpectator.cpp:82.
#include "UFReplaySpectator_LuauAPI.h"
#include "JsonObjectConverter.h"
#include "A2ReplaySystemLog.h"


// native thunk 0x1453724b0
FString UFReplaySpectator_LuauAPI::ToJson(FReplaySpectator& Spectator)
{
	FString JsonString;
	const bool bOk = FJsonObjectConverter::UStructToJsonObjectString(FReplaySpectator::StaticStruct(), &Spectator, JsonString, 0, 0, 0, nullptr, true);
	if (bOk)
	{
		return JsonString;
	}

	UE_LOG(LogA2ReplaySystem, Error, TEXT("Failed to serialize replay player to JSON"));
	return FString(TEXT(""));
}
