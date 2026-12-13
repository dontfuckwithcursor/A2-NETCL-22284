// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 5 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: done: ToJson (thunk 0x1453725b0, impl 0x145516fd0). The shipping impl calls FJsonObjectConverter::UStructToJsonObjectString(
// NOTE: FReplayTransform::StaticStruct(), &Value, Out, 0, 0, 0, nullptr, true) (sub_141FAC1B0).
// NOTE: Log category LogA2ReplaySystem (global 0x149d7c578), source Replays/ReplayFormat/FReplayTransform.cpp:48.
#include "UFReplayTransform_LuauAPI.h"
#include "JsonObjectConverter.h"
#include "A2ReplaySystemLog.h"


// native thunk 0x1453725b0
FString UFReplayTransform_LuauAPI::ToJson(FReplayTransform& Transform)
{
	FString JsonString;
	const bool bOk = FJsonObjectConverter::UStructToJsonObjectString(FReplayTransform::StaticStruct(), &Transform, JsonString, 0, 0, 0, nullptr, true);
	if (bOk)
	{
		return JsonString;
	}

	UE_LOG(LogA2ReplaySystem, Error, TEXT("Failed to serialize replay transform to JSON"));
	return FString(TEXT(""));
}
