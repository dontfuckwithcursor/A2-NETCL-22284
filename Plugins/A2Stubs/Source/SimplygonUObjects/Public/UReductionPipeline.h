// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SimplygonUObjectsTypes.h"
#include "USimplygonPipeline.h"
#include "UReductionPipeline.generated.h"


// shipping size 0x2A0
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class SIMPLYGONUOBJECTS_API UReductionPipeline : public USimplygonPipeline
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FReductionPipelineSettings Settings; // 0x0030

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
