// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AALevelEditor_MinimalTypes.h"
#include "Engine/DataAsset.h"
#include "UAALevelEditorConfigDataAsset.generated.h"

class ULevelEditorConfiguration;

// shipping size 0x38
UCLASS(Blueprintable, BlueprintType)
class AALEVELEDITOR_MINIMAL_API UAALevelEditorConfigDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	TSubclassOf<ULevelEditorConfiguration> LevelEditorConfiguration; // 0x0030
};
