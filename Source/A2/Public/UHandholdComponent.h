// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "ULuauBehavior.h"
#include "UObject/NoExportTypes.h"
#include "UHandholdComponent.generated.h"

class UGrabbableComponent;

// shipping size 0x450
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UHandholdComponent : public ULuauBehavior
{
	GENERATED_BODY()

public:
	UHandholdComponent(); // ctor 0x1454e6280

	UFUNCTION(BlueprintPure, Category="A2")
	UGrabbableComponent* GetGrabbableComponent() const; // thunk 0x14537f110
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHandHoldColor(const FLinearColor& Color); // thunk 0x1453802d0
};
