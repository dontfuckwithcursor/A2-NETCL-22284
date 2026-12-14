// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "URollbackPlayerConfig.generated.h"

class UCurveFloat;

// shipping size 0x2A0
UCLASS(Blueprintable, BlueprintType)
class A2_API URollbackPlayerConfig : public UObject
{
	GENERATED_BODY()

public:
	/** CL 31419 ctor 0x145390fa0: constant defaults plus value copies / pointers into the UAAConfig value block (+0x130 of
	 *  0x1452ffb20; the UA2Config shim here, CODE_DEVIATIONS D-31419-CONFIG). Names of the non-reflected members follow the
	 *  config keys; constants without a known reader keep their offset as name. */
	URollbackPlayerConfig();

	float Float028 = 0.6f;                         // +0x028
	float Float02C = 5.0f;                         // +0x02C
	float Float030 = 3000.0f;                      // +0x030
	float Float034 = 3000.0f;                      // +0x034
	const float* CfgBigChinDistance = nullptr;     // +0x038
	float Float040 = 400.0f;                       // +0x040
	float Float044 = 500.0f;                       // +0x044
	bool Bool048 = false;                          // +0x048
	float MaxThrusterSpeed = 0.f;                  // +0x04C (value copy of maxThrusterSpeed)
	const float* CfgMaxBigBoosterSpeed = nullptr;  // +0x050
	float SmallThrusterBeginStrength = 0.f;        // +0x058 (value copy)

	UPROPERTY(EditDefaultsOnly, Category="A2")
	float originalSmallThrusterBeginStrength = 0.f; // 0x005C

	float SmallThrusterEndStrength = 0.f;          // +0x060 (value copy)
	float SmallThrusterDeAccelAngleStartCos = 0.f; // +0x064 (cosf(smallThrusterDeAccelAngleStart * 0.017453292))
	const float* CfgSmallThrusterDeAccelMaxStrength = nullptr; // +0x068
	const float* CfgSmallThrusterBeginSpeedFalloff = nullptr;  // +0x070
	const float* CfgSmallThrusterEndSpeedFalloff = nullptr;    // +0x078
	const float* CfgBigBoosterStrength = nullptr;  // +0x080
	const bool* CfgEnableBrake = nullptr;          // +0x088
	const float* CfgBrakeStrength = nullptr;       // +0x090
	float HandCollisionRadius = 3.65f;             // +0x098 (rollback hand spheres, 0x145529f00)
	const float* CfgHeadBounceRestitution = nullptr; // +0x0A0
	const float* CfgHeadBounceFriction = nullptr;  // +0x0A8
	const float* CfgMinVelForSlide = nullptr;      // +0x0B0
	const float* CfgHandsNoSlideImpactAngle = nullptr; // +0x0B8
	const float* CfgSlidingNormalForceMin = nullptr; // +0x0C0
	const float* CfgSlidingNormalForceMax = nullptr; // +0x0C8
	const float* CfgSlidingFrictionStrength = nullptr; // +0x0D0
	const bool* CfgEnableEasyPaddleSpeedGain = nullptr; // +0x0D8
	float GrabFrictionStrength = 6600.0f;          // +0x0E0 (FA2PawnHandSurfaceState::FrictionStrength with grab friction)
	const bool* CfgGrabIncreasesFriction = nullptr; // +0x0E8
	const bool* CfgEnableMagnetHands = nullptr;    // +0x0F0
	const bool* CfgCanMagnetHandStopAnySurface = nullptr; // +0x0F8
	bool Bool100 = true;                           // +0x100
	bool bEnableThrusters = false;                 // +0x101 (value copy of enableThrusters)
	bool Bool102 = false;                          // +0x102

	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UCurveFloat> clampPushOffGainedSpeedCurve; // 0x0108
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UCurveFloat> clampPushOffBaseSpeedCurve; // 0x0110
	UPROPERTY()
	TObjectPtr<UCurveFloat> PushOffSpeedCurve; // 0x0118

