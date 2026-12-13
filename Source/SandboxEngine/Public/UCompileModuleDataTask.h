// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UCompileProjectDataTask.h"
#include "UCompileModuleDataTask.generated.h"

class USandboxCompiledProjectModuleData;
class USandboxProjectModuleData;

// shipping size 0x50
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UCompileModuleDataTask : public UCompileProjectDataTask
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<USandboxProjectModuleData> InputProjectData; // 0x0040
	UPROPERTY()
	TObjectPtr<USandboxCompiledProjectModuleData> TemporaryCompiledProjectData; // 0x0048
};
