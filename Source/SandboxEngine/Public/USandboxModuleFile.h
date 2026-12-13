// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "USandboxProjectFile.h"
#include "USandboxModuleFile.generated.h"


// shipping size 0x150
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxModuleFile : public USandboxProjectFile
{
	GENERATED_BODY()
public:

	virtual FString GetDataFilePath() override;   // slot 87, 0x14475dfc0
	virtual FString GetDataFolderPath() override; // slot 89, 0x1447845e0
	// slot 88 (SaveProjectFile) is not overridden: the vtable keeps the base 0x140faaeb0.
};
