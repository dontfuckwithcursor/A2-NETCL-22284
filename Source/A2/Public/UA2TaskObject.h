// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "UA2TaskObject.generated.h"


// shipping size 0x58
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2TaskObject : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FA2UniversalQuestLineTask Data; // 0x0028
};
