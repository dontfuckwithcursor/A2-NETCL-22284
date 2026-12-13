// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14554b4d0): cited-game function CHANGED since CL 22284 (0x1454c0dc0); re-reconstruct from the 31419 binary
// NOTE: complete. All accessors go through the non-reflected FPostProcessSettings* at +0x28
// NOTE: (they never touch the reflected float UPROPERTYs at 0x30..0x50, nor the bOverride_ flags).
// NOTE: Reset 0x14554afd0 = GetWorld()->GetSubsystem<USpectatorManager>() (0x14551e220) -> USpectatorManager::RestoreSpectatorPostProcessSettings
// NOTE: 0x14554b4d0 (copies the 9 saved values back into the local player's camera).
#include "UPostProcessSettingsProxy.h"
#include "Engine/Scene.h"
#include "Engine/World.h"
#include "USpectatorManager.h"

// native thunk 0x14538dc20 (inlined)
float UPostProcessSettingsProxy::GetAutoExposureBias()
{
	return Settings->AutoExposureBias;
}

// native thunk 0x14538e5a0 (inlined)
void UPostProcessSettingsProxy::SetAutoExposureBias(float Value)
{
	Settings->AutoExposureBias = Value;
}

// native thunk 0x14538dc50 (inlined)
float UPostProcessSettingsProxy::GetBloomIntensity()
{
	return Settings->BloomIntensity;
}

// native thunk 0x14538e630 (inlined)
void UPostProcessSettingsProxy::SetBloomIntensity(float Value)
{
	Settings->BloomIntensity = Value;
}

// native thunk 0x14538dc80 (inlined)
float UPostProcessSettingsProxy::GetBloomThreshold()
{
	return Settings->BloomThreshold;
}

// native thunk 0x14538e6c0 (inlined)
void UPostProcessSettingsProxy::SetBloomThreshold(float Value)
{
	Settings->BloomThreshold = Value;
}

// native thunk 0x14538dcb0 (inlined)
float UPostProcessSettingsProxy::GetChromaticAberrationIntensity()
{
	return Settings->SceneFringeIntensity;
}

// native thunk 0x14538e750 (inlined)
void UPostProcessSettingsProxy::SetChromaticAberrationIntensity(float Value)
{
	Settings->SceneFringeIntensity = Value;
}

// native thunk 0x14538dda0 (inlined)
float UPostProcessSettingsProxy::GetDepthOfFieldFocalDistance()
{
	return Settings->DepthOfFieldFocalDistance;
}

// native thunk 0x14538e7e0 (inlined)
void UPostProcessSettingsProxy::SetDepthOfFieldFocalDistance(float Value)
{
	Settings->DepthOfFieldFocalDistance = Value;
}

// native thunk 0x14538ddd0 (inlined)
float UPostProcessSettingsProxy::GetDepthOfFieldFstop()
{
	return Settings->DepthOfFieldFstop;
}

// native thunk 0x14538e870 (inlined)
void UPostProcessSettingsProxy::SetDepthOfFieldFstop(float Value)
{
	Settings->DepthOfFieldFstop = Value;
}

// native thunk 0x14538de00 (inlined)
float UPostProcessSettingsProxy::GetDepthOfFieldSensorWidth()
{
	return Settings->DepthOfFieldSensorWidth;
}

// native thunk 0x14538e900 (inlined)
void UPostProcessSettingsProxy::SetDepthOfFieldSensorWidth(float Value)
{
	Settings->DepthOfFieldSensorWidth = Value;
}

// native thunk 0x14538e0e0 (inlined)
float UPostProcessSettingsProxy::GetMotionBlurAmount()
{
	return Settings->MotionBlurAmount;
}

// native thunk 0x14538ea20 (inlined)
void UPostProcessSettingsProxy::SetMotionBlurAmount(float Value)
{
	Settings->MotionBlurAmount = Value;
}

// native thunk 0x14538e1c0 (inlined)
float UPostProcessSettingsProxy::GetVignetteIntensity()
{
	return Settings->VignetteIntensity;
}

// native thunk 0x14538ec00 (inlined)
void UPostProcessSettingsProxy::SetVignetteIntensity(float Value)
{
	Settings->VignetteIntensity = Value;
}

// native thunk 0x14538e520 -> impl 0x14554afd0
void UPostProcessSettingsProxy::Reset()
{
	if (USpectatorManager* SpectatorManager = GetWorld()->GetSubsystem<USpectatorManager>())
	{
		SpectatorManager->RestoreSpectatorPostProcessSettings(); // 0x14554b4d0
	}
}
