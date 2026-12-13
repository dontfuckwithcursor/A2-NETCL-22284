// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "ULuauBehavior.h"
#include "USubModuleBehaviour.generated.h"


// shipping size 0x460
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API USubModuleBehaviour : public ULuauBehavior
{
	GENERATED_BODY()

public:
	UPROPERTY()
	int32 SubModuleIndex = 0; // 0x0450
};
