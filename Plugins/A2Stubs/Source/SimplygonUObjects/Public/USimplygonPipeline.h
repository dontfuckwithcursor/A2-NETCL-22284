// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SimplygonUObjectsTypes.h"
#include "UObject/NoExportTypes.h"
#include "USimplygonPipeline.generated.h"


// shipping size 0x30
UCLASS(Blueprintable, BlueprintType, Abstract, EditInlineNew)
class SIMPLYGONUOBJECTS_API USimplygonPipeline : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 BaseLODIndex = 0; // 0x0028

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
