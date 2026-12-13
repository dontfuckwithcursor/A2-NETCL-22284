// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SimplygonUObjectsTypes.h"
#include "StandinActorTypes.h"
#include "UObject/NoExportTypes.h"
#include "USimplygonStandinPipeline.generated.h"

class UObject;

// shipping size 0xA8
UCLASS(Blueprintable, BlueprintType, Abstract, EditInlineNew)
class STANDINACTOR_API USimplygonStandinPipeline : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FChartAggregatorSettings ChartAggregatorSettings; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FMaterialOutputSettings MaterialOutputSettings; // 0x0060
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TArray<FAxStandinLODMiscSettings> AxPerLODMiscSettings; // 0x0088
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UObject> LODRecipe; // 0x0098
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bUseSubmeshCulling = false; // 0x00A0
	UPROPERTY(EditAnywhere, Category="A2")
	bool bOverrideMaxDrawDistance = false; // 0x00A1
	UPROPERTY(EditAnywhere, Category="A2")
	float MaxDrawDistance = 0.f; // 0x00A4

	// stand-in: skip the real class's native (non-property) export data
	virtual void Serialize(FArchive& Ar) override;
};
