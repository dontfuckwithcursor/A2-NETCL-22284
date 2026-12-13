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
	virtual bool SaveProjectFile(USandboxProjectDataBundle* Bundle) override; // slot 88, 0x144785820

	// 0x1447856c0 (CL 31419; name INFERRED): runs first in SaveProjectFile; registers or updates Bundle->ProjectData's settings (+0x68)
	// under its DataSource (+0xC0) in SandboxEngine->SandboxProjectManager (+0x170; lookup 0x1447c3c90, update +0x118 0x144776cb0,
	// add to the map +0x168 0x144737cb0). Returns false when Bundle or its ProjectData is null.
	bool UpdateProjectManagerSettings(USandboxProjectDataBundle* Bundle);
	virtual FString GetDataFolderPath() override; // slot 89, 0x14475e250
};
