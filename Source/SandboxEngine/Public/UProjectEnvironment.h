// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "UProjectEnvironment.generated.h"

class USandboxProjectManager;

// shipping size 0x228
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UProjectEnvironment : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<USandboxProjectManager> ProjectManager; // 0x0058
	UPROPERTY(EditAnywhere, Category="A2")
	FProjectMapping ProjectMapping; // 0x0088
};
