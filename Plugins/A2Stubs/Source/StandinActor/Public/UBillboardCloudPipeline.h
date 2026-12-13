// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SimplygonUObjectsTypes.h"
#include "StandinActorTypes.h"
#include "USimplygonStandinPipeline.h"
#include "UBillboardCloudPipeline.generated.h"


// shipping size 0x1F0
UCLASS(Blueprintable, BlueprintType, EditInlineNew)
class STANDINACTOR_API UBillboardCloudPipeline : public USimplygonStandinPipeline
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FBillboardCloudPipelineSettings Settings; // 0x00A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FStandinLightmapSettings LightmapSettings; // 0x01E8

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
