// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "USandboxCompilerTask.h"
#include "UCompileBundleTask.generated.h"

class UCachedProjectDataBundle;
class UCompileProjectDataTask;
class USandboxCompiledProjectDataBundle;

// shipping size 0x60
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UCompileBundleTask : public USandboxCompilerTask
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<UCachedProjectDataBundle> InputDataBundle; // 0x0030
	UPROPERTY()
	TObjectPtr<USandboxCompiledProjectDataBundle> TemporaryProjectDataBundle; // 0x0038
	UPROPERTY()
	TObjectPtr<USandboxCompiledProjectDataBundle> OutputCompiledProjectDataBundle; // 0x0040
	UPROPERTY()
	TArray<TObjectPtr<UCompileBundleTask>> PendingSubBundlesToCompile; // 0x0048
	UPROPERTY()
	TObjectPtr<UCompileProjectDataTask> CompiledProjectData; // 0x0058
};
