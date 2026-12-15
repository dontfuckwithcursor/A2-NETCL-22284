// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UImGuiDebuggable.h"
#include "ULuauBehavior.h"
#include "ULuauPlugin.h"
#include "UDriftballControlPanelComponent.generated.h"

class ADriftballControlPanel;

// shipping size 0x4A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UDriftballControlPanelComponent : public ULuauBehavior, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UDriftballControlPanelComponent(); // ctor 0x1453e2e80
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FControlPanelButtonHit);
	UPROPERTY(BlueprintAssignable)
	FControlPanelButtonHit RestartButtonHit; // 0x0478
	UPROPERTY(BlueprintAssignable)
	FControlPanelButtonHit PracticeModeButtonHit; // 0x0488
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<ADriftballControlPanel> DriftballControlPanel; // 0x0498

	UFUNCTION()
	void PracticeButtonOverlappedOnServer(); // thunk 0x145371f80
	UFUNCTION()
	void PracticeModeButtonEmitNetEvent(); // thunk 0x145371fa0
	UFUNCTION()
	void RestartButtonEmitNetEvent(); // thunk 0x145371fc0
	UFUNCTION()
	void RestartButtonOverlappedOnServer(); // thunk 0x145371fe0

	// slot 200, 0x1453e8ef0: Super, then the two server listeners (prefab Idx + event suffix) for the restart and practice buttons.
	virtual void LuauSlot200_BindGameData() override;
};
