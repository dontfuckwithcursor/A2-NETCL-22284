// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 1 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: complete. ctor 0x14537db80 (forwards the incoming FObjectInitializer to UDataAsset). No game overrides (vtables.json was wrong for this class).
#include "UGrabConfig.h"

// 0x14537db80
UGrabConfig::UGrabConfig(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	historyMaxTime = 0.1f;
	throwSpeedMultiplier = 1.f;
	maxLostTrackingEstimatedPoints = 2;
	linVelThrowMulti = 1.f;
	angVelIntoLinVelThrowMulti = 0.f;
	allowReleaseDampening = false;
}
