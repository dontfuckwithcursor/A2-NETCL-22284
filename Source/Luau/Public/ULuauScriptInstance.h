// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "LuauTypes.h"
#include "UObject/NoExportTypes.h"
#include "ULuauScriptInstance.generated.h"

class ULuauScript;

// shipping size 0x90
UCLASS(Blueprintable, BlueprintType)
class LUAU_API ULuauScriptInstance : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<ULuauScript> LuaScript; // 0x0028
	UPROPERTY()
	FLuauInstanceIdentifier InstanceIdentifier; // 0x0040
};
