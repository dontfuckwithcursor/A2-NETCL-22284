// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ULuauBehavior.h"
#include "UGolfScoreboardComponent.generated.h"

class UWidgetComponent;

// shipping size 0x460
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UGolfScoreboardComponent : public ULuauBehavior
{
	GENERATED_BODY()

public:
	UPROPERTY()
	int32 HoleNumber = 0; // 0x0450
	UPROPERTY(BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UWidgetComponent> WidgetComponent; // 0x0458
};
