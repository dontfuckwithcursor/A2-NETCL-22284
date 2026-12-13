// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AAProgressionTypes.h"
#include "UObject/NoExportTypes.h"
#include "UA2RewardObject.generated.h"


// shipping size 0x38
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2RewardObject : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FItemReward Reward; // 0x0028
};
