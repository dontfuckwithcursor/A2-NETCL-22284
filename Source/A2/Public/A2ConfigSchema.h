// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// A2 config schema (non-reflected). Shipping: built by the static initialiser 0x140ef6590[22284], root pointer qword_149C54D10,
// node vtables 0x148515ed8 (float) / 0x148515ea8 (bool) / 0x148515ec0 (string) / 0x148520688 (group).
// Every config key is a global FA2ConfigKey whose Offset is resolved once at static init (inits 0x140efcc80[22284]..0x140eff4a0[22284]).
// A value lives at UA2Config::GetConfigValues(Context) + Key.Offset + 1 (shipping reads it inline at every use).
// Generated from the shipping builder by C:\RE\scripts\cfg (extract/keys/gen); 215 keys, 13 groups, layout size 0x36B.
#pragma once

#include "CoreMinimal.h"

// byte_14957CD60 / byte_14957CD61 / byte_14957CD62
enum class EA2ConfigValueType : int32
{
	Group = 0,
	Bool = 2,
	Float = 3,
	String = 4,
};

class A2_API FA2ConfigSchemaNode
{
public:
	virtual ~FA2ConfigSchemaNode() = default; // slot 0
	virtual void Layout() = 0;                // slot 1: assigns End (leaves) / child offsets (groups)
	virtual void WriteDefault(void* Out) const {} // slot 2: group = shared `ret 0` stub 0x140faad80

	int32 Size = 0;     // +0x08
	int32 Offset = 0;   // +0x0C (written by the parent group's Layout)
	int32 End = 0;      // +0x10
	int32 bIsGroup = 0; // +0x14 (1 for groups: set at the end of the group ctor 0x14530e4a0)
	EA2ConfigValueType Type = EA2ConfigValueType::Group; // +0x18
	FName Name;         // +0x1C
	int32 Unused24 = 0; // +0x24 (never written by shipping)
};

// Leaf ctors are inlined in the builder: Size = sizeof(T), +0x10 = 0, Type, Name, Default.
template<typename T, EA2ConfigValueType InType>
class TA2ConfigSchemaLeaf : public FA2ConfigSchemaNode
{
public:
	TA2ConfigSchemaLeaf(FName InName, T InDefault)
		: Default(MoveTemp(InDefault))
	{
		Size = sizeof(T);
		Type = InType;
		Name = InName;
	}

	// 0x145301e30 (shared by all leaf types)
	virtual void Layout() override
	{
		End = Size + Offset;
	}

	// 0x145301e60 (float), 0x145301e50 (bool), 0x145301e70 (string)
	virtual void WriteDefault(void* Out) const override
	{
		*static_cast<T*>(Out) = Default;
	}

	T Default; // +0x28
};

using FA2ConfigSchemaFloat = TA2ConfigSchemaLeaf<float, EA2ConfigValueType::Float>;   // 48 bytes
using FA2ConfigSchemaBool = TA2ConfigSchemaLeaf<bool, EA2ConfigValueType::Bool>;      // 48 bytes
using FA2ConfigSchemaString = TA2ConfigSchemaLeaf<FString, EA2ConfigValueType::String>; // 56 bytes (ctor 0x1452dbf90[22284])

class A2_API FA2ConfigSchemaGroup : public FA2ConfigSchemaNode
{
public:
	FA2ConfigSchemaGroup(FName InName, const TArray<FA2ConfigSchemaNode*>& InChildren); // 0x14530e4a0
	virtual ~FA2ConfigSchemaGroup() override = default; // 0x14530dcd0: frees ChildMap and Children only (children are not deleted)
	virtual void Layout() override;                                                     // 0x14530dc20

	// 0x1452db0f0[22284]: ChildMap.FindChecked(InName), returned by value (no check in shipping).
	FA2ConfigSchemaNode* GetChild(FName InName) const;

	int32 Unused28 = 0;                          // +0x28 (ctor writes 0)
	TArray<FA2ConfigSchemaNode*> Children;       // +0x30
	TMap<FName, FA2ConfigSchemaNode*> ChildMap;  // +0x40
};

