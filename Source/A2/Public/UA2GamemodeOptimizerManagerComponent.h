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
	UA2GamemodeOptimizerManagerComponent(); // shipping 0x14542f410
	virtual void BeginPlay() override; // slot 118, 0x145437380
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 119, 0x14543dd70
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x145458b20

	// Non-reflected (ctor 0x14542f410). Names INFERRED from the tick 0x145458b20.
	int32 Unknown0A8 = 0;          // shipping +0xA8
	int32 ObjectsPerTick = 50;     // shipping +0xAC (BeginPlay sets 15)
	int32 ProcessedThisTick = 0;   // shipping +0xB0
	int32 NextIndex = 0;           // shipping +0xB4
	UPROPERTY()
	TArray<TObjectPtr<UA2GamemodeOptimizerComponent>> ObjectsToOptimize; // 0x00B8
	UPROPERTY()
	TObjectPtr<AModuleSlot> ActiveSlot; // 0x00C8
	bool bShowAll = false;         // shipping +0xD0 (non-reflected): the tick pass shows everything instead of hiding outside ActiveSlot. Name INFERRED.
	bool bPendingHide = false;     // shipping +0xD1 (set by HideObjectsOutsideOfSlot 0x145441cf0). Name INFERRED.
	bool bPendingShow = false;     // shipping +0xD2 (cleared by HideObjectsOutsideOfSlot). Name INFERRED.

	UFUNCTION()
	void HideObjectsOutsideOfSlot(AModuleSlot* Slot); // thunk 0x145319ad0
	UFUNCTION()
	void ShowAllObjects(); // thunk 0x14531ab80
};
