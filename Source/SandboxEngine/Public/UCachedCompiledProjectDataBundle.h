// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "UCachedCompiledProjectDataBundle.generated.h"

class USandboxCompiledProjectData;

// shipping size 0x40
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UCachedCompiledProjectDataBundle : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<USandboxCompiledProjectData> ProjectData; // 0x0028
};
