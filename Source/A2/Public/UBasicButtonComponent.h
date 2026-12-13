// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
// @reconstructed (header; mc helper #9) Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UImGuiDebuggable.h"
#include "ULuauBehavior.h"
#include "ULuauPlugin.h"
#include "UBasicButtonComponent.generated.h"

class AKeypadButton;
class ULuauVM;

// shipping size 0x4D0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UBasicButtonComponent : public ULuauBehavior, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()
public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnButtonPress);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bOnlyEmitEventsForGamemodePlayerInteractions = false; // 0x0478
	UPROPERTY(BlueprintAssignable)
	FOnButtonPress OnButtonPressEvent; // 0x0480

	// Non-reflected members (shipping offsets; ctor 0x1453e28e0 initializes all four). Names INFERRED from use.
	FString CachedButtonText = "";  // shipping +0x488 last "buttonText" net value pushed to keypadButton (slot 195 0x1453aa3c0[22284])
	FString SavedButtonText = "";   // shipping +0x498 "buttonText" net value saved by OnDisableServer 0x1453aeea0[22284] before "COOL\nDOWN"
	float CooldownLength = -1.f;    // shipping +0x4A8 mirror of the "cooldownLength" net value (slot 195)
	bool bOnCooldown = false;       // shipping +0x4AC mirror of the "onCooldown" net value (slot 195)
	UPROPERTY(BlueprintAssignable)
	FOnButtonPress OnButtonPressByGamemodePlayerEvent; // 0x0490

	UPROPERTY(BlueprintReadWrite, Category="A2")
	TObjectPtr<AKeypadButton> keypadButton; // 0x04C8

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM); // thunk 0x145363e20
	UFUNCTION()
	void LuaDisableButton(); // thunk 0x1453646e0
	UFUNCTION()
	void LuaEnableButton(); // thunk 0x145364700
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetButtonText(const FString& newText); // thunk 0x145364a70
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetOnCooldown(bool newBool); // thunk 0x145365480

	// shipping 0x1453e28e0 (ictor 0x1453616c0): default ctor (calls ULuauBehavior::ULuauBehavior() 0x144748860).
	UBasicButtonComponent();

	virtual void BeginPlay() override; // slot 118, 0x1453ec790

	// ULuauBehavior game virtuals (primary vtable 0x1485bc0e0).
	virtual void LuauSlot193_BindPrefab() override;                                         // slot 193, 0x1453a3330[22284] (jmp Super)
	virtual void LuauSlot195_OnGameDataChanged() override;                                  // slot 195, 0x1453aa3c0[22284]
	virtual void LuauSlot199_BindGameData() override;                                       // slot 199, 0x1453913e0[22284]
	virtual void LuauSlot202_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties) override; // slot 202, 0x1453a4120[22284]
	virtual void LuauSlot203_BuildDefaults(FNetworkedObject* Defaults) override;            // slot 203, 0x1453fe2b0
	virtual void LuauSlot206_DrawImGuiDebug() override;                                     // slot 206, 0x1453b5430[22284]

private:
	// 0x1453a93a0[22284]: bound to keypadButton's OnLocalButtonPressedNative (AKeypadButton +0x2C0) in BeginPlay.
	void HandleKeypadButtonPressed(const FString& ButtonValue);
	// Server listeners for "<NetworkGUId>_ButtonComponent_On{Press,Disable,Enable}_Server", registered by slot 199.
	void OnPressServer();   // 0x1453a9470[22284]
	void OnDisableServer(); // 0x1453aeea0[22284]
	void OnEnableServer();  // 0x145405d50
};
