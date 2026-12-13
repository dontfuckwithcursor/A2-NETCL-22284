// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SimplygonUObjectsTypes.h"
#include "USimplygonMaterialCaster.h"
#include "USimplygonAmbientOcclusionCaster.generated.h"


// shipping size 0x68
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class SIMPLYGONUOBJECTS_API USimplygonAmbientOcclusionCaster : public USimplygonMaterialCaster
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FAmbientOcclusionCasterSettings AmbientOcclusionCasterSettings; // 0x0028

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
