// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "USandboxCompilerInstance.generated.h"

class UCachedProjectDataBundle;
class UCompileBundleTask;
class USandboxCompiler;

// shipping size 0x88
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxCompilerInstance : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<USandboxCompiler> MainCompiler; // 0x0028
	UPROPERTY()
	TMap<TObjectPtr<UCachedProjectDataBundle>, TObjectPtr<UCompileBundleTask>> CachedTasks; // 0x0030
	UPROPERTY()
	TObjectPtr<UCompileBundleTask> MainTask; // 0x0080
};
