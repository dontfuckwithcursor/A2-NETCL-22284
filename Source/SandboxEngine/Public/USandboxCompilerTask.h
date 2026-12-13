// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "USandboxCompilerTask.generated.h"

class USandboxCompilerInstance;

// shipping size 0x30
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxCompilerTask : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<USandboxCompilerInstance> ParentInstance; // 0x0028
};
