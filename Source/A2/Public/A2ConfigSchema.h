// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// A2 config schema (non-reflected). Shipping: built by the static initialiser 0x140ef9d30, root pointer qword_149C54D10[22284],
// node vtables 0x148515ed8 (float) / 0x148515ea8 (bool) / 0x148515ec0 (string) / 0x148520688 (group).
// Every config key is a global FA2ConfigKey {Offset, Index} resolved once at static init (inits 0x140f01b20..0x140f06xxx, CL 31419).
// A value lives at UA2Config::GetConfigValues(Context) + Key.Offset + 1 (shipping reads it inline at every use).
// Generated from the shipping builder by C:\RE\scripts_31419\cfg (extract_31419/keys_31419/gen); 249 keys, 15 groups, layout size 0x423.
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
	virtual void Layout(int32& Counter) = 0;  // slot 1: assigns Index (pre-order, from Counter) and End (leaves) / child offsets (groups)
	virtual void WriteDefault(void* Out) const {} // slot 2: group = shared `ret 0` stub 0x140faad80

	int32 Size = 0;     // +0x08
	int32 Offset = 0;   // +0x0C (written by the parent group's Layout)
	int32 Index = 0;    // +0x10 (CL 31419: pre-order node index, Counter++ in Layout)
	int32 End = 0;      // +0x14
	int32 bIsGroup = 0; // +0x18 (1 for groups: set at the end of the group ctor 0x14530e4a0)
	EA2ConfigValueType Type = EA2ConfigValueType::Group; // +0x1C
	FName Name;         // +0x20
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
	virtual void Layout(int32& Counter) override
	{
		const int32 MyIndex = Counter++;
		End = Offset + Size;
		Index = MyIndex;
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
	virtual void Layout(int32& Counter) override;                                       // 0x14530dc20

	// 0x1452db0f0[22284]: ChildMap.FindChecked(InName), returned by value (no check in shipping).
	FA2ConfigSchemaNode* GetChild(FName InName) const;

	int32 Unused28 = 0;                          // +0x28 (ctor writes 0)
	int32 IndexEnd = 0;                          // +0x2C (ctor writes 0; Layout: Counter after the last descendant)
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

	int32 Offset; // +0x00 (node +0x0C)
	int32 Index;  // +0x04 (node +0x10; CL 31419)
};

#if !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(FA2ConfigSchemaNode, Name) == 0x20, "shipping layout");
static_assert(sizeof(FA2ConfigSchemaFloat) == 48 && sizeof(FA2ConfigSchemaBool) == 48 && sizeof(FA2ConfigSchemaString) == 56, "shipping layout");
static_assert(STRUCT_OFFSET(FA2ConfigSchemaGroup, Children) == 0x30 && sizeof(FA2ConfigSchemaGroup) == 0x90, "shipping layout");
#endif
static_assert(STRUCT_OFFSET(FA2ConfigValueBlock, OverrideFlags) == 0x560 && STRUCT_OFFSET(FA2ConfigValueBlock, Subscribers) == 0xAC0, "shipping layout");
static_assert(sizeof(FA2ConfigValueBlock) == 0xB10, "shipping layout (UA2Config +0x30..+0xB40)");

