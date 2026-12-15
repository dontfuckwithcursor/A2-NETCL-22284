// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "SandboxEngineTypes.h"
#include "USandboxProjectData.h"
#include "USandboxProjectQuestData.generated.h"


// shipping size 0x188
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxProjectQuestData : public USandboxProjectData
{
	GENERATED_BODY()

public:
	UPROPERTY()
	uint32 QuestEncodingVersion = 1; // 0x0160 (ctor 0x144730cd0)
	UPROPERTY()
	uint32 QuestVersion = 0; // 0x0164
	UPROPERTY()
	FAAQuestFullTable QuestData; // 0x0168

	virtual void SerializeProjectData(FArchive& Ar) override;      // slot 87, 0x1446d23d0[22284]
	virtual bool SaveToFolder(const FString& FolderPath) override; // slot 88, 0x1447033c0[22284]
};
