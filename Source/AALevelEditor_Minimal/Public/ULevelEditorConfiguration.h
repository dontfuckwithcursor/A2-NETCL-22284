// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AALevelEditor_MinimalTypes.h"
#include "UObject/NoExportTypes.h"
#include "ULevelEditorConfiguration.generated.h"

class AActor;
class UMaterialInstance;

// shipping size 0xB0
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class AALEVELEDITOR_MINIMAL_API ULevelEditorConfiguration : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> SelectableBP; // 0x0028
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> PositionWidget; // 0x0030
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> RotationWidget; // 0x0038
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> ScaleWidget; // 0x0040
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> BoundsWidget; // 0x0048
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> GrabWidget; // 0x0050
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> GamemodeSlotWidget; // 0x0058
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> VRButton; // 0x0060
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> VRInterface; // 0x0068
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> VRCursor; // 0x0070
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> VRSelectionCone; // 0x0078
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> GenericBoundsDisplay; // 0x0080
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UMaterialInstance> RenderTopRed; // 0x0088
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UMaterialInstance> RenderTopGreen; // 0x0090
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UMaterialInstance> RenderTopYellow; // 0x0098
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UMaterialInstance> RenderTopBlue; // 0x00A0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UMaterialInstance> RenderTopWhite; // 0x00A8
};