	const float* CfgHoldingPushOffMultiplier = nullptr;      // +0x120
	const bool* CfgPushOffAlwaysAdds = nullptr;              // +0x128
	const bool* CfgPushOffMomentumProjects = nullptr;        // +0x130
	const float* CfgPushOffWindowInSecs = nullptr;           // +0x138
	const float* CfgInitialPushOffMaxSpeedDelta = nullptr;   // +0x140
	const bool* CfgEnableChargeBoost = nullptr;              // +0x148
	const float* CfgChargeBoostStunnerDuration = nullptr;    // +0x150
	const bool* CfgEnableThrustersCausesDeAccel = nullptr;   // +0x158
	const bool* CfgEnableThrustersCancelGravity = nullptr;   // +0x160
	const bool* CfgEnableUpDirThrustersCancelGravity = nullptr; // +0x168
	const bool* CfgEnableThrustersFixedVerticalAccel = nullptr; // +0x170
	const float* CfgPushOffMomentumGainCooldown = nullptr;   // +0x178
	const float* CfgPushOffMomentumBounce = nullptr;         // +0x180
	const float* CfgSpeedDecayStart = nullptr;               // +0x188
	const float* CfgSpeedDecayEnd = nullptr;                 // +0x190
	const float* CfgSpeedDecayStartRate = nullptr;           // +0x198
	const float* CfgSpeedDecayEndRate = nullptr;             // +0x1A0
	const bool* CfgDoSpeedDecay = nullptr;                   // +0x1A8
	const bool* CfgDoSpeedDecayWhileHolding = nullptr;       // +0x1B0
	const bool* CfgEnableStaticGrabbing = nullptr;           // +0x1B8
	float Float1C0 = 30.0f;                        // +0x1C0
	int32 Int1C4 = 5;                              // +0x1C4
	float Float1C8 = 6400.0f;                      // +0x1C8 (qword store 0x45C80000)
	float Float1CC = 0.0f;                         // +0x1CC
	float Float1D0 = 6900.0f;                      // +0x1D0
	float Float1D4 = 20.0f;                        // +0x1D4
	float Float1D8 = 2000.0f;                      // +0x1D8
	float Float1DC = 300.0f;                       // +0x1DC
	float Float1E0 = 300.0f;                       // +0x1E0
	float Float1E4 = 1000.0f;                      // +0x1E4

	UPROPERTY(EditDefaultsOnly, Category="A2")
	TEnumAsByte<ERotationMode> defaultRotationMode; // 0x01E8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float smoothTurnSpeed = 0.f; // 0x01EC
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float ReorientTurnSpeedDampener = 0.f; // 0x01F0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float smoothReorientationSpeed = 0.f; // 0x01F4
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	FHandReorientationParams HandReorientationParams; // 0x01F8

	const float* CfgFrictionClimbFrictionStrength = nullptr;     // +0x218
	const float* CfgFrictionClimbGripFrictionStrength = nullptr; // +0x220
	float StrongFrictionClimbImpactSurfaceAngleThreshold = -0.70710677f; // +0x228 (22284 AVRPawn names)
	float WeakFrictionClimbImpactSurfaceAngleThreshold = -0.25881907f;   // +0x22C
	float FrictionClimbTimeLimitStrong = 0.25f;    // +0x230
	float FrictionClimbTimeLimitWeakening = 1.0f;  // +0x234
	float FrictionClimbSlipDuration = 1.0f;        // +0x238
	const bool* CfgShouldClampSpeedOnGrabbed = nullptr;  // +0x240
	const float* CfgClampSpeedOnGrabbed = nullptr;       // +0x248
	const bool* CfgStunOnTackle = nullptr;               // +0x250
	const bool* CfgStunSelfOnTackle = nullptr;           // +0x258
	const bool* CfgTackleEnemyTeamOnly = nullptr;        // +0x260
	const bool* CfgLeechAlsoTackles = nullptr;           // +0x268
	const float* CfgTackleMinSpeed = nullptr;            // +0x270
	const float* CfgTackleBehindLeechAngle = nullptr;    // +0x278
	const float* CfgTackleMinLeechSpeed = nullptr;       // +0x280
	const float* CfgTackleMinDropSpeed = nullptr;        // +0x288
	const float* CfgTackleDisableGrabTime = nullptr;     // +0x290
	const float* CfgTackleAnchorTackleSpeed = nullptr;   // +0x298
};