// Key globals (shipping address of each Offset in the comment). Value type in brackets.
namespace A2ConfigKeys
{
	// config
	extern A2_API FA2ConfigKey allowArenaSettingsPanel; // 0x149d71920 [bool]
	// config.controlPanelSettings
	extern A2_API FA2ConfigKey allowRestarts; // 0x149d71918 [bool]
	// config
	extern A2_API FA2ConfigKey allowSpectatorVoip; // 0x149d71a70 [bool]
	// config.ballSettings
	extern A2_API FA2ConfigKey angularDamping; // 0x149d71870 [float]
	extern A2_API FA2ConfigKey angularDampingWhenStopped; // 0x149d71878 [float]
	extern A2_API FA2ConfigKey applyMagnusEffect; // 0x149d71890 [bool]
	// config.ticketSettings
	extern A2_API FA2ConfigKey awayMaxVerifiedTickets; // 0x149d718b0 [float]
	// config.ballSettings
	extern A2_API FA2ConfigKey ballHolderTerminalVelocity; // 0x149d71808 [float]
	// config.player
	extern A2_API FA2ConfigKey bigBoosterOnHand; // 0x149d713b0 [bool]
	extern A2_API FA2ConfigKey bigBoosterStrength; // 0x149d71390 [float]
	extern A2_API FA2ConfigKey bigChinDistance; // 0x149d716b8 [float]
	// config.stationConfig
	extern A2_API FA2ConfigKey BoardTextureUrl10; // 0x149d719b0 [FString]
	extern A2_API FA2ConfigKey BoardTextureUrl11; // 0x149d719b8 [FString]
	extern A2_API FA2ConfigKey BoardTextureUrl12; // 0x149d719c0 [FString]
	extern A2_API FA2ConfigKey BoardTextureUrl13; // 0x149d719c8 [FString]
	extern A2_API FA2ConfigKey BoardTextureUrl14; // 0x149d719d0 [FString]
	extern A2_API FA2ConfigKey BoardTextureUrl1; // 0x149d71968 [FString]
	extern A2_API FA2ConfigKey BoardTextureUrl2; // 0x149d71970 [FString]
	extern A2_API FA2ConfigKey BoardTextureUrl3; // 0x149d71978 [FString]
	extern A2_API FA2ConfigKey BoardTextureUrl4; // 0x149d71980 [FString]
	extern A2_API FA2ConfigKey BoardTextureUrl5; // 0x149d71988 [FString]
	extern A2_API FA2ConfigKey BoardTextureUrl6; // 0x149d71990 [FString]
	extern A2_API FA2ConfigKey BoardTextureUrl7; // 0x149d71998 [FString]
	extern A2_API FA2ConfigKey BoardTextureUrl8; // 0x149d719a0 [FString]
	extern A2_API FA2ConfigKey BoardTextureUrl9; // 0x149d719a8 [FString]
	// config.player
	extern A2_API FA2ConfigKey boostForceCostRate; // 0x149d71508 [float]
	extern A2_API FA2ConfigKey boostImpulseCooldown; // 0x149d714f8 [float]
	extern A2_API FA2ConfigKey boostImpulseCost; // 0x149d71500 [float]
	extern A2_API FA2ConfigKey boostPowerFactor; // 0x149d714d8 [float]
	extern A2_API FA2ConfigKey boostRechargeDelay; // 0x149d714f0 [float]
	extern A2_API FA2ConfigKey boostRechargeRate; // 0x149d714e8 [float]
	// config.ballSettings
	extern A2_API FA2ConfigKey bounceMode; // 0x149d71840 [float]
	// config.player
	extern A2_API FA2ConfigKey brakeHighSpeedThreshold; // 0x149d71340 [float]
	extern A2_API FA2ConfigKey brakeStrength; // 0x149d71330 [float]
	// config.ballSettings
	extern A2_API FA2ConfigKey brakeStrengthWhileHolding; // 0x149d717d8 [float]
	// config
	extern A2_API FA2ConfigKey canFly; // 0x149d71900 [bool]
	// config.player
	extern A2_API FA2ConfigKey CanForceDeath; // 0x149d717c0 [bool]
	// config.ballSettings
	extern A2_API FA2ConfigKey canHold; // 0x149d717c8 [bool]
	// config.player
	extern A2_API FA2ConfigKey canMagnetHandStopAnySurface; // 0x149d716e0 [bool]
	extern A2_API FA2ConfigKey canTackleInitiator; // 0x149d715b0 [bool]
	extern A2_API FA2ConfigKey CanToggleDebugBoost; // 0x149d717b8 [bool]
	extern A2_API FA2ConfigKey chargeBoostStrength; // 0x149d71398 [float]
	extern A2_API FA2ConfigKey chargeBoostStunnerDuration; // 0x149d71420 [float]
	// config.gateKeeperVolumes
	extern A2_API FA2ConfigKey circuitLoungeLocked; // 0x149d71a98 [bool]
	// config.player
	extern A2_API FA2ConfigKey clampSpeedOnGrabbed; // 0x149d71630 [float]
	extern A2_API FA2ConfigKey clientPredictedHits; // 0x149d716b0 [bool]
	extern A2_API FA2ConfigKey combineBallPushbackStrength; // 0x149d716f0 [float]
	// config.gateKeeperVolumes
	extern A2_API FA2ConfigKey complexLocked; // 0x149d71aa8 [bool]
	// config.featureFlags
	extern A2_API FA2ConfigKey CoolFeatureString; // 0x149d71938 [FString]
	// config.ballSettings
	extern A2_API FA2ConfigKey crossSpinAngularDecayFactor; // 0x149d71838 [float]
	extern A2_API FA2ConfigKey crossSpinCurveStrength; // 0x149d71830 [float]
	// config
	extern A2_API FA2ConfigKey debugMovingActorSpeed; // 0x149d71908 [float]
	// config.player
	extern A2_API FA2ConfigKey defaultPlayerGravity; // 0x149d71328 [float]
	// config
	extern A2_API FA2ConfigKey defaultUsername; // 0x149d718f8 [FString]
	extern A2_API FA2ConfigKey developmentBotBehavior; // 0x149d71950 [FString]
	extern A2_API FA2ConfigKey developmentInsightsProfileURL; // 0x149d71948 [FString]
	// config.spectator
	extern A2_API FA2ConfigKey disableNetworkPrioritization; // 0x149d71a88 [bool]
	// config.player
	extern A2_API FA2ConfigKey discInteractionDebug; // 0x149d716a8 [bool]
	extern A2_API FA2ConfigKey doRollbackAlwaysPushback; // 0x149d71700 [bool]
	extern A2_API FA2ConfigKey doRollbackCombineVel; // 0x149d716f8 [bool]
	extern A2_API FA2ConfigKey doRollbackPlayerPushback; // 0x149d71710 [bool]
	extern A2_API FA2ConfigKey doSpeedDecay; // 0x149d71668 [bool]
	extern A2_API FA2ConfigKey doSpeedDecayWhileHolding; // 0x149d71670 [bool]
	extern A2_API FA2ConfigKey doTackleballSpeedDecay; // 0x149d71660 [bool]
	// config.gateKeeperVolumes
	extern A2_API FA2ConfigKey driftplexLocked; // 0x149d71aa0 [bool]
	// config.ballSettings
	extern A2_API FA2ConfigKey effectiveMass; // 0x149d71888 [float]
	// config.player
	extern A2_API FA2ConfigKey enableBallControlHandling; // 0x149d71470 [bool]
	extern A2_API FA2ConfigKey enableBallDragAfterHit; // 0x149d714b0 [bool]
	extern A2_API FA2ConfigKey enableBallDragAlwaysOn; // 0x149d714b8 [bool]
	extern A2_API FA2ConfigKey enableBallDragSpinBounces; // 0x149d714c0 [bool]
	extern A2_API FA2ConfigKey enableBallPaddleHandling; // 0x149d71480 [bool]
	extern A2_API FA2ConfigKey enableBallPhysicsHandling; // 0x149d71478 [bool]
	extern A2_API FA2ConfigKey enableBoost; // 0x149d713e0 [bool]
	extern A2_API FA2ConfigKey enableBoostEconomy; // 0x149d714e0 [bool]
	extern A2_API FA2ConfigKey enableBrake; // 0x149d713e8 [bool]
	extern A2_API FA2ConfigKey enableChargeBoost; // 0x149d71418 [bool]
	extern A2_API FA2ConfigKey enableEasyPaddleSpeedGain; // 0x149d71458 [bool]
	extern A2_API FA2ConfigKey enableEdgeOnlyStaticGrabbing; // 0x149d71400 [bool]
	extern A2_API FA2ConfigKey enableEnemyPlayerGrab; // 0x149d714c8 [bool]
	// config.stationConfig
	extern A2_API FA2ConfigKey enableFanfareAnnex; // 0x149d71a58 [bool]
	extern A2_API FA2ConfigKey enableFanfareCLB; // 0x149d71a50 [bool]
	extern A2_API FA2ConfigKey enableFanfarePKR; // 0x149d71a48 [bool]
	extern A2_API FA2ConfigKey enableFanfareTKB; // 0x149d71a40 [bool]
	// config.player
	extern A2_API FA2ConfigKey enableGrabBoost; // 0x149d71428 [bool]
	extern A2_API FA2ConfigKey enableHandCollision; // 0x149d71568 [bool]
	extern A2_API FA2ConfigKey enableHandPropBounce; // 0x149d71410 [bool]
	extern A2_API FA2ConfigKey enableHeartBall; // 0x149d71358 [bool]
	extern A2_API FA2ConfigKey enableHockeyStop; // 0x149d71438 [bool]
	extern A2_API FA2ConfigKey enableLaserPointers; // 0x149d71570 [bool]
	extern A2_API FA2ConfigKey enableMagnetBall; // 0x149d716c0 [bool]
	extern A2_API FA2ConfigKey enableMagnetHands; // 0x149d71468 [bool]
	// config.networkingSettings
	extern A2_API FA2ConfigKey enableNetFiltering; // 0x149d718f0 [bool]
	// config.player
	extern A2_API FA2ConfigKey enablePalmCollisionOffset; // 0x149d71448 [bool]
	extern A2_API FA2ConfigKey enablePalmStop; // 0x149d71440 [bool]
	extern A2_API FA2ConfigKey enablePlayerRollback; // 0x149d714d0 [bool]
	extern A2_API FA2ConfigKey enablePrototypeHandBallVisuals; // 0x149d71488 [bool]
	extern A2_API FA2ConfigKey enablePunch; // 0x149d71408 [bool]
	// config
	extern A2_API FA2ConfigKey enableRoboRoaches; // 0x149d71a68 [bool]
	// config.serverReplaySettings
	extern A2_API FA2ConfigKey enableServerReplays; // 0x149d718d8 [bool]
	// config.player
	extern A2_API FA2ConfigKey enableStaticGrabbing; // 0x149d713f8 [bool]
	extern A2_API FA2ConfigKey enableThrowReleaseDampening; // 0x149d71430 [bool]
	extern A2_API FA2ConfigKey enableThrusters; // 0x149d713b8 [bool]
	extern A2_API FA2ConfigKey enableThrustersCancelGravity; // 0x149d713c8 [bool]
	extern A2_API FA2ConfigKey enableThrustersCausesDeAccel; // 0x149d713c0 [bool]
	extern A2_API FA2ConfigKey enableThrustersFixedVerticalAccel; // 0x149d713d8 [bool]
	extern A2_API FA2ConfigKey enableTools; // 0x149d713f0 [bool]
	extern A2_API FA2ConfigKey EnableTouchUI; // 0x149d717b0 [bool]
	extern A2_API FA2ConfigKey enableUpDirThrustersCancelGravity; // 0x149d713d0 [bool]
	// config.instantReplaySettings
	extern A2_API FA2ConfigKey enabled; // 0x149d718c8 [bool]
	// config.visualEffects
	extern A2_API FA2ConfigKey fireworksOn; // 0x149d71a90 [bool]
	// config.ballSettings
	extern A2_API FA2ConfigKey frictionAffectsBounceDirection; // 0x149d71818 [bool]
	extern A2_API FA2ConfigKey frictionBounceScale; // 0x149d71820 [float]
	// config.player
	extern A2_API FA2ConfigKey FrictionClimbFrictionStrength; // 0x149d71790 [float]
	extern A2_API FA2ConfigKey FrictionClimbGripFrictionStrength; // 0x149d71798 [float]
	extern A2_API FA2ConfigKey grabIncreasesFriction; // 0x149d71460 [bool]
	// config.ballSettings
	extern A2_API FA2ConfigKey gravityScale; // 0x149d717f0 [float]
	// config
	extern A2_API FA2ConfigKey halfcourtMode1; // 0x149d71928 [bool]
	extern A2_API FA2ConfigKey halfcourtMode2; // 0x149d71930 [bool]
	// config.player
	extern A2_API FA2ConfigKey handsNoSlideImpactAngle; // 0x149d71540 [float]
	extern A2_API FA2ConfigKey headBounceFriction; // 0x149d71518 [float]
	extern A2_API FA2ConfigKey headBounceRestitution; // 0x149d71510 [float]
	extern A2_API FA2ConfigKey hideBallDuringMagnetHand; // 0x149d714a8 [bool]
	extern A2_API FA2ConfigKey hideBallOnGripButton; // 0x149d714a0 [bool]
	extern A2_API FA2ConfigKey hideBallWhenHoldingObject; // 0x149d71490 [bool]
	extern A2_API FA2ConfigKey hideBallWhenNotColliding; // 0x149d71498 [bool]
	// config.instantReplaySettings
	extern A2_API FA2ConfigKey highQuality; // 0x149d718d0 [bool]
	// config.player
	extern A2_API FA2ConfigKey highSpeedBrakeStrength; // 0x149d71338 [float]
	extern A2_API FA2ConfigKey holdingPushOffMultiplier; // 0x149d71748 [float]
	// config.ticketSettings
	extern A2_API FA2ConfigKey homeMaxVerifiedTickets; // 0x149d718a8 [float]
	// config.player
	extern A2_API FA2ConfigKey initialPushOffMaxSpeedDelta; // 0x149d71528 [float]
	// config.ballSettings
	extern A2_API FA2ConfigKey kineticFriction; // 0x149d71860 [float]
	// config.stationConfig
	extern A2_API FA2ConfigKey kingsCourtTeamLogosUrl; // 0x149d71a30 [FString]
	// config.player
	extern A2_API FA2ConfigKey leechAlsoTackles; // 0x149d715b8 [bool]
	extern A2_API FA2ConfigKey magnetBallDotOffset; // 0x149d716d8 [float]
	extern A2_API FA2ConfigKey magnetBallStrength; // 0x149d716d0 [float]
	extern A2_API FA2ConfigKey magnetBallUsesGrip; // 0x149d716c8 [bool]
	// config.ballSettings
	extern A2_API FA2ConfigKey magnusEffectFactor; // 0x149d71898 [float]
	// config
	extern A2_API FA2ConfigKey manualResetTrigger; // 0x149d71940 [float]
	// config.ballSettings
	extern A2_API FA2ConfigKey massDistribution; // 0x149d71848 [float]
	// config.player
	extern A2_API FA2ConfigKey maxBigBoosterSpeed; // 0x149d713a0 [float]
	// config.serverReplaySettings
	extern A2_API FA2ConfigKey maxDurationSeconds; // 0x149d718e0 [float]
	// config
	extern A2_API FA2ConfigKey maxPlayers; // 0x149d71958 [float]
	// config.serverReplaySettings
	extern A2_API FA2ConfigKey maxSizeMb; // 0x149d718e8 [float]
	// config.ballSettings
	extern A2_API FA2ConfigKey maxSpeed; // 0x149d717e8 [float]
	// config.player
	extern A2_API FA2ConfigKey maxThrusterSpeed; // 0x149d713a8 [float]
	extern A2_API FA2ConfigKey minVelForSlide; // 0x149d71548 [float]
	// config.instantReplaySettings
	extern A2_API FA2ConfigKey notablePlayerDistance; // 0x149d718b8 [float]
	// config.gateKeeperVolumes
	extern A2_API FA2ConfigKey officeLocked; // 0x149d71ab0 [bool]
	// config.outOfBoundsSettings
	extern A2_API FA2ConfigKey outOfBoundsMode; // 0x149d71a60 [float]
	// config.spawnPointSettings
	extern A2_API FA2ConfigKey overriddenSpawnLocationX; // 0x149d71ac0 [float]
	extern A2_API FA2ConfigKey overriddenSpawnLocationY; // 0x149d71ac8 [float]
	extern A2_API FA2ConfigKey overriddenSpawnLocationZ; // 0x149d71ad0 [float]
	extern A2_API FA2ConfigKey overriddenSpawnRotationPitch; // 0x149d71ad8 [float]
	extern A2_API FA2ConfigKey overriddenSpawnRotationRoll; // 0x149d71ae8 [float]
	extern A2_API FA2ConfigKey overriddenSpawnRotationYaw; // 0x149d71ae0 [float]
	extern A2_API FA2ConfigKey overrideSpawnPoint; // 0x149d71ab8 [bool]
	// config.player
	extern A2_API FA2ConfigKey palmStopActivatesOnPaddle; // 0x149d71450 [bool]
	// config.instantReplaySettings
	extern A2_API FA2ConfigKey playOnGoal; // 0x149d718c0 [bool]
	// config
	extern A2_API FA2ConfigKey practiceMode; // 0x149d71910 [bool]
	// config.player
	extern A2_API FA2ConfigKey pushOffAlwaysAdds; // 0x149d71348 [bool]
	// config.ballSettings
	extern A2_API FA2ConfigKey pushOffClampDeltaMulti; // 0x149d71800 [float]
	// config.player
	extern A2_API FA2ConfigKey pushOffMomentumBounce; // 0x149d71538 [float]
	extern A2_API FA2ConfigKey pushOffMomentumGainCooldown; // 0x149d71530 [float]
	extern A2_API FA2ConfigKey pushOffMomentumProjects; // 0x149d71350 [bool]
	extern A2_API FA2ConfigKey pushOffRechargeBoostRate; // 0x149d71658 [float]
	extern A2_API FA2ConfigKey pushOffRechargesBoost; // 0x149d71648 [bool]
	extern A2_API FA2ConfigKey pushOffSpeedKey1; // 0x149d71750 [float]
	extern A2_API FA2ConfigKey pushOffSpeedKey2; // 0x149d71758 [float]
	extern A2_API FA2ConfigKey pushOffSpeedKey3; // 0x149d71760 [float]
	extern A2_API FA2ConfigKey pushOffSpeedKey4; // 0x149d71768 [float]
	extern A2_API FA2ConfigKey pushOffSpeedValue1; // 0x149d71770 [float]
	extern A2_API FA2ConfigKey pushOffSpeedValue2; // 0x149d71778 [float]
	extern A2_API FA2ConfigKey pushOffSpeedValue3; // 0x149d71780 [float]
	extern A2_API FA2ConfigKey pushOffSpeedValue4; // 0x149d71788 [float]
	extern A2_API FA2ConfigKey pushOffWindowInSecs; // 0x149d71520 [float]
	// config.ballSettings
	extern A2_API FA2ConfigKey restitution; // 0x149d717f8 [float]
	// config.player
	extern A2_API FA2ConfigKey rollbackAlwaysPushbackPct; // 0x149d71708 [float]
	extern A2_API FA2ConfigKey rollbackClientRecord; // 0x149d71740 [bool]
	extern A2_API FA2ConfigKey rollbackClientVerification; // 0x149d71738 [bool]
	extern A2_API FA2ConfigKey rollbackInputOffset; // 0x149d716e8 [float]
	extern A2_API FA2ConfigKey rollbackPlayerPushbackPct; // 0x149d71718 [float]
	extern A2_API FA2ConfigKey rollbackPushbackBallSlowdown; // 0x149d71720 [float]
	extern A2_API FA2ConfigKey rollbackPushbackClamp; // 0x149d71728 [float]
	extern A2_API FA2ConfigKey rollbackPushbackDisableContactTime; // 0x149d71730 [float]
	// config.ballSettings
	extern A2_API FA2ConfigKey rollingBounceSpeedThreshold; // 0x149d71810 [float]
	extern A2_API FA2ConfigKey rollingFriction; // 0x149d71858 [float]
	extern A2_API FA2ConfigKey rollingGravityMultiplier; // 0x149d71880 [float]
	// config.stationConfig
	extern A2_API FA2ConfigKey RookieStationLoaded; // 0x149d71a38 [bool]
	// config.spectator
	extern A2_API FA2ConfigKey scaleRendererWhenClose; // 0x149d71a78 [bool]
	extern A2_API FA2ConfigKey scaleRendererWhenCloseDistance; // 0x149d71a80 [float]
	// config.player
	extern A2_API FA2ConfigKey shouldClampSpeedOnGrabbed; // 0x149d71628 [bool]
	extern A2_API FA2ConfigKey showMesh; // 0x149d71578 [bool]
	// config.stationConfig
	extern A2_API FA2ConfigKey SignArenaPrime; // 0x149d71a08 [FString]
	extern A2_API FA2ConfigKey SignComplexBasement; // 0x149d71a00 [FString]
	extern A2_API FA2ConfigKey SignComplexEast; // 0x149d719f8 [FString]
	extern A2_API FA2ConfigKey SignComplexWest; // 0x149d719f0 [FString]
	extern A2_API FA2ConfigKey SignPlazaEast; // 0x149d719e8 [FString]
	extern A2_API FA2ConfigKey SignPlazaFront; // 0x149d719d8 [FString]
	extern A2_API FA2ConfigKey SignPlazaWest; // 0x149d719e0 [FString]
	// config.player
	extern A2_API FA2ConfigKey slideOnlyChecksImpactAngle; // 0x149d71590 [bool]
	extern A2_API FA2ConfigKey slidingFrictionStrength; // 0x149d71560 [float]
	extern A2_API FA2ConfigKey slidingNormalForceMax; // 0x149d71558 [float]
	extern A2_API FA2ConfigKey slidingNormalForceMin; // 0x149d71550 [float]
	extern A2_API FA2ConfigKey slidingPreventsDecay; // 0x149d71678 [bool]
	extern A2_API FA2ConfigKey slidingRechargeBoostRate; // 0x149d71650 [float]
	extern A2_API FA2ConfigKey slidingRechargesBoost; // 0x149d71640 [bool]
	extern A2_API FA2ConfigKey smallThrusterBeginSpeedFalloff; // 0x149d71380 [float]
	extern A2_API FA2ConfigKey smallThrusterBeginStrength; // 0x149d71370 [float]
	extern A2_API FA2ConfigKey smallThrusterDeAccelAngleStart; // 0x149d71360 [float]
	extern A2_API FA2ConfigKey smallThrusterDeAccelMaxStrength; // 0x149d71368 [float]
	extern A2_API FA2ConfigKey smallThrusterEndSpeedFalloff; // 0x149d71388 [float]
	extern A2_API FA2ConfigKey smallThrusterEndStrength; // 0x149d71378 [float]
	extern A2_API FA2ConfigKey speedDecayEnd; // 0x149d71690 [float]
	extern A2_API FA2ConfigKey speedDecayEndRate; // 0x149d716a0 [float]
	extern A2_API FA2ConfigKey speedDecayStart; // 0x149d71688 [float]
	extern A2_API FA2ConfigKey speedDecayStartRate; // 0x149d71698 [float]
	// config.ballSettings
	extern A2_API FA2ConfigKey speedLimitWhileHolding; // 0x149d717d0 [float]
	// config.player
	extern A2_API FA2ConfigKey speedLines; // 0x149d71638 [bool]
	// config.ballSettings
	extern A2_API FA2ConfigKey spinBounceFrictionScale; // 0x149d71828 [float]
	extern A2_API FA2ConfigKey staticFriction; // 0x149d71868 [float]
	// config.stationConfig
	extern A2_API FA2ConfigKey StationAnnouncement; // 0x149d71960 [FString]
	extern A2_API FA2ConfigKey statusBoardTKBBack1Url; // 0x149d71a20 [FString]
	extern A2_API FA2ConfigKey statusBoardTKBBack2Url; // 0x149d71a28 [FString]
	extern A2_API FA2ConfigKey statusBoardTKBMainUrl; // 0x149d71a10 [FString]
	extern A2_API FA2ConfigKey statusBoardTKBSidesUrl; // 0x149d71a18 [FString]
	// config.player
	extern A2_API FA2ConfigKey StrongFrictionClimbImpactSurfaceAngleThreshold; // 0x149d717a0 [float]
	extern A2_API FA2ConfigKey stunOnTackle; // 0x149d71598 [bool]
	extern A2_API FA2ConfigKey stunSelfOnTackle; // 0x149d715a0 [bool]
	extern A2_API FA2ConfigKey tackleAnchorTackleSpeed; // 0x149d71620 [float]
	extern A2_API FA2ConfigKey tackleBehindLeechAngle; // 0x149d715d0 [float]
	extern A2_API FA2ConfigKey tackleDisableBallCollisionMaxSpeedThreshold; // 0x149d71608 [float]
	extern A2_API FA2ConfigKey tackleDisableBallCollisionMaxTime; // 0x149d715f8 [float]
	extern A2_API FA2ConfigKey tackleDisableBallCollisionMinSpeedThreshold; // 0x149d71600 [float]
	extern A2_API FA2ConfigKey tackleDisableBallCollisionMinTime; // 0x149d715f0 [float]
	extern A2_API FA2ConfigKey tackleDisableBallCollisionTacklerMinSpeedThreshold; // 0x149d71618 [float]
	extern A2_API FA2ConfigKey tackleDisableBallCollisionTimeThreshold; // 0x149d71610 [float]
	extern A2_API FA2ConfigKey tackleDisableGrabTime; // 0x149d715e8 [float]
	extern A2_API FA2ConfigKey tackleEnemyTeamOnly; // 0x149d715a8 [bool]
	extern A2_API FA2ConfigKey tackleMinDropSpeed; // 0x149d715e0 [float]
	extern A2_API FA2ConfigKey tackleMinLeechSpeed; // 0x149d715d8 [float]
	extern A2_API FA2ConfigKey tackleMinSpeed; // 0x149d715c8 [float]
	// config.ballSettings
	extern A2_API FA2ConfigKey thrusterBeginStrengthWhileHolding; // 0x149d717e0 [float]
	// config.player
	extern A2_API FA2ConfigKey timeToStartDecay; // 0x149d71680 [float]
	extern A2_API FA2ConfigKey transferMomentumOnGrab; // 0x149d71588 [bool]
	extern A2_API FA2ConfigKey transferMomentumStrength; // 0x149d715c0 [float]
	extern A2_API FA2ConfigKey useComplexMesh; // 0x149d71580 [bool]
	// config.ballSettings
	extern A2_API FA2ConfigKey useSurfacePhysicsMaterials; // 0x149d71850 [bool]
	// config.gameStateSettings
	extern A2_API FA2ConfigKey visualizePriorityProps; // 0x149d718a0 [bool]
	// config.player
	extern A2_API FA2ConfigKey WeakFrictionClimbImpactSurfaceAngleThreshold; // 0x149d717a8 [float]
}

// Raw access exactly as shipping performs it at every call site: block + offset + 1.
template<typename T>
FORCEINLINE T* A2ConfigValuePtr(uint8* ConfigValues, const FA2ConfigKey& Key)
{
	return reinterpret_cast<T*>(ConfigValues + Key.Offset + 1);
}

