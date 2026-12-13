// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Engine/LocalPlayer.h"
#include "UImGuiDebuggable.h"
#include "ULevelEditorLocalPlayer.h"
#include "UA2LocalPlayer.generated.h"


// shipping size 0x310
UCLASS(Blueprintable, BlueprintType, Config=Engine, Transient)
class A2_API UA2LocalPlayer : public ULocalPlayer, public IImGuiDebuggable, public ILevelEditorLocalPlayer
{
	GENERATED_BODY()

public:
	UA2LocalPlayer();

	virtual FSceneView* CalcSceneView(class FSceneViewFamily* ViewFamily, FVector& OutViewLocation, FRotator& OutViewRotation,
		FViewport* Viewport, class FViewElementDrawer* ViewDrawer = nullptr, int32 StereoViewIndex = INDEX_NONE) override; // slot 94, 0x1453eef30
	virtual FString GetGameLoginOptions() const override; // slot 107, 0x140ff2980 (folded "return empty FString")

	/** shipping 0x1453e7c80 = ILevelEditorLocalPlayer I-vtable +0x10 (by-value FVector2D: caller 0x145307450 copies each argument).
	 *  Enables the off-axis projection used by CalcSceneView: the view renders only the [Min, Max] pixel rect of a ViewportSize viewport. */
	virtual void SetOffAxisProjection(FVector2D InViewportSize, FVector2D InMin, FVector2D InMax) override;

	/** shipping 0x145321d50 = IImGuiDebuggable I-vtable +0x18: returns the ImGui debug path. */
	virtual FString Unknown_ImGuiSlot3() override;

	bool bUseOffAxisProjection = false; // shipping +0x2D8
	bool bFlag2D9 = false;              // shipping +0x2D9 (zeroed by the ctor; no reader found)
	FVector2D OffAxisMin;               // shipping +0x2E0
	FVector2D OffAxisMax;               // shipping +0x2F0
	FVector2D OffAxisViewportSize;      // shipping +0x300
};
