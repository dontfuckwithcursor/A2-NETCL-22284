// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UA2GamemodeOptimizerManagerComponent.generated.h"

class AModuleSlot;
class UA2GamemodeOptimizerComponent;

// shipping size 0xD8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2GamemodeOptimizerManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<TObjectPtr<UA2GamemodeOptimizerComponent>> ObjectsToOptimize; // 0x00B8
	UPROPERTY()
	TObjectPtr<AModuleSlot> ActiveSlot; // 0x00C8
	uint8 Unknown0D0 = 0;          // shipping +0xD0 (non-reflected; use unknown)
	bool bPendingHide = false;     // shipping +0xD1 (set by HideObjectsOutsideOfSlot 0x145441cf0). Name INFERRED.
	bool bPendingShow = false;     // shipping +0xD2 (cleared by HideObjectsOutsideOfSlot). Name INFERRED.

	UFUNCTION()
	void HideObjectsOutsideOfSlot(AModuleSlot* Slot); // thunk 0x145319ad0
	UFUNCTION()
	void ShowAllObjects(); // thunk 0x14531ab80
};
