// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "USandboxProjectFile.h"
#include "USandboxQuestFile.generated.h"


// shipping size 0x50
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxQuestFile : public USandboxProjectFile
{
	GENERATED_BODY()
public:

	virtual FString GetDataFilePath() override;   // slot 87, 0x14475e070
	virtual bool SaveProjectFile() override;      // slot 88, 0x144785820
	virtual FString GetDataFolderPath() override; // slot 89, 0x14475e250
};
