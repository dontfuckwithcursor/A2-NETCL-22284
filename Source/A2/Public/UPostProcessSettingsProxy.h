// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "UPostProcessSettingsProxy.generated.h"


// shipping size 0x58
UCLASS(Blueprintable, BlueprintType)
class A2_API UPostProcessSettingsProxy : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	float BloomIntensity = 0.f; // 0x0030
	UPROPERTY()
	float BloomThreshold = 0.f; // 0x0034
	UPROPERTY()
	float DepthOfFieldFstop = 0.f; // 0x0038
	UPROPERTY()
	float DepthOfFieldFocalDistance = 0.f; // 0x003C
	UPROPERTY()
	float DepthOfFieldSensorWidth = 0.f; // 0x0040
	UPROPERTY()
	float ChromaticAberrationIntensity = 0.f; // 0x0044
	UPROPERTY()
	float MotionBlurAmount = 0.f; // 0x0048
	UPROPERTY()
	float VignetteIntensity = 0.f; // 0x004C
	UPROPERTY()
	float AutoExposureBias = 0.f; // 0x0050

	UFUNCTION()
	float GetAutoExposureBias(); // thunk 0x14538dc20
	UFUNCTION()
	float GetBloomIntensity(); // thunk 0x14538dc50
	UFUNCTION()
	float GetBloomThreshold(); // thunk 0x14538dc80
	UFUNCTION()
	float GetChromaticAberrationIntensity(); // thunk 0x14538dcb0
	UFUNCTION()
	float GetDepthOfFieldFocalDistance(); // thunk 0x14538dda0
	UFUNCTION()
	float GetDepthOfFieldFstop(); // thunk 0x14538ddd0
	UFUNCTION()
	float GetDepthOfFieldSensorWidth(); // thunk 0x14538de00
	UFUNCTION()
	float GetMotionBlurAmount(); // thunk 0x14538e0e0
	UFUNCTION()
	float GetVignetteIntensity(); // thunk 0x14538e1c0
	UFUNCTION()
	void Reset(); // thunk 0x14538e520
	UFUNCTION()
	void SetAutoExposureBias(float Value); // thunk 0x14538e5a0
	UFUNCTION()
	void SetBloomIntensity(float Value); // thunk 0x14538e630
	UFUNCTION()
	void SetBloomThreshold(float Value); // thunk 0x14538e6c0
	UFUNCTION()
	void SetChromaticAberrationIntensity(float Value); // thunk 0x14538e750
	UFUNCTION()
	void SetDepthOfFieldFocalDistance(float Value); // thunk 0x14538e7e0
	UFUNCTION()
	void SetDepthOfFieldFstop(float Value); // thunk 0x14538e870
	UFUNCTION()
	void SetDepthOfFieldSensorWidth(float Value); // thunk 0x14538e900
	UFUNCTION()
	void SetMotionBlurAmount(float Value); // thunk 0x14538ea20
	UFUNCTION()
	void SetVignetteIntensity(float Value); // thunk 0x14538ec00

	// Non-reflected (shipping +0x28): the post-process settings that every UFUNCTION accessor reads/writes.
	// Never assigned inside this class (ctor 0x1417791b0 only sets the vtable); the owner (ULuauCameraPlugin?) sets it.
	struct FPostProcessSettings* Settings = nullptr; // shipping +0x28
};
