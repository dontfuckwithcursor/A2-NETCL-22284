// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "LuauTypes.h"
#include "UObject/NoExportTypes.h"
#include "ULuauScript.generated.h"

class ULuauScriptInstance;

// shipping size 0xF8
UCLASS(Blueprintable, BlueprintType)
class LUAU_API ULuauScript : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<TObjectPtr<ULuauScriptInstance>> Instances; // 0x0028
	UPROPERTY()
	FString ScriptID; // 0x0038
	UPROPERTY()
	TOptional<FString> RawSource; // 0x0048
	UPROPERTY()
	TOptional<FString> CompiledValidSource; // 0x0060
	UPROPERTY()
	TOptional<FString> KnownFileLocation; // 0x00B0
};
