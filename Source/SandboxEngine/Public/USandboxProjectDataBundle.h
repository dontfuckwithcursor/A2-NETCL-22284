// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "USandboxProjectDataBundle.generated.h"

class USandboxProjectData;
class USandboxProjectFile;
class USandboxProjectManager;

// shipping size 0x98
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxProjectDataBundle : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TWeakObjectPtr<USandboxProjectManager> ProjectManager; // 0x0028
	UPROPERTY()
	TObjectPtr<USandboxProjectFile> ProjectFile; // 0x0048
	UPROPERTY()
	TObjectPtr<USandboxProjectData> ProjectData; // 0x0050
	UPROPERTY()
	bool BeenCached = false; // 0x0058
	UPROPERTY()
	bool AreSubprojectsLoaded = false; // 0x0059
	UPROPERTY()
	TArray<TObjectPtr<USandboxProjectDataBundle>> SubProjects; // 0x0060
	UPROPERTY()
	bool HasBundledSources = false; // 0x0070
	UPROPERTY()
	FBundledSources BundledSources; // 0x0078
};
