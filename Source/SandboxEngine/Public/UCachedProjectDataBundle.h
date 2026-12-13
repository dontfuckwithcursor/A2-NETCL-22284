// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "UCachedProjectDataBundle.generated.h"

class USandboxProjectData;
class USandboxProjectFile;

// shipping size 0x48
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UCachedProjectDataBundle : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<USandboxProjectData> ProjectData; // 0x0028
	UPROPERTY()
	TObjectPtr<USandboxProjectFile> ProjectFile; // 0x0030
};
