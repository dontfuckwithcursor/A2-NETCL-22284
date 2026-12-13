// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UGoalComponent.h"
#include "UImGuiDebuggable.h"
#include "ULuauBehavior.h"
#include "ULuauPlugin.h"
#include "UToggleableComponent.generated.h"

class ULuauVM;

// shipping size 0x4B0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UToggleableComponent : public ULuauBehavior, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UToggleableComponent(); // ctor 0x145430260
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBlueprintAction);
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool DefaultEnabledValue = false; // 0x0478
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool isEnabled = false; // 0x0479
	UPROPERTY(BlueprintAssignable)
	FBlueprintAction BlueprintOnDisabled; // 0x0480
	UPROPERTY(BlueprintAssignable)
	FBlueprintAction BlueprintOnEnabled; // 0x0490

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM); // thunk 0x1453a7560
	UFUNCTION(BlueprintCallable, Category="A2")
	void LuaDisable(); // thunk 0x1453aab50
	UFUNCTION(BlueprintCallable, Category="A2")
	void LuaEnable(); // thunk 0x1453aab70

	virtual void LuauSlot195_OnGameDataChanged() override;                       // slot 195, 0x144756fc0
	virtual void LuauSlot203_BuildDefaults(FNetworkedObject* Defaults) override; // slot 203, 0x1453fe2a0 (199 / 202 are shared Super thunks)
};
