// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "UObject/NoExportTypes.h"
#include "USandboxStatsLuauAPI.generated.h"

class UWorld;

// shipping size 0x28
UCLASS(Blueprintable, BlueprintType)
class AAPROGRESSION_API USandboxStatsLuauAPI : public UObject
{
	GENERATED_BODY()

public:

	UFUNCTION()
	static void Complete(UWorld* World, int32 PlayerID, const FString& QuestID); // thunk 0x144718050
	UFUNCTION()
	static void Event(UWorld* World, int32 PlayerID, const FString& EventID); // thunk 0x1447182c0
	UFUNCTION()
	static void EventNumber(UWorld* World, int32 PlayerID, const FString& EventID, int32 Number); // thunk 0x144718440
};
