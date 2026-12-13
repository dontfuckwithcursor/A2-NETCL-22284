// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SimplygonUObjectsTypes.h"
#include "USimplygonMaterialCaster.h"
#include "USimplygonOpacityCaster.generated.h"


// shipping size 0x58
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class SIMPLYGONUOBJECTS_API USimplygonOpacityCaster : public USimplygonMaterialCaster
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FOpacityCasterSettings OpacityCasterSettings; // 0x0028

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
