// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UCompileProjectDataTask.h"
#include "UCompileQuestDataTask.generated.h"

class USandboxCompiledProjectQuestData;
class USandboxProjectQuestData;

// shipping size 0x50
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UCompileQuestDataTask : public UCompileProjectDataTask
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<USandboxProjectQuestData> InputProjectData; // 0x0040
	UPROPERTY()
	TObjectPtr<USandboxCompiledProjectQuestData> TemporaryCompiledProjectData; // 0x0048
};
