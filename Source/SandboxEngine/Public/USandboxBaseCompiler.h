// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "USandboxBaseCompiler.generated.h"

class USandboxCompiler;

// shipping size 0x30
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxBaseCompiler : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<USandboxCompiler> Compiler; // 0x0028
};
