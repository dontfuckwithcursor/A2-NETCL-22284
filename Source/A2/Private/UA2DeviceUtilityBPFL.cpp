// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145570d20): cited-game function CHANGED since CL 22284 (0x1454b0e10); re-reconstruct from the 31419 binary
// NOTE: done: HasViewport (thunk 0x14536a5c0, impl 0x145570d20). Inlines A2::GetWorldFromContextObject (same text as in
// NOTE:   UA2NetworkUtilityBPFL.cpp; messages via FFrame::KismetExecutionMessage 0x14136dce0). 0x144027de0 = UWorld::GetGameViewport.
// NOTE: no virtual overrides (vtables.json listed the shared UBlueprintFunctionLibrary vtable).
#include "UA2DeviceUtilityBPFL.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"

namespace A2
{
	static UWorld* GetWorldFromContextObject_Device(const UObject* Context)
	{
		if (!Context)
		{
			FFrame::KismetExecutionMessage(TEXT("A2::GetWorldFromContextObject(): A null object was passed in."), ELogVerbosity::Error);
			return nullptr;
		}

		UWorld* World = Context->GetWorld();
		if (!World)
		{
			FFrame::KismetExecutionMessage(*FString::Printf(TEXT("A2::GetWorldFromContextObject(): No world was found for context object (%s)."), *GetFullNameSafe(Context)), ELogVerbosity::Warning);
		}
		return World;
	}
}

// native thunk 0x14536a5c0, impl 0x145570d20
bool UA2DeviceUtilityBPFL::HasViewport(const UObject* Context)
{
	if (UWorld* World = A2::GetWorldFromContextObject_Device(Context))
	{
		return World->GetGameViewport() != nullptr;
	}
	return false;
}
