// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "USandboxCompilerTask.h"
#include "UCompileProjectDataTask.generated.h"

class USandboxCompiledProjectData;
class USandboxCompiledProjectDataBundle;

// shipping size 0x40
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UCompileProjectDataTask : public USandboxCompilerTask
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<USandboxCompiledProjectDataBundle> CompiledParentBundle; // 0x0030
	UPROPERTY()
	TObjectPtr<USandboxCompiledProjectData> CompiledProjectData; // 0x0038
};
