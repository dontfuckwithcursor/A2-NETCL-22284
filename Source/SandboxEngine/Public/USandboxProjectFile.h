// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "USandboxProjectFile.generated.h"

class USandboxProjectDataBundle;

class USandboxEngine;

// shipping size 0x50
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxProjectFile : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<USandboxEngine> SandboxEngine; // 0x0028
	UPROPERTY()
	FString FullPath; // 0x0030
	UPROPERTY()
	FString RelativePath; // 0x0040

	// NEW game virtuals (vtable 0x148111b28, slots 87-89). Names INFERRED from behaviour.
	// slot 87, base 0x141f2b090 (shared COMDAT, returns an empty string): the JSON data file of this project file.
	virtual FString GetDataFilePath();
	// slot 88, base 0x140faaeb0 (shared "return false"): writes the project file to disk. CL 31419 passes the bundle whose ProjectData
	// (+0x50) is written (the quest override 0x144785820 reads it from the argument).
	virtual bool SaveProjectFile(USandboxProjectDataBundle* Bundle);
	// slot 89, base 0x141f2b090 (same body as slot 87): the folder holding the data files.
	virtual FString GetDataFolderPath();
};
