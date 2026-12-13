// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "UEditSession.generated.h"

class USandboxEngine;
class USandboxProjectDataBundle;

// shipping size 0x50
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UEditSession : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	FString SlotID; // 0x0028
	UPROPERTY()
	TObjectPtr<USandboxEngine> SandboxEngine; // 0x0038
	UPROPERTY()
	TObjectPtr<USandboxProjectDataBundle> CurrentlyEditingDataBundle; // 0x0040
};
