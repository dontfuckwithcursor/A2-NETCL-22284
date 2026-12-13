// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "ULuauBehavior.h"
#include "UObject/NoExportTypes.h"
#include "UA2Object.generated.h"


// shipping size 0x450
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API UA2Object : public ULuauBehavior
{
	GENERATED_BODY()

public:
	UA2Object(); // ctor 0x144748520

	UFUNCTION()
	FVector GetGamePosition(); // thunk 0x144723ed0
};
