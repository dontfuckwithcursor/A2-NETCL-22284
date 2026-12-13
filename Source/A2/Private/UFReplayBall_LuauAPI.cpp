// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145372130): owned function CHANGED since CL 22284 (0x14531f6b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14548b350); re-reconstruct from the 31419 binary
// NOTE: done: ToJson (thunk 0x145372130, impl 0x14548b350[22284]). The shipping impl calls FJsonObjectConverter::UStructToJsonObjectString(
// NOTE: FReplayBall::StaticStruct(), &Value, Out, 0, 0, 0, nullptr, true) (sub_141FAC1B0).
// NOTE: Log category LogA2ReplaySystem (global 0x149d7c578), source Replays/ReplayFormat/FReplayBall.cpp:83.
#include "UFReplayBall_LuauAPI.h"
#include "JsonObjectConverter.h"
#include "A2ReplaySystemLog.h"


// native thunk 0x145372130
FString UFReplayBall_LuauAPI::ToJson(FReplayBall& Ball)
{
	FString JsonString;
	const bool bOk = FJsonObjectConverter::UStructToJsonObjectString(FReplayBall::StaticStruct(), &Ball, JsonString, 0, 0, 0, nullptr, true);
	if (bOk)
	{
		return JsonString;
	}

	UE_LOG(LogA2ReplaySystem, Error, TEXT("Failed to serialize replay ball to JSON"));
	return FString(TEXT(""));
}