// qword_149C54D10, built by the static initialiser 0x140ef6590[22284].
extern A2_API FA2ConfigSchemaGroup* GA2ConfigSchema;

// The config value block: UA2Config +0x30 and the static default block unk_149C55080 (static init 0x140ef64e0[22284]).
// A value lives at (uint8*)Block + Key.Offset + 1, i.e. inside Values.
struct A2_API FA2ConfigValueBlock
{
	// 0x1452db510[22284]: zero the flag byte and both value copies (0x55F bytes each), then write every schema default into Values.
	explicit FA2ConfigValueBlock(const FA2ConfigSchemaGroup* Schema);

	uint8 Flag000;                 // +0x000 (ctor writes 0; use unknown)
	uint8 Values[0x55F];           // +0x001 current values (schema layout size is 0x36B; the buffer is fixed at 0x55F)
	uint8 OverrideFlags[0x55F];    // +0x560 per value (same offset as in Values, no +1): non-zero when the value overrides class defaults
	                               // (read e.g. by UPropMovementComponent::BeginPlay 0x14546f130 as block + Offset + 0x560); zeroed by the ctor
	uint8 Pad_ABF;                 // +0xABF
	TMap<int32, TArray<TDelegate<void(const uint8*)>>> Subscribers; // +0xAC0, keyed by value offset; void(const uint8* Value) per the three Blueprint subscriber lambdas (0x1453970a0/860/8b0)
};

// unk_149C55080: used by UA2Config::GetConfigValues when there is no world / UA2Config.
extern A2_API FA2ConfigValueBlock GA2ConfigDefaultValues;

// A config key: the value's offset in the config value block, resolved once at static init.
struct A2_API FA2ConfigKey
{
	// Inlined at each root-level key's static init (e.g. 0x140efd130[22284] "canFly").
	FA2ConfigKey(const FA2ConfigSchemaGroup* Root, FName Key);
	// 0x1452dadd0[22284] (keys inside a group, e.g. 0x140efd160[22284] "ballSettings.canHold").
	FA2ConfigKey(const FA2ConfigSchemaGroup* Root, FName Group, FName Key);

	int32 Offset; // +0x00
};

#if !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(FA2ConfigSchemaNode, Name) == 0x1C, "shipping layout");
static_assert(sizeof(FA2ConfigSchemaFloat) == 48 && sizeof(FA2ConfigSchemaBool) == 48 && sizeof(FA2ConfigSchemaString) == 56, "shipping layout");
static_assert(STRUCT_OFFSET(FA2ConfigSchemaGroup, Children) == 0x30 && sizeof(FA2ConfigSchemaGroup) == 0x90, "shipping layout");
#endif
static_assert(STRUCT_OFFSET(FA2ConfigValueBlock, OverrideFlags) == 0x560 && STRUCT_OFFSET(FA2ConfigValueBlock, Subscribers) == 0xAC0, "shipping layout");
static_assert(sizeof(FA2ConfigValueBlock) == 0xB10, "shipping layout (UA2Config +0x30..+0xB40)");

