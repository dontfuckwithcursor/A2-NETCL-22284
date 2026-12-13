// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AAProgressionTypes.h"
#include "Engine/DataAsset.h"
#include "UQuestAssets.generated.h"


// shipping size 0x80
UCLASS(Blueprintable, BlueprintType)
class AAPROGRESSION_API UQuestAssets : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	TMap<FName, int32> TextureArrayIndexies; // 0x0030
};
