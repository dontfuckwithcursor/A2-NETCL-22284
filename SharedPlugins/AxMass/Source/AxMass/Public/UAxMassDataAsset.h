// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AxMassTypes.h"
#include "Engine/DataAsset.h"
#include "UAxMassDataAsset.generated.h"

class UMassEntityConfigAsset;

// shipping size 0x38
UCLASS(Blueprintable, BlueprintType)
class AXMASS_API UAxMassDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	TObjectPtr<UMassEntityConfigAsset> MassEntityConfig; // 0x0030
};
