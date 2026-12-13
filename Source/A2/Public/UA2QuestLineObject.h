// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "UA2QuestLineObject.generated.h"


// shipping size 0xA0
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2QuestLineObject : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FA2UniversalQuestLineData Data; // 0x0028
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bInUse = false; // 0x0098
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bSelected = false; // 0x0099
};
