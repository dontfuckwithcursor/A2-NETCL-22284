// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SimplygonUObjectsTypes.h"
#include "StandinActorTypes.h"
#include "USimplygonStandinPipeline.h"
#include "UStandinNearPipeline.generated.h"


// shipping size 0x2B8
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class STANDINACTOR_API UStandinNearPipeline : public USimplygonStandinPipeline
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FAggregationPipelineSettings Settings; // 0x00A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FNearStandinLightmapSettings LightmapSettings; // 0x0298

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