// Key globals (shipping address of each Offset in the comment). Value type in brackets.
namespace A2ConfigKeys
{
	// config
	extern A2_API FA2ConfigKey allowSpectatorVoip; // 0x149c55048[22284] [bool]
	// config.ballSettings
	extern A2_API FA2ConfigKey angularDamping; // 0x149c54f88[22284] [float]
	extern A2_API FA2ConfigKey angularDampingWhenStopped; // 0x149c54f8c[22284] [float]
	extern A2_API FA2ConfigKey applyMagnusEffect; // 0x149c54f98[22284] [bool]
	// config.ticketSettings
	extern A2_API FA2ConfigKey awayMaxVerifiedTickets; // 0x149c54fa8[22284] [float]
	// config.ballSettings
	extern A2_API FA2ConfigKey ballHolderTerminalVelocity; // 0x149c54f54[22284] [float]
	// config.player
	extern A2_API FA2ConfigKey bigBoosterOnHand; // 0x149c54d60[22284] [bool]
	extern A2_API FA2ConfigKey bigBoosterStrength; // 0x149c54d4c[22284] [float]
	extern A2_API FA2ConfigKey bigChinDistance; // 0x149c54eb8[22284] [float]
	// config.stationConfig
	extern A2_API FA2ConfigKey BoardTextureUrl1; // 0x149c54ff8[22284] [FString]
	extern A2_API FA2ConfigKey BoardTextureUrl2; // 0x149c54ffc[22284] [FString]
	extern A2_API FA2ConfigKey BoardTextureUrl3; // 0x149c55000[22284] [FString]
	extern A2_API FA2ConfigKey BoardTextureUrl4; // 0x149c55004[22284] [FString]
	extern A2_API FA2ConfigKey BoardTextureUrl5; // 0x149c55008[22284] [FString]
	extern A2_API FA2ConfigKey BoardTextureUrl6; // 0x149c5500c[22284] [FString]
	// config.player
	extern A2_API FA2ConfigKey boostForceCostRate; // 0x149c54e08[22284] [float]
	extern A2_API FA2ConfigKey boostImpulseCooldown; // 0x149c54e00[22284] [float]
	extern A2_API FA2ConfigKey boostImpulseCost; // 0x149c54e04[22284] [float]
	extern A2_API FA2ConfigKey boostPowerFactor; // 0x149c54df0[22284] [float]
	extern A2_API FA2ConfigKey boostRechargeDelay; // 0x149c54dfc[22284] [float]
	extern A2_API FA2ConfigKey boostRechargeRate; // 0x149c54df8[22284] [float]
	// config.ballSettings
	extern A2_API FA2ConfigKey bounceMode; // 0x149c54f70[22284] [float]
	// config.player
	extern A2_API FA2ConfigKey brakeHighSpeedThreshold; // 0x149c54d24[22284] [float]
	extern A2_API FA2ConfigKey brakeStrength; // 0x149c54d1c[22284] [float]
	// config.ballSettings
	extern A2_API FA2ConfigKey brakeStrengthWhileHolding; // 0x149c54f3c[22284] [float]
	// config
	extern A2_API FA2ConfigKey canFly; // 0x149c54fd0[22284] [bool]
	// config.ballSettings
	extern A2_API FA2ConfigKey canHold; // 0x149c54f34[22284] [bool]
	// config.player
	extern A2_API FA2ConfigKey canMagnetHandStopAnySurface; // 0x149c54ecc[22284] [bool]
	extern A2_API FA2ConfigKey canTackleInitiator; // 0x149c54e5c[22284] [bool]
	extern A2_API FA2ConfigKey chargeBoostStrength; // 0x149c54d50[22284] [float]
	extern A2_API FA2ConfigKey chargeBoostStunnerDuration; // 0x149c54d98[22284] [float]
	extern A2_API FA2ConfigKey clampSpeedOnGrabbed; // 0x149c54e78[22284] [float]
	extern A2_API FA2ConfigKey clientPredictedHits; // 0x149c54eb4[22284] [bool]
	extern A2_API FA2ConfigKey combineBallPushbackStrength; // 0x149c54ed4[22284] [float]
	// config.featureFlags
	extern A2_API FA2ConfigKey CoolFeatureString; // 0x149c54fe4[22284] [FString]
	// config.ballSettings
	extern A2_API FA2ConfigKey crossSpinAngularDecayFactor; // 0x149c54f6c[22284] [float]
	extern A2_API FA2ConfigKey crossSpinCurveStrength; // 0x149c54f68[22284] [float]
	// config
	extern A2_API FA2ConfigKey debugMovingActorSpeed; // 0x149c54fd4[22284] [float]
	// config.player
	extern A2_API FA2ConfigKey defaultPlayerGravity; // 0x149c54d18[22284] [float]
	// config
	extern A2_API FA2ConfigKey defaultUsername; // 0x149c54fcc[22284] [FString]
	extern A2_API FA2ConfigKey developmentBotBehavior; // 0x149c54ff0[22284] [FString]
	extern A2_API FA2ConfigKey developmentInsightsProfileURL; // 0x149c54fec[22284] [FString]
	// config.spectator
	extern A2_API FA2ConfigKey disableNetworkPrioritization; // 0x149c55054[22284] [bool]
	// config.player
	extern A2_API FA2ConfigKey discInteractionDebug; // 0x149c54eb0[22284] [bool]
	extern A2_API FA2ConfigKey doRollbackAlwaysPushback; // 0x149d71700 [bool]
	extern A2_API FA2ConfigKey doRollbackCombineVel; // 0x149d716f8 [bool]
	extern A2_API FA2ConfigKey doRollbackPlayerPushback; // 0x149d71710 [bool]
	extern A2_API FA2ConfigKey doSpeedDecay; // 0x149c54e94[22284] [bool]
	extern A2_API FA2ConfigKey doTackleballSpeedDecay; // 0x149c54e90[22284] [bool]
	// config.ballSettings
	extern A2_API FA2ConfigKey effectiveMass; // 0x149c54f94[22284] [float]
	// config.player
	extern A2_API FA2ConfigKey enableBallControlHandling; // 0x149d71470 [bool]
	extern A2_API FA2ConfigKey enableBallDragAfterHit; // 0x149c54de0[22284] [bool]
	extern A2_API FA2ConfigKey enableBallDragAlwaysOn; // 0x149c54de4[22284] [bool]
	extern A2_API FA2ConfigKey enableBallDragSpinBounces; // 0x149c54de8[22284] [bool]
	extern A2_API FA2ConfigKey enableBallPaddleHandling; // 0x149d71480 [bool]
	extern A2_API FA2ConfigKey enableBallPhysicsHandling; // 0x149c54dc4[22284] [bool]
	extern A2_API FA2ConfigKey enableBoost; // 0x149c54d78[22284] [bool]
	extern A2_API FA2ConfigKey enableBoostEconomy; // 0x149c54df4[22284] [bool]
	extern A2_API FA2ConfigKey enableBrake; // 0x149c54d7c[22284] [bool]
	extern A2_API FA2ConfigKey enableChargeBoost; // 0x149c54d94[22284] [bool]
	extern A2_API FA2ConfigKey enableEasyPaddleSpeedGain; // 0x149c54db4[22284] [bool]
	extern A2_API FA2ConfigKey enableEdgeOnlyStaticGrabbing; // 0x149c54d88[22284] [bool]
	extern A2_API FA2ConfigKey enableEnemyPlayerGrab; // 0x149c54dec[22284] [bool]
	extern A2_API FA2ConfigKey enableGrabBoost; // 0x149c54d9c[22284] [bool]
	extern A2_API FA2ConfigKey enableHandCollision; // 0x149c54e38[22284] [bool]
	extern A2_API FA2ConfigKey enableHandPropBounce; // 0x149c54d90[22284] [bool]
	extern A2_API FA2ConfigKey enableHeartBall; // 0x149d71358 [bool]
	extern A2_API FA2ConfigKey enableHockeyStop; // 0x149c54da4[22284] [bool]
	extern A2_API FA2ConfigKey enableLaserPointers; // 0x149c54e3c[22284] [bool]
	extern A2_API FA2ConfigKey enableMagnetBall; // 0x149c54ebc[22284] [bool]
	extern A2_API FA2ConfigKey enableMagnetHands; // 0x149c54dbc[22284] [bool]
	// config.networkingSettings
	extern A2_API FA2ConfigKey enableNetFiltering; // 0x149c54fc8[22284] [bool]
	// config.player
	extern A2_API FA2ConfigKey enablePalmCollisionOffset; // 0x149c54dac[22284] [bool]
	extern A2_API FA2ConfigKey enablePalmStop; // 0x149c54da8[22284] [bool]
	extern A2_API FA2ConfigKey enablePrototypeHandBallVisuals; // 0x149c54dcc[22284] [bool]
	extern A2_API FA2ConfigKey enablePunch; // 0x149c54d8c[22284] [bool]
	// config
	extern A2_API FA2ConfigKey enableRoboRoaches; // 0x149c55044[22284] [bool]
	// config.serverReplaySettings
	extern A2_API FA2ConfigKey enableServerReplays; // 0x149c54fbc[22284] [bool]
	// config.player
	extern A2_API FA2ConfigKey enableStaticGrabbing; // 0x149c54d84[22284] [bool]
	extern A2_API FA2ConfigKey enableThrowReleaseDampening; // 0x149c54da0[22284] [bool]
	extern A2_API FA2ConfigKey enableThrusters; // 0x149c54d64[22284] [bool]
	extern A2_API FA2ConfigKey enableThrustersCancelGravity; // 0x149c54d6c[22284] [bool]
	extern A2_API FA2ConfigKey enableThrustersCausesDeAccel; // 0x149c54d68[22284] [bool]
	extern A2_API FA2ConfigKey enableThrustersFixedVerticalAccel; // 0x149c54d74[22284] [bool]
	extern A2_API FA2ConfigKey enableTools; // 0x149c54d80[22284] [bool]
	extern A2_API FA2ConfigKey EnableTouchUI; // 0x149c54f30[22284] [bool]
	extern A2_API FA2ConfigKey enableUpDirThrustersCancelGravity; // 0x149c54d70[22284] [bool]
	// config.instantReplaySettings
	extern A2_API FA2ConfigKey enabled; // 0x149d718c8 [bool]
	// config.ballSettings
	extern A2_API FA2ConfigKey frictionAffectsBounceDirection; // 0x149c54f5c[22284] [bool]
	extern A2_API FA2ConfigKey frictionBounceScale; // 0x149c54f60[22284] [float]
	// config.player
	extern A2_API FA2ConfigKey FrictionClimbFrictionStrength; // 0x149c54f20[22284] [float]
	extern A2_API FA2ConfigKey FrictionClimbGripFrictionStrength; // 0x149c54f24[22284] [float]
	extern A2_API FA2ConfigKey grabIncreasesFriction; // 0x149c54db8[22284] [bool]
	// config.ballSettings
	extern A2_API FA2ConfigKey gravityScale; // 0x149c54f48[22284] [float]
	// config
	extern A2_API FA2ConfigKey halfcourtMode1; // 0x149c54fdc[22284] [bool]
	extern A2_API FA2ConfigKey halfcourtMode2; // 0x149c54fe0[22284] [bool]
	// config.player
	extern A2_API FA2ConfigKey handsNoSlideImpactAngle; // 0x149c54e24[22284] [float]
	extern A2_API FA2ConfigKey headBounceFriction; // 0x149c54e10[22284] [float]
	extern A2_API FA2ConfigKey headBounceRestitution; // 0x149c54e0c[22284] [float]
	extern A2_API FA2ConfigKey hideBallDuringMagnetHand; // 0x149c54ddc[22284] [bool]
	extern A2_API FA2ConfigKey hideBallOnGripButton; // 0x149c54dd8[22284] [bool]
	extern A2_API FA2ConfigKey hideBallWhenHoldingObject; // 0x149c54dd0[22284] [bool]
	extern A2_API FA2ConfigKey hideBallWhenNotColliding; // 0x149c54dd4[22284] [bool]
	// config.instantReplaySettings
	extern A2_API FA2ConfigKey highQuality; // 0x149d718d0 [bool]
	// config.player
	extern A2_API FA2ConfigKey highSpeedBrakeStrength; // 0x149c54d20[22284] [float]
	// config.ticketSettings
	extern A2_API FA2ConfigKey homeMaxVerifiedTickets; // 0x149c54fa4[22284] [float]
	// config.player
	extern A2_API FA2ConfigKey initialPushOffMaxSpeedDelta; // 0x149c54e18[22284] [float]
	// config.ballSettings
	extern A2_API FA2ConfigKey kineticFriction; // 0x149c54f80[22284] [float]
	// config.stationConfig
	extern A2_API FA2ConfigKey kingsCourtTeamLogosUrl; // 0x149c5503c[22284] [FString]
	// config.player
	extern A2_API FA2ConfigKey magnetBallDotOffset; // 0x149c54ec8[22284] [float]
	extern A2_API FA2ConfigKey magnetBallStrength; // 0x149c54ec4[22284] [float]
	extern A2_API FA2ConfigKey magnetBallUsesGrip; // 0x149c54ec0[22284] [bool]
	// config.ballSettings
	extern A2_API FA2ConfigKey magnusEffectFactor; // 0x149c54f9c[22284] [float]
	// config
	extern A2_API FA2ConfigKey manualResetTrigger; // 0x149c54fe8[22284] [float]
	// config.ballSettings
	extern A2_API FA2ConfigKey massDistribution; // 0x149c54f74[22284] [float]
	// config.player
	extern A2_API FA2ConfigKey maxBigBoosterSpeed; // 0x149c54d54[22284] [float]
	// config.serverReplaySettings
	extern A2_API FA2ConfigKey maxDurationSeconds; // 0x149c54fc0[22284] [float]
	extern A2_API FA2ConfigKey maxSizeMb; // 0x149c54fc4[22284] [float]
	// config.ballSettings
	extern A2_API FA2ConfigKey maxSpeed; // 0x149c54f44[22284] [float]
	// config.player
	extern A2_API FA2ConfigKey maxThrusterSpeed; // 0x149c54d58[22284] [float]
	extern A2_API FA2ConfigKey minVelForSlide; // 0x149c54e28[22284] [float]
	// config.instantReplaySettings
	extern A2_API FA2ConfigKey notablePlayerDistance; // 0x149d718b8 [float]
	// config.outOfBoundsSettings
	extern A2_API FA2ConfigKey outOfBoundsMode; // 0x149c55040[22284] [float]
	// config.spawnPointSettings
	extern A2_API FA2ConfigKey overriddenSpawnLocationX; // 0x149c5505c[22284] [float]
	extern A2_API FA2ConfigKey overriddenSpawnLocationY; // 0x149c55060[22284] [float]
	extern A2_API FA2ConfigKey overriddenSpawnLocationZ; // 0x149c55064[22284] [float]
	extern A2_API FA2ConfigKey overriddenSpawnRotationPitch; // 0x149c55068[22284] [float]
	extern A2_API FA2ConfigKey overriddenSpawnRotationRoll; // 0x149c55070[22284] [float]
	extern A2_API FA2ConfigKey overriddenSpawnRotationYaw; // 0x149c5506c[22284] [float]
	extern A2_API FA2ConfigKey overrideSpawnPoint; // 0x149c55058[22284] [bool]
	// config.player
	extern A2_API FA2ConfigKey palmStopActivatesOnPaddle; // 0x149c54db0[22284] [bool]
	// config.instantReplaySettings
	extern A2_API FA2ConfigKey playOnGoal; // 0x149d718c0 [bool]
	// config
	extern A2_API FA2ConfigKey practiceMode; // 0x149c54fd8[22284] [bool]
	// config.player
	extern A2_API FA2ConfigKey pushOffAlwaysAdds; // 0x149c54d28[22284] [bool]
	// config.ballSettings
	extern A2_API FA2ConfigKey pushOffClampDeltaMulti; // 0x149c54f50[22284] [float]
	// config.player
	extern A2_API FA2ConfigKey pushOffMomentumBounce; // 0x149c54e20[22284] [float]
	extern A2_API FA2ConfigKey pushOffMomentumGainCooldown; // 0x149c54e1c[22284] [float]
	extern A2_API FA2ConfigKey pushOffMomentumProjects; // 0x149c54d2c[22284] [bool]
	extern A2_API FA2ConfigKey pushOffRechargeBoostRate; // 0x149c54e8c[22284] [float]
	extern A2_API FA2ConfigKey pushOffRechargesBoost; // 0x149c54e84[22284] [bool]
	extern A2_API FA2ConfigKey pushOffSpeedKey1; // 0x149c54f00[22284] [float]
	extern A2_API FA2ConfigKey pushOffSpeedKey2; // 0x149c54f04[22284] [float]
	extern A2_API FA2ConfigKey pushOffSpeedKey3; // 0x149c54f08[22284] [float]
	extern A2_API FA2ConfigKey pushOffSpeedKey4; // 0x149c54f0c[22284] [float]
	extern A2_API FA2ConfigKey pushOffSpeedValue1; // 0x149c54f10[22284] [float]
	extern A2_API FA2ConfigKey pushOffSpeedValue2; // 0x149c54f14[22284] [float]
	extern A2_API FA2ConfigKey pushOffSpeedValue3; // 0x149c54f18[22284] [float]
	extern A2_API FA2ConfigKey pushOffSpeedValue4; // 0x149c54f1c[22284] [float]
	extern A2_API FA2ConfigKey pushOffWindowInSecs; // 0x149c54e14[22284] [float]
	// config.ballSettings
	extern A2_API FA2ConfigKey restitution; // 0x149c54f4c[22284] [float]
	// config.player
	extern A2_API FA2ConfigKey rollbackAlwaysPushbackPct; // 0x149d71708 [float]
	extern A2_API FA2ConfigKey rollbackClientRecord; // 0x149d71740 [bool]
	extern A2_API FA2ConfigKey rollbackClientVerification; // 0x149d71738 [bool]
	extern A2_API FA2ConfigKey rollbackInputOffset; // 0x149c54ed0[22284] [float]
	extern A2_API FA2ConfigKey rollbackPlayerPushbackPct; // 0x149d71718 [float]
	extern A2_API FA2ConfigKey rollbackPushbackBallSlowdown; // 0x149d71720 [float]
	extern A2_API FA2ConfigKey rollbackPushbackClamp; // 0x149d71728 [float]
	extern A2_API FA2ConfigKey rollbackPushbackDisableContactTime; // 0x149d71730 [float]
	// config.ballSettings
	extern A2_API FA2ConfigKey rollingBounceSpeedThreshold; // 0x149c54f58[22284] [float]
	extern A2_API FA2ConfigKey rollingFriction; // 0x149c54f7c[22284] [float]
	extern A2_API FA2ConfigKey rollingGravityMultiplier; // 0x149c54f90[22284] [float]
	// config.player
	extern A2_API FA2ConfigKey RookieStationLoaded; // 0x149c54d5c[22284] [bool]
	// config.spectator
	extern A2_API FA2ConfigKey scaleRendererWhenClose; // 0x149c5504c[22284] [bool]
	extern A2_API FA2ConfigKey scaleRendererWhenCloseDistance; // 0x149c55050[22284] [float]
	// config.player
	extern A2_API FA2ConfigKey shouldClampSpeedOnGrabbed; // 0x149c54e74[22284] [bool]
	extern A2_API FA2ConfigKey showMesh; // 0x149c54e40[22284] [bool]
	// config.stationConfig
	extern A2_API FA2ConfigKey SignArenaPrime; // 0x149c55028[22284] [FString]
	extern A2_API FA2ConfigKey SignComplexBasement; // 0x149c55024[22284] [FString]
	extern A2_API FA2ConfigKey SignComplexEast; // 0x149c55020[22284] [FString]
	extern A2_API FA2ConfigKey SignComplexWest; // 0x149c5501c[22284] [FString]
	extern A2_API FA2ConfigKey SignPlazaEast; // 0x149c55018[22284] [FString]
	extern A2_API FA2ConfigKey SignPlazaFront; // 0x149c55010[22284] [FString]
	extern A2_API FA2ConfigKey SignPlazaWest; // 0x149c55014[22284] [FString]
	// config.player
	extern A2_API FA2ConfigKey slideOnlyChecksImpactAngle; // 0x149c54e4c[22284] [bool]
	extern A2_API FA2ConfigKey slidingFrictionStrength; // 0x149c54e34[22284] [float]
	extern A2_API FA2ConfigKey slidingNormalForceMax; // 0x149c54e30[22284] [float]
	extern A2_API FA2ConfigKey slidingNormalForceMin; // 0x149c54e2c[22284] [float]
	extern A2_API FA2ConfigKey slidingPreventsDecay; // 0x149c54e98[22284] [bool]
	extern A2_API FA2ConfigKey slidingRechargeBoostRate; // 0x149c54e88[22284] [float]
	extern A2_API FA2ConfigKey slidingRechargesBoost; // 0x149c54e80[22284] [bool]
	extern A2_API FA2ConfigKey smallThrusterBeginSpeedFalloff; // 0x149c54d44[22284] [float]
	extern A2_API FA2ConfigKey smallThrusterBeginStrength; // 0x149c54d3c[22284] [float]
	extern A2_API FA2ConfigKey smallThrusterDeAccelAngleStart; // 0x149c54d34[22284] [float]
	extern A2_API FA2ConfigKey smallThrusterDeAccelMaxStrength; // 0x149c54d38[22284] [float]
	extern A2_API FA2ConfigKey smallThrusterEndSpeedFalloff; // 0x149c54d48[22284] [float]
	extern A2_API FA2ConfigKey smallThrusterEndStrength; // 0x149c54d40[22284] [float]
	extern A2_API FA2ConfigKey speedDecayEnd; // 0x149c54ea4[22284] [float]
	extern A2_API FA2ConfigKey speedDecayEndRate; // 0x149c54eac[22284] [float]
	extern A2_API FA2ConfigKey speedDecayStart; // 0x149c54ea0[22284] [float]
	extern A2_API FA2ConfigKey speedDecayStartRate; // 0x149c54ea8[22284] [float]
	// config.ballSettings
	extern A2_API FA2ConfigKey speedLimitWhileHolding; // 0x149c54f38[22284] [float]
	// config.player
	extern A2_API FA2ConfigKey speedLines; // 0x149c54e7c[22284] [bool]
	// config.ballSettings
	extern A2_API FA2ConfigKey spinBounceFrictionScale; // 0x149c54f64[22284] [float]
	extern A2_API FA2ConfigKey staticFriction; // 0x149c54f84[22284] [float]
	// config.stationConfig
	extern A2_API FA2ConfigKey StationAnnouncement; // 0x149c54ff4[22284] [FString]
	extern A2_API FA2ConfigKey statusBoardTKBBack1Url; // 0x149c55034[22284] [FString]
	extern A2_API FA2ConfigKey statusBoardTKBBack2Url; // 0x149c55038[22284] [FString]
	extern A2_API FA2ConfigKey statusBoardTKBMainUrl; // 0x149c5502c[22284] [FString]
	extern A2_API FA2ConfigKey statusBoardTKBSidesUrl; // 0x149c55030[22284] [FString]
	// config.player
	extern A2_API FA2ConfigKey StrongFrictionClimbImpactSurfaceAngleThreshold; // 0x149c54f28[22284] [float]
	extern A2_API FA2ConfigKey stunOnTackle; // 0x149c54e50[22284] [bool]
	extern A2_API FA2ConfigKey stunSelfOnTackle; // 0x149c54e54[22284] [bool]
	extern A2_API FA2ConfigKey tackleAnchorTackleSpeed; // 0x149c54e70[22284] [float]
	extern A2_API FA2ConfigKey tackleDisableGrabTime; // 0x149c54e6c[22284] [float]
	extern A2_API FA2ConfigKey tackleEnemyTeamOnly; // 0x149c54e58[22284] [bool]
	extern A2_API FA2ConfigKey tackleMinDropSpeed; // 0x149c54e68[22284] [float]
	extern A2_API FA2ConfigKey tackleMinSpeed; // 0x149c54e64[22284] [float]
	// config.ballSettings
	extern A2_API FA2ConfigKey thrusterBeginStrengthWhileHolding; // 0x149c54f40[22284] [float]
	// config.player
	extern A2_API FA2ConfigKey timeToStartDecay; // 0x149c54e9c[22284] [float]
	extern A2_API FA2ConfigKey transferMomentumOnGrab; // 0x149c54e48[22284] [bool]
	extern A2_API FA2ConfigKey transferMomentumStrength; // 0x149c54e60[22284] [float]
	extern A2_API FA2ConfigKey useComplexMesh; // 0x149c54e44[22284] [bool]
	// config.ballSettings
	extern A2_API FA2ConfigKey useSurfacePhysicsMaterials; // 0x149c54f78[22284] [bool]
	// config.gameStateSettings
	extern A2_API FA2ConfigKey visualizePriorityProps; // 0x149c54fa0[22284] [bool]
	// config.player
	extern A2_API FA2ConfigKey WeakFrictionClimbImpactSurfaceAngleThreshold; // 0x149c54f2c[22284] [float]
}

// Raw access exactly as shipping performs it at every call site: block + offset + 1.
template<typename T>
FORCEINLINE T* A2ConfigValuePtr(uint8* ConfigValues, const FA2ConfigKey& Key)
{
	return reinterpret_cast<T*>(ConfigValues + Key.Offset + 1);
}

