// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Engine/NetSerialization.h"
#include "UObject/NoExportTypes.h"
#include "AALevelEditor_MinimalTypes.generated.h"

class ULevelEditorConfigurations;

// size 0x18
USTRUCT(BlueprintType)
struct AALEVELEDITOR_MINIMAL_API FLE_ConfigReader
{
	GENERATED_BODY()

	UPROPERTY()
	TWeakObjectPtr<ULevelEditorConfigurations> LevelEditorPermissions; // 0x0000
};

// size 0x20
USTRUCT(BlueprintType)
struct AALEVELEDITOR_MINIMAL_API FLE_GeneralConfig : public FLE_ConfigReader
{
	GENERATED_BODY()

	UPROPERTY()
	bool Progression = false; // 0x0018
	UPROPERTY()
	bool Scripting = false; // 0x0019
};

// size 0x30
USTRUCT(BlueprintType)
struct AALEVELEDITOR_MINIMAL_API FReplicatedLevelEditorTransformData
{
	GENERATED_BODY()

	UPROPERTY()
	FVector_NetQuantize10 position; // 0x0000
	UPROPERTY()
	FRotator rotation = FRotator(ForceInit); // 0x0018
};

