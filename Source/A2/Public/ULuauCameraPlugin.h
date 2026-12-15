// @wip (CL 31419 delta)
// NOTE(Theo): BindLuauClasses 0x1455264a0 builds _G.Camera through A2LuauClasses; hand-edited, do NOT regen.
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "ULuauPlugin.h"
#include "ULuauCameraPlugin.generated.h"

class AActor;
class ULuauVM;
class UPostProcessSettingsProxy;
class USpectatorDebug;
class UCameraLoader;

// shipping size 0x130
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ULuauCameraPlugin : public UActorComponent, public ILuauPlugin
{
	GENERATED_BODY()

public:
	ULuauCameraPlugin(); // ctor 0x1455208b0
	UPROPERTY(EditAnywhere, Category="A2")
	TSubclassOf<AActor> TempGoalVFX; // 0x00B8
	UPROPERTY()
	TObjectPtr<UPostProcessSettingsProxy> PostProcessSettingsProxy; // 0x00C0
	UPROPERTY()
	TObjectPtr<USpectatorDebug> Debug; // 0x00C8

	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM); // thunk 0x145384690

	virtual void InitializeComponent() override; // slot 116, 0x145533390
	// ILuauPlugin slot 2, CL 31419 0x14553d150 (LuauCameraPlugin.cpp:155): gives each camera script its camera (a USpectatorCamera on its
	// own actor, reused when the script is reloaded) and the camera API globals.
	virtual void PreScriptLoad(ScriptInfo& Context) override;

	UCameraLoader* CameraLoader = nullptr; // shipping +0xB0 (non-reflected; Owner's UCameraLoader, cached in InitializeComponent)
};
