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

	UFUNCTION()
	void HideObjectsOutsideOfSlot(AModuleSlot* Slot); // thunk 0x145319ad0
	UFUNCTION()
	void ShowAllObjects(); // thunk 0x14531ab80
};
