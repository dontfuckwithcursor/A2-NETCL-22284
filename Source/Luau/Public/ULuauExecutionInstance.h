// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "LuauTypes.h"
#include "UObject/NoExportTypes.h"
#include "ULuauExecutionInstance.generated.h"

class ULuauVM;

// shipping size 0x60
UCLASS(Blueprintable, BlueprintType)
class LUAU_API ULuauExecutionInstance : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<ULuauVM> VM; // 0x0028
};
