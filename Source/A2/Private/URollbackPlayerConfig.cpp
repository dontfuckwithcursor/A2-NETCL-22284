#include "URollbackPlayerConfig.h"

#include "A2ConfigSchema.h"
#include "UA2Config.h"

// CL 31419 ctor 0x145390fa0. Every key read calls 0x1452ffb20 (the owning UAAConfig) and adds the key offset to its value block
// (+0x130); the UA2Config shim stands in for that block (CODE_DEVIATIONS D-31419-CONFIG). Constant members are member initialisers.
URollbackPlayerConfig::URollbackPlayerConfig()
{
	uint8* Values = UA2Config::GetConfigValues(this);
	CfgBigChinDistance = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::bigChinDistance); // +0x038
	MaxThrusterSpeed = *A2ConfigValuePtr<const float>(Values, A2ConfigKeys::maxThrusterSpeed); // +0x04C
	CfgMaxBigBoosterSpeed = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::maxBigBoosterSpeed); // +0x050
	SmallThrusterBeginStrength = *A2ConfigValuePtr<const float>(Values, A2ConfigKeys::smallThrusterBeginStrength); // +0x058
	originalSmallThrusterBeginStrength = 400.0f; // +0x05C
	SmallThrusterEndStrength = *A2ConfigValuePtr<const float>(Values, A2ConfigKeys::smallThrusterEndStrength); // +0x060
	SmallThrusterDeAccelAngleStartCos = cosf(*A2ConfigValuePtr<const float>(Values, A2ConfigKeys::smallThrusterDeAccelAngleStart) * 0.017453292f); // +0x064
	CfgSmallThrusterDeAccelMaxStrength = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::smallThrusterDeAccelMaxStrength); // +0x068
	CfgSmallThrusterBeginSpeedFalloff = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::smallThrusterBeginSpeedFalloff); // +0x070
	CfgSmallThrusterEndSpeedFalloff = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::smallThrusterEndSpeedFalloff); // +0x078
	CfgBigBoosterStrength = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::bigBoosterStrength); // +0x080
	CfgEnableBrake = A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::enableBrake); // +0x088
	CfgBrakeStrength = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::brakeStrength); // +0x090
	CfgHeadBounceRestitution = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::headBounceRestitution); // +0x0A0
	CfgHeadBounceFriction = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::headBounceFriction); // +0x0A8
	CfgMinVelForSlide = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::minVelForSlide); // +0x0B0
	CfgHandsNoSlideImpactAngle = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::handsNoSlideImpactAngle); // +0x0B8
	CfgSlidingNormalForceMin = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::slidingNormalForceMin); // +0x0C0
	CfgSlidingNormalForceMax = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::slidingNormalForceMax); // +0x0C8
	CfgSlidingFrictionStrength = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::slidingFrictionStrength); // +0x0D0
	CfgEnableEasyPaddleSpeedGain = A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::enableEasyPaddleSpeedGain); // +0x0D8
	CfgGrabIncreasesFriction = A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::grabIncreasesFriction); // +0x0E8
	CfgEnableMagnetHands = A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::enableMagnetHands); // +0x0F0
	CfgCanMagnetHandStopAnySurface = A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::canMagnetHandStopAnySurface); // +0x0F8
	bEnableThrusters = *A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::enableThrusters); // +0x101
	PushOffSpeedCurve = nullptr; // +0x118
	CfgHoldingPushOffMultiplier = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::holdingPushOffMultiplier); // +0x120
	CfgPushOffAlwaysAdds = A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::pushOffAlwaysAdds); // +0x128
	CfgPushOffMomentumProjects = A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::pushOffMomentumProjects); // +0x130
	CfgPushOffWindowInSecs = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::pushOffWindowInSecs); // +0x138
	CfgInitialPushOffMaxSpeedDelta = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::initialPushOffMaxSpeedDelta); // +0x140
	CfgEnableChargeBoost = A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::enableChargeBoost); // +0x148
	CfgChargeBoostStunnerDuration = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::chargeBoostStunnerDuration); // +0x150
	CfgEnableThrustersCausesDeAccel = A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::enableThrustersCausesDeAccel); // +0x158
	CfgEnableThrustersCancelGravity = A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::enableThrustersCancelGravity); // +0x160
	CfgEnableUpDirThrustersCancelGravity = A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::enableUpDirThrustersCancelGravity); // +0x168
	CfgEnableThrustersFixedVerticalAccel = A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::enableThrustersFixedVerticalAccel); // +0x170
	CfgPushOffMomentumGainCooldown = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::pushOffMomentumGainCooldown); // +0x178
	CfgPushOffMomentumBounce = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::pushOffMomentumBounce); // +0x180
	CfgSpeedDecayStart = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::speedDecayStart); // +0x188
	CfgSpeedDecayEnd = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::speedDecayEnd); // +0x190
	CfgSpeedDecayStartRate = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::speedDecayStartRate); // +0x198
	CfgSpeedDecayEndRate = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::speedDecayEndRate); // +0x1A0
	CfgDoSpeedDecay = A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::doSpeedDecay); // +0x1A8
	CfgDoSpeedDecayWhileHolding = A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::doSpeedDecayWhileHolding); // +0x1B0
	CfgEnableStaticGrabbing = A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::enableStaticGrabbing); // +0x1B8
	defaultRotationMode = (ERotationMode)9; // +0x1E8
	smoothTurnSpeed = 300.0f; // +0x1EC
	ReorientTurnSpeedDampener = 0.001f; // +0x1F0
	smoothReorientationSpeed = 300.0f; // +0x1F4
	HandReorientationParams.ReorientationScale = 0.3f; // +0x1F8
	HandReorientationParams.LerpIn = 5.0f; // qword store +0x1FC = 0x40A00000
	HandReorientationParams.LerpOut = 0.0f;
	HandReorientationParams.LerpOutRangeDegrees = 10.0f;
	HandReorientationParams.MinHorizontalSwimHandSpeed = 0.5f;
	HandReorientationParams.LingerTime = 0.05f;
	HandReorientationParams.bRequireSurfaceContact = false;
	CfgFrictionClimbFrictionStrength = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::FrictionClimbFrictionStrength); // +0x218
	CfgFrictionClimbGripFrictionStrength = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::FrictionClimbGripFrictionStrength); // +0x220
	CfgShouldClampSpeedOnGrabbed = A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::shouldClampSpeedOnGrabbed); // +0x240
	CfgClampSpeedOnGrabbed = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::clampSpeedOnGrabbed); // +0x248
	CfgStunOnTackle = A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::stunOnTackle); // +0x250
	CfgStunSelfOnTackle = A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::stunSelfOnTackle); // +0x258
	CfgTackleEnemyTeamOnly = A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::tackleEnemyTeamOnly); // +0x260
	CfgLeechAlsoTackles = A2ConfigValuePtr<const bool>(Values, A2ConfigKeys::leechAlsoTackles); // +0x268
	CfgTackleMinSpeed = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::tackleMinSpeed); // +0x270
	CfgTackleBehindLeechAngle = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::tackleBehindLeechAngle); // +0x278
	CfgTackleMinLeechSpeed = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::tackleMinLeechSpeed); // +0x280
	CfgTackleMinDropSpeed = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::tackleMinDropSpeed); // +0x288
	CfgTackleDisableGrabTime = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::tackleDisableGrabTime); // +0x290
	CfgTackleAnchorTackleSpeed = A2ConfigValuePtr<const float>(Values, A2ConfigKeys::tackleAnchorTackleSpeed); // +0x298
}
