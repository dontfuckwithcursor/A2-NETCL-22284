// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AxCoreTypes.generated.h"


UENUM(BlueprintType)
enum class EA2NetMode : uint8
{
	Standalone = 0,
	DedicatedServer = 1,
	ListenServer = 2,
	Client = 3,
	Count = 4,
};

