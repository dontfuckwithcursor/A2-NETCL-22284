// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14530dc20): cited-game function CHANGED since CL 22284 (0x1452d8c00); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1452dadd0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1452db0f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1452db510); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1452ddb10); re-reconstruct from the 31419 binary
// NOTE: A2 config schema; see A2ConfigSchema.h. Builder 0x140ef6590[22284], group ctor 0x14530e4a0, group Layout 0x14530dc20,
// NOTE:   GetChild 0x1452db0f0[22284], key ctor 0x1452dadd0[22284]. Tree, defaults and key order are generated from the shipping builder.
// NOTE: Static-init order (one TU, declaration order): key/group FNames -> schema (built + laid out) -> key offsets.
#include "A2ConfigSchema.h"

FA2ConfigSchemaGroup::FA2ConfigSchemaGroup(FName InName, const TArray<FA2ConfigSchemaNode*>& InChildren)
	: Children(InChildren)
{
	Name = InName;
	for (FA2ConfigSchemaNode* Child : Children)
	{
		ChildMap.Add(Child->Name, Child);
	}
	bIsGroup = 1;
}

void FA2ConfigSchemaGroup::Layout(int32& Counter)
{
	Index = Counter++;
	int32 Cursor = Offset;
	if (Children.Num() == 0)
	{
		End = Cursor;
		Size = 0;
		return;
	}
	for (FA2ConfigSchemaNode* Child : Children)
	{
		Child->Offset = Cursor;
		Child->Layout(Counter);
		Cursor = Child->End;
	}
	End = Cursor;
	Size = Cursor - Offset;
	IndexEnd = Counter;
}

FA2ConfigSchemaNode* FA2ConfigSchemaGroup::GetChild(FName InName) const
{
	return ChildMap.FindChecked(InName);
}

// 0x1452ddb10[22284]: recursive default writer (groups recurse into their Children, leaves write at Block + Offset + 1).
static void WriteConfigDefaults(FA2ConfigValueBlock* Block, const TArray<FA2ConfigSchemaNode*>& Children)
{
	for (const FA2ConfigSchemaNode* Child : Children)
	{
		if (Child->bIsGroup != 0)
		{
			WriteConfigDefaults(Block, static_cast<const FA2ConfigSchemaGroup*>(Child)->Children);
		}
		else
		{
			Child->WriteDefault(reinterpret_cast<uint8*>(Block) + Child->Offset + 1);
		}
	}
}

// 0x1452db510[22284] (the root level of 0x1452ddb10[22284] is inlined here in shipping)
FA2ConfigValueBlock::FA2ConfigValueBlock(const FA2ConfigSchemaGroup* Schema)
{
	Flag000 = 0;
	FMemory::Memzero(Values, 0x55F);
	FMemory::Memzero(OverrideFlags, 0x55F);
	WriteConfigDefaults(this, Schema->Children);
}

// 0x14530e030 (lookup), called once per field
FA2ConfigKey::FA2ConfigKey(const FA2ConfigSchemaGroup* Root, FName Key)
	: Offset(Root->GetChild(Key)->Offset)
	, Index(Root->GetChild(Key)->Index)
{
}

// 0x14530df80 (lookup), called once per field
FA2ConfigKey::FA2ConfigKey(const FA2ConfigSchemaGroup* Root, FName Group, FName Key)
	: Offset(static_cast<const FA2ConfigSchemaGroup*>(Root->ChildMap.FindChecked(Group))->GetChild(Key)->Offset)
	, Index(static_cast<const FA2ConfigSchemaGroup*>(Root->ChildMap.FindChecked(Group))->GetChild(Key)->Index)
{
}

namespace
{
	const FName Name_config("config"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_player("player"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_defaultPlayerGravity("defaultPlayerGravity"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_brakeStrength("brakeStrength"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_highSpeedBrakeStrength("highSpeedBrakeStrength"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_brakeHighSpeedThreshold("brakeHighSpeedThreshold"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_pushOffAlwaysAdds("pushOffAlwaysAdds"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_pushOffMomentumProjects("pushOffMomentumProjects"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableHeartBall("enableHeartBall"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_smallThrusterDeAccelAngleStart("smallThrusterDeAccelAngleStart"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_smallThrusterDeAccelMaxStrength("smallThrusterDeAccelMaxStrength"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_smallThrusterBeginStrength("smallThrusterBeginStrength"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_smallThrusterEndStrength("smallThrusterEndStrength"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_smallThrusterBeginSpeedFalloff("smallThrusterBeginSpeedFalloff"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_smallThrusterEndSpeedFalloff("smallThrusterEndSpeedFalloff"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_bigBoosterStrength("bigBoosterStrength"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_chargeBoostStrength("chargeBoostStrength"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_maxBigBoosterSpeed("maxBigBoosterSpeed"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_maxThrusterSpeed("maxThrusterSpeed"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_bigBoosterOnHand("bigBoosterOnHand"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableThrusters("enableThrusters"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableThrustersCausesDeAccel("enableThrustersCausesDeAccel"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableThrustersCancelGravity("enableThrustersCancelGravity"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableUpDirThrustersCancelGravity("enableUpDirThrustersCancelGravity"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableThrustersFixedVerticalAccel("enableThrustersFixedVerticalAccel"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableBoost("enableBoost"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableBrake("enableBrake"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableTools("enableTools"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableStaticGrabbing("enableStaticGrabbing"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableEdgeOnlyStaticGrabbing("enableEdgeOnlyStaticGrabbing"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enablePunch("enablePunch"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableHandPropBounce("enableHandPropBounce"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableChargeBoost("enableChargeBoost"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_chargeBoostStunnerDuration("chargeBoostStunnerDuration"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableGrabBoost("enableGrabBoost"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableThrowReleaseDampening("enableThrowReleaseDampening"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableHockeyStop("enableHockeyStop"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enablePalmStop("enablePalmStop"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enablePalmCollisionOffset("enablePalmCollisionOffset"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_palmStopActivatesOnPaddle("palmStopActivatesOnPaddle"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableEasyPaddleSpeedGain("enableEasyPaddleSpeedGain"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_grabIncreasesFriction("grabIncreasesFriction"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableMagnetHands("enableMagnetHands"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableBallControlHandling("enableBallControlHandling"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableBallPhysicsHandling("enableBallPhysicsHandling"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableBallPaddleHandling("enableBallPaddleHandling"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enablePrototypeHandBallVisuals("enablePrototypeHandBallVisuals"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_hideBallWhenHoldingObject("hideBallWhenHoldingObject"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_hideBallWhenNotColliding("hideBallWhenNotColliding"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_hideBallOnGripButton("hideBallOnGripButton"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_hideBallDuringMagnetHand("hideBallDuringMagnetHand"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableBallDragAfterHit("enableBallDragAfterHit"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableBallDragAlwaysOn("enableBallDragAlwaysOn"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableBallDragSpinBounces("enableBallDragSpinBounces"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableEnemyPlayerGrab("enableEnemyPlayerGrab"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enablePlayerRollback("enablePlayerRollback"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_boostPowerFactor("boostPowerFactor"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableBoostEconomy("enableBoostEconomy"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_boostRechargeRate("boostRechargeRate"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_boostRechargeDelay("boostRechargeDelay"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_boostImpulseCooldown("boostImpulseCooldown"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_boostImpulseCost("boostImpulseCost"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_boostForceCostRate("boostForceCostRate"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_headBounceRestitution("headBounceRestitution"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_headBounceFriction("headBounceFriction"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_pushOffWindowInSecs("pushOffWindowInSecs"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_initialPushOffMaxSpeedDelta("initialPushOffMaxSpeedDelta"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_pushOffMomentumGainCooldown("pushOffMomentumGainCooldown"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_pushOffMomentumBounce("pushOffMomentumBounce"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_handsNoSlideImpactAngle("handsNoSlideImpactAngle"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_minVelForSlide("minVelForSlide"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_slidingNormalForceMin("slidingNormalForceMin"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_slidingNormalForceMax("slidingNormalForceMax"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_slidingFrictionStrength("slidingFrictionStrength"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableHandCollision("enableHandCollision"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableLaserPointers("enableLaserPointers"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_showMesh("showMesh"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_useComplexMesh("useComplexMesh"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_transferMomentumOnGrab("transferMomentumOnGrab"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_slideOnlyChecksImpactAngle("slideOnlyChecksImpactAngle"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_stunOnTackle("stunOnTackle"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_stunSelfOnTackle("stunSelfOnTackle"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_tackleEnemyTeamOnly("tackleEnemyTeamOnly"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_canTackleInitiator("canTackleInitiator"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_leechAlsoTackles("leechAlsoTackles"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_transferMomentumStrength("transferMomentumStrength"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_tackleMinSpeed("tackleMinSpeed"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_tackleBehindLeechAngle("tackleBehindLeechAngle"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_tackleMinLeechSpeed("tackleMinLeechSpeed"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_tackleMinDropSpeed("tackleMinDropSpeed"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_tackleDisableGrabTime("tackleDisableGrabTime"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_tackleDisableBallCollisionMinTime("tackleDisableBallCollisionMinTime"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_tackleDisableBallCollisionMaxTime("tackleDisableBallCollisionMaxTime"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_tackleDisableBallCollisionMinSpeedThreshold("tackleDisableBallCollisionMinSpeedThreshold"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_tackleDisableBallCollisionMaxSpeedThreshold("tackleDisableBallCollisionMaxSpeedThreshold"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_tackleDisableBallCollisionTimeThreshold("tackleDisableBallCollisionTimeThreshold"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_tackleDisableBallCollisionTacklerMinSpeedThreshold("tackleDisableBallCollisionTacklerMinSpeedThreshold"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_tackleAnchorTackleSpeed("tackleAnchorTackleSpeed"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_shouldClampSpeedOnGrabbed("shouldClampSpeedOnGrabbed"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_clampSpeedOnGrabbed("clampSpeedOnGrabbed"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_speedLines("speedLines"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_slidingRechargesBoost("slidingRechargesBoost"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_pushOffRechargesBoost("pushOffRechargesBoost"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_slidingRechargeBoostRate("slidingRechargeBoostRate"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_pushOffRechargeBoostRate("pushOffRechargeBoostRate"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_doTackleballSpeedDecay("doTackleballSpeedDecay"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_doSpeedDecay("doSpeedDecay"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_doSpeedDecayWhileHolding("doSpeedDecayWhileHolding"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_slidingPreventsDecay("slidingPreventsDecay"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_timeToStartDecay("timeToStartDecay"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_speedDecayStart("speedDecayStart"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_speedDecayEnd("speedDecayEnd"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_speedDecayStartRate("speedDecayStartRate"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_speedDecayEndRate("speedDecayEndRate"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_discInteractionDebug("discInteractionDebug"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_clientPredictedHits("clientPredictedHits"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_bigChinDistance("bigChinDistance"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableMagnetBall("enableMagnetBall"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_magnetBallUsesGrip("magnetBallUsesGrip"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_magnetBallStrength("magnetBallStrength"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_magnetBallDotOffset("magnetBallDotOffset"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_canMagnetHandStopAnySurface("canMagnetHandStopAnySurface"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_rollbackInputOffset("rollbackInputOffset"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_combineBallPushbackStrength("combineBallPushbackStrength"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_doRollbackCombineVel("doRollbackCombineVel"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_doRollbackAlwaysPushback("doRollbackAlwaysPushback"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_rollbackAlwaysPushbackPct("rollbackAlwaysPushbackPct"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_doRollbackPlayerPushback("doRollbackPlayerPushback"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_rollbackPlayerPushbackPct("rollbackPlayerPushbackPct"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_rollbackPushbackBallSlowdown("rollbackPushbackBallSlowdown"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_rollbackPushbackClamp("rollbackPushbackClamp"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_rollbackPushbackDisableContactTime("rollbackPushbackDisableContactTime"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_rollbackClientVerification("rollbackClientVerification"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_rollbackClientRecord("rollbackClientRecord"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_holdingPushOffMultiplier("holdingPushOffMultiplier"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_pushOffSpeedKey1("pushOffSpeedKey1"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_pushOffSpeedKey2("pushOffSpeedKey2"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_pushOffSpeedKey3("pushOffSpeedKey3"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_pushOffSpeedKey4("pushOffSpeedKey4"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_pushOffSpeedValue1("pushOffSpeedValue1"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_pushOffSpeedValue2("pushOffSpeedValue2"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_pushOffSpeedValue3("pushOffSpeedValue3"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_pushOffSpeedValue4("pushOffSpeedValue4"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_FrictionClimbFrictionStrength("FrictionClimbFrictionStrength"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_FrictionClimbGripFrictionStrength("FrictionClimbGripFrictionStrength"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_StrongFrictionClimbImpactSurfaceAngleThreshold("StrongFrictionClimbImpactSurfaceAngleThreshold"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_WeakFrictionClimbImpactSurfaceAngleThreshold("WeakFrictionClimbImpactSurfaceAngleThreshold"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_EnableTouchUI("EnableTouchUI"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_CanToggleDebugBoost("CanToggleDebugBoost"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_CanForceDeath("CanForceDeath"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_ballSettings("ballSettings"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_canHold("canHold"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_speedLimitWhileHolding("speedLimitWhileHolding"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_brakeStrengthWhileHolding("brakeStrengthWhileHolding"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_thrusterBeginStrengthWhileHolding("thrusterBeginStrengthWhileHolding"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_maxSpeed("maxSpeed"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_gravityScale("gravityScale"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_restitution("restitution"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_pushOffClampDeltaMulti("pushOffClampDeltaMulti"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_ballHolderTerminalVelocity("ballHolderTerminalVelocity"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_rollingBounceSpeedThreshold("rollingBounceSpeedThreshold"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_frictionAffectsBounceDirection("frictionAffectsBounceDirection"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_frictionBounceScale("frictionBounceScale"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_spinBounceFrictionScale("spinBounceFrictionScale"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_crossSpinCurveStrength("crossSpinCurveStrength"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_crossSpinAngularDecayFactor("crossSpinAngularDecayFactor"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_bounceMode("bounceMode"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_massDistribution("massDistribution"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_useSurfacePhysicsMaterials("useSurfacePhysicsMaterials"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_rollingFriction("rollingFriction"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_kineticFriction("kineticFriction"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_staticFriction("staticFriction"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_angularDamping("angularDamping"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_angularDampingWhenStopped("angularDampingWhenStopped"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_rollingGravityMultiplier("rollingGravityMultiplier"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_effectiveMass("effectiveMass"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_applyMagnusEffect("applyMagnusEffect"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_magnusEffectFactor("magnusEffectFactor"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_gameStateSettings("gameStateSettings"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_visualizePriorityProps("visualizePriorityProps"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_ticketSettings("ticketSettings"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_homeMaxVerifiedTickets("homeMaxVerifiedTickets"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_awayMaxVerifiedTickets("awayMaxVerifiedTickets"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_instantReplaySettings("instantReplaySettings"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_notablePlayerDistance("notablePlayerDistance"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_playOnGoal("playOnGoal"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enabled("enabled"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_highQuality("highQuality"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_serverReplaySettings("serverReplaySettings"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableServerReplays("enableServerReplays"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_maxDurationSeconds("maxDurationSeconds"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_maxSizeMb("maxSizeMb"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_networkingSettings("networkingSettings"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableNetFiltering("enableNetFiltering"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_defaultUsername("defaultUsername"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_canFly("canFly"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_debugMovingActorSpeed("debugMovingActorSpeed"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_practiceMode("practiceMode"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_controlPanelSettings("controlPanelSettings"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_allowRestarts("allowRestarts"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_allowArenaSettingsPanel("allowArenaSettingsPanel"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_halfcourtMode1("halfcourtMode1"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_halfcourtMode2("halfcourtMode2"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_featureFlags("featureFlags"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_CoolFeatureString("CoolFeatureString"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_manualResetTrigger("manualResetTrigger"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_developmentInsightsProfileURL("developmentInsightsProfileURL"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_developmentBotBehavior("developmentBotBehavior"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_maxPlayers("maxPlayers"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_stationConfig("stationConfig"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_StationAnnouncement("StationAnnouncement"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_BoardTextureUrl1("BoardTextureUrl1"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_BoardTextureUrl2("BoardTextureUrl2"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_BoardTextureUrl3("BoardTextureUrl3"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_BoardTextureUrl4("BoardTextureUrl4"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_BoardTextureUrl5("BoardTextureUrl5"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_BoardTextureUrl6("BoardTextureUrl6"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_BoardTextureUrl7("BoardTextureUrl7"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_BoardTextureUrl8("BoardTextureUrl8"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_BoardTextureUrl9("BoardTextureUrl9"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_BoardTextureUrl10("BoardTextureUrl10"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_BoardTextureUrl11("BoardTextureUrl11"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_BoardTextureUrl12("BoardTextureUrl12"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_BoardTextureUrl13("BoardTextureUrl13"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_BoardTextureUrl14("BoardTextureUrl14"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_SignPlazaFront("SignPlazaFront"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_SignPlazaWest("SignPlazaWest"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_SignPlazaEast("SignPlazaEast"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_SignComplexWest("SignComplexWest"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_SignComplexEast("SignComplexEast"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_SignComplexBasement("SignComplexBasement"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_SignArenaPrime("SignArenaPrime"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_statusBoardTKBMainUrl("statusBoardTKBMainUrl"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_statusBoardTKBSidesUrl("statusBoardTKBSidesUrl"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_statusBoardTKBBack1Url("statusBoardTKBBack1Url"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_statusBoardTKBBack2Url("statusBoardTKBBack2Url"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_kingsCourtTeamLogosUrl("kingsCourtTeamLogosUrl"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_RookieStationLoaded("RookieStationLoaded"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableFanfareTKB("enableFanfareTKB"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableFanfarePKR("enableFanfarePKR"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableFanfareCLB("enableFanfareCLB"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableFanfareAnnex("enableFanfareAnnex"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_outOfBoundsSettings("outOfBoundsSettings"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_outOfBoundsMode("outOfBoundsMode"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableRoboRoaches("enableRoboRoaches"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_allowSpectatorVoip("allowSpectatorVoip"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_spectator("spectator"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_scaleRendererWhenClose("scaleRendererWhenClose"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_scaleRendererWhenCloseDistance("scaleRendererWhenCloseDistance"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_disableNetworkPrioritization("disableNetworkPrioritization"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_visualEffects("visualEffects"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_fireworksOn("fireworksOn"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_gateKeeperVolumes("gateKeeperVolumes"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_circuitLoungeLocked("circuitLoungeLocked"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_driftplexLocked("driftplexLocked"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_complexLocked("complexLocked"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_officeLocked("officeLocked"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_spawnPointSettings("spawnPointSettings"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_overrideSpawnPoint("overrideSpawnPoint"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_overriddenSpawnLocationX("overriddenSpawnLocationX"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_overriddenSpawnLocationY("overriddenSpawnLocationY"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_overriddenSpawnLocationZ("overriddenSpawnLocationZ"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_overriddenSpawnRotationPitch("overriddenSpawnRotationPitch"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_overriddenSpawnRotationYaw("overriddenSpawnRotationYaw"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_overriddenSpawnRotationRoll("overriddenSpawnRotationRoll"); // ANSI, FNAME_Add (FName ctor 0x141149d20)

	// 0x140ef9d30
	FA2ConfigSchemaGroup* BuildA2ConfigSchema()
	{
		FA2ConfigSchemaGroup* Root =
			new FA2ConfigSchemaGroup(Name_config, {
				new FA2ConfigSchemaGroup(Name_player, {
					new FA2ConfigSchemaFloat(Name_defaultPlayerGravity, 0.0f),
					new FA2ConfigSchemaFloat(Name_brakeStrength, 600.0f),
					new FA2ConfigSchemaFloat(Name_highSpeedBrakeStrength, 1000.0f),
					new FA2ConfigSchemaFloat(Name_brakeHighSpeedThreshold, 1200.0f),
					new FA2ConfigSchemaBool(Name_pushOffAlwaysAdds, false),
					new FA2ConfigSchemaBool(Name_pushOffMomentumProjects, false),
					new FA2ConfigSchemaBool(Name_enableHeartBall, true),
					new FA2ConfigSchemaFloat(Name_smallThrusterDeAccelAngleStart, 0.0f),
					new FA2ConfigSchemaFloat(Name_smallThrusterDeAccelMaxStrength, 800.0f),
					new FA2ConfigSchemaFloat(Name_smallThrusterBeginStrength, 450.0f),
					new FA2ConfigSchemaFloat(Name_smallThrusterEndStrength, 450.0f),
					new FA2ConfigSchemaFloat(Name_smallThrusterBeginSpeedFalloff, 350.0f),
					new FA2ConfigSchemaFloat(Name_smallThrusterEndSpeedFalloff, 800.0f),
					new FA2ConfigSchemaFloat(Name_bigBoosterStrength, 500.0f),
					new FA2ConfigSchemaFloat(Name_chargeBoostStrength, 400.0f),
					new FA2ConfigSchemaFloat(Name_maxBigBoosterSpeed, 1250.0f),
					new FA2ConfigSchemaFloat(Name_maxThrusterSpeed, 800.0f),
					new FA2ConfigSchemaBool(Name_bigBoosterOnHand, false),
					new FA2ConfigSchemaBool(Name_enableThrusters, true),
					new FA2ConfigSchemaBool(Name_enableThrustersCausesDeAccel, false),
					new FA2ConfigSchemaBool(Name_enableThrustersCancelGravity, false),
					new FA2ConfigSchemaBool(Name_enableUpDirThrustersCancelGravity, true),
					new FA2ConfigSchemaBool(Name_enableThrustersFixedVerticalAccel, false),
					new FA2ConfigSchemaBool(Name_enableBoost, false),
					new FA2ConfigSchemaBool(Name_enableBrake, false),
					new FA2ConfigSchemaBool(Name_enableTools, false),
					new FA2ConfigSchemaBool(Name_enableStaticGrabbing, false),
					new FA2ConfigSchemaBool(Name_enableEdgeOnlyStaticGrabbing, false),
					new FA2ConfigSchemaBool(Name_enablePunch, false),
					new FA2ConfigSchemaBool(Name_enableHandPropBounce, true),
					new FA2ConfigSchemaBool(Name_enableChargeBoost, false),
					new FA2ConfigSchemaFloat(Name_chargeBoostStunnerDuration, 2.5f),
					new FA2ConfigSchemaBool(Name_enableGrabBoost, false),
					new FA2ConfigSchemaBool(Name_enableThrowReleaseDampening, true),
					new FA2ConfigSchemaBool(Name_enableHockeyStop, false),
					new FA2ConfigSchemaBool(Name_enablePalmStop, false),
					new FA2ConfigSchemaBool(Name_enablePalmCollisionOffset, true),
					new FA2ConfigSchemaBool(Name_palmStopActivatesOnPaddle, false),
					new FA2ConfigSchemaBool(Name_enableEasyPaddleSpeedGain, false),
					new FA2ConfigSchemaBool(Name_grabIncreasesFriction, true),
					new FA2ConfigSchemaBool(Name_enableMagnetHands, true),
					new FA2ConfigSchemaBool(Name_enableBallControlHandling, false),
					new FA2ConfigSchemaBool(Name_enableBallPhysicsHandling, true),
					new FA2ConfigSchemaBool(Name_enableBallPaddleHandling, true),
					new FA2ConfigSchemaBool(Name_enablePrototypeHandBallVisuals, true),
					new FA2ConfigSchemaBool(Name_hideBallWhenHoldingObject, false),
					new FA2ConfigSchemaBool(Name_hideBallWhenNotColliding, true),
					new FA2ConfigSchemaBool(Name_hideBallOnGripButton, true),
					new FA2ConfigSchemaBool(Name_hideBallDuringMagnetHand, true),
					new FA2ConfigSchemaBool(Name_enableBallDragAfterHit, false),
					new FA2ConfigSchemaBool(Name_enableBallDragAlwaysOn, false),
					new FA2ConfigSchemaBool(Name_enableBallDragSpinBounces, false),
					new FA2ConfigSchemaBool(Name_enableEnemyPlayerGrab, true),
					new FA2ConfigSchemaBool(Name_enablePlayerRollback, true),
					new FA2ConfigSchemaFloat(Name_boostPowerFactor, 1.0f),
					new FA2ConfigSchemaBool(Name_enableBoostEconomy, true),
					new FA2ConfigSchemaFloat(Name_boostRechargeRate, 0.0f),
					new FA2ConfigSchemaFloat(Name_boostRechargeDelay, 1.0f),
					new FA2ConfigSchemaFloat(Name_boostImpulseCooldown, 0.0f),
					new FA2ConfigSchemaFloat(Name_boostImpulseCost, 0.25f),
					new FA2ConfigSchemaFloat(Name_boostForceCostRate, 0.25f),
					new FA2ConfigSchemaFloat(Name_headBounceRestitution, 0.35f),
					new FA2ConfigSchemaFloat(Name_headBounceFriction, 0.1f),
					new FA2ConfigSchemaFloat(Name_pushOffWindowInSecs, 1.0f),
					new FA2ConfigSchemaFloat(Name_initialPushOffMaxSpeedDelta, 500.0f),
					new FA2ConfigSchemaFloat(Name_pushOffMomentumGainCooldown, 0.3f),
					new FA2ConfigSchemaFloat(Name_pushOffMomentumBounce, 0.0f),
					new FA2ConfigSchemaFloat(Name_handsNoSlideImpactAngle, 30.0f),
					new FA2ConfigSchemaFloat(Name_minVelForSlide, 100.0f),
					new FA2ConfigSchemaFloat(Name_slidingNormalForceMin, 0.5f),
					new FA2ConfigSchemaFloat(Name_slidingNormalForceMax, 0.5f),
					new FA2ConfigSchemaFloat(Name_slidingFrictionStrength, 0.0f),
					new FA2ConfigSchemaBool(Name_enableHandCollision, true),
					new FA2ConfigSchemaBool(Name_enableLaserPointers, false),
					new FA2ConfigSchemaBool(Name_showMesh, false),
					new FA2ConfigSchemaBool(Name_useComplexMesh, true),
					new FA2ConfigSchemaBool(Name_transferMomentumOnGrab, true),
					new FA2ConfigSchemaBool(Name_slideOnlyChecksImpactAngle, true),
					new FA2ConfigSchemaBool(Name_stunOnTackle, true),
					new FA2ConfigSchemaBool(Name_stunSelfOnTackle, true),
					new FA2ConfigSchemaBool(Name_tackleEnemyTeamOnly, true),
					new FA2ConfigSchemaBool(Name_canTackleInitiator, true),
					new FA2ConfigSchemaBool(Name_leechAlsoTackles, true),
					new FA2ConfigSchemaFloat(Name_transferMomentumStrength, 1.65f),
					new FA2ConfigSchemaFloat(Name_tackleMinSpeed, 200.0f),
					new FA2ConfigSchemaFloat(Name_tackleBehindLeechAngle, 45.0f),
					new FA2ConfigSchemaFloat(Name_tackleMinLeechSpeed, 200.0f),
					new FA2ConfigSchemaFloat(Name_tackleMinDropSpeed, 400.0f),
					new FA2ConfigSchemaFloat(Name_tackleDisableGrabTime, 1.0f),
					new FA2ConfigSchemaFloat(Name_tackleDisableBallCollisionMinTime, 0.0f),
					new FA2ConfigSchemaFloat(Name_tackleDisableBallCollisionMaxTime, 0.22f),
					new FA2ConfigSchemaFloat(Name_tackleDisableBallCollisionMinSpeedThreshold, 2.0f),
					new FA2ConfigSchemaFloat(Name_tackleDisableBallCollisionMaxSpeedThreshold, 4.0f),
					new FA2ConfigSchemaFloat(Name_tackleDisableBallCollisionTimeThreshold, 0.5f),
					new FA2ConfigSchemaFloat(Name_tackleDisableBallCollisionTacklerMinSpeedThreshold, 4.5f),
					new FA2ConfigSchemaFloat(Name_tackleAnchorTackleSpeed, 0.0f),
					new FA2ConfigSchemaBool(Name_shouldClampSpeedOnGrabbed, true),
					new FA2ConfigSchemaFloat(Name_clampSpeedOnGrabbed, 1200.0f),
					new FA2ConfigSchemaBool(Name_speedLines, true),
					new FA2ConfigSchemaBool(Name_slidingRechargesBoost, false),
					new FA2ConfigSchemaBool(Name_pushOffRechargesBoost, false),
					new FA2ConfigSchemaFloat(Name_slidingRechargeBoostRate, 0.002f),
					new FA2ConfigSchemaFloat(Name_pushOffRechargeBoostRate, 0.05f),
					new FA2ConfigSchemaBool(Name_doTackleballSpeedDecay, false),
					new FA2ConfigSchemaBool(Name_doSpeedDecay, false),
					new FA2ConfigSchemaBool(Name_doSpeedDecayWhileHolding, true),
					new FA2ConfigSchemaBool(Name_slidingPreventsDecay, false),
					new FA2ConfigSchemaFloat(Name_timeToStartDecay, 0.0f),
					new FA2ConfigSchemaFloat(Name_speedDecayStart, 1000.0f),
					new FA2ConfigSchemaFloat(Name_speedDecayEnd, 1700.0f),
					new FA2ConfigSchemaFloat(Name_speedDecayStartRate, 50.0f),
					new FA2ConfigSchemaFloat(Name_speedDecayEndRate, 200.0f),
					new FA2ConfigSchemaBool(Name_discInteractionDebug, false),
					new FA2ConfigSchemaBool(Name_clientPredictedHits, true),
					new FA2ConfigSchemaFloat(Name_bigChinDistance, 55.0f),
					new FA2ConfigSchemaBool(Name_enableMagnetBall, false),
					new FA2ConfigSchemaBool(Name_magnetBallUsesGrip, true),
					new FA2ConfigSchemaFloat(Name_magnetBallStrength, 350.0f),
					new FA2ConfigSchemaFloat(Name_magnetBallDotOffset, -1.0f),
					new FA2ConfigSchemaBool(Name_canMagnetHandStopAnySurface, false),
					new FA2ConfigSchemaFloat(Name_rollbackInputOffset, 0.0f),
					new FA2ConfigSchemaFloat(Name_combineBallPushbackStrength, 0.3f),
					new FA2ConfigSchemaBool(Name_doRollbackCombineVel, false),
					new FA2ConfigSchemaBool(Name_doRollbackAlwaysPushback, false),
					new FA2ConfigSchemaFloat(Name_rollbackAlwaysPushbackPct, 0.15f),
					new FA2ConfigSchemaBool(Name_doRollbackPlayerPushback, true),
					new FA2ConfigSchemaFloat(Name_rollbackPlayerPushbackPct, 0.15f),
					new FA2ConfigSchemaFloat(Name_rollbackPushbackBallSlowdown, 0.1f),
					new FA2ConfigSchemaFloat(Name_rollbackPushbackClamp, 300.0f),
					new FA2ConfigSchemaFloat(Name_rollbackPushbackDisableContactTime, 0.1f),
					new FA2ConfigSchemaBool(Name_rollbackClientVerification, true),
					new FA2ConfigSchemaBool(Name_rollbackClientRecord, false),
					new FA2ConfigSchemaFloat(Name_holdingPushOffMultiplier, 0.95f),
					new FA2ConfigSchemaFloat(Name_pushOffSpeedKey1, 500.0f),
					new FA2ConfigSchemaFloat(Name_pushOffSpeedKey2, 650.0f),
					new FA2ConfigSchemaFloat(Name_pushOffSpeedKey3, 900.0f),
					new FA2ConfigSchemaFloat(Name_pushOffSpeedKey4, 1050.0f),
					new FA2ConfigSchemaFloat(Name_pushOffSpeedValue1, 150.0f),
					new FA2ConfigSchemaFloat(Name_pushOffSpeedValue2, 80.0f),
					new FA2ConfigSchemaFloat(Name_pushOffSpeedValue3, 50.0f),
					new FA2ConfigSchemaFloat(Name_pushOffSpeedValue4, 10.0f),
					new FA2ConfigSchemaFloat(Name_FrictionClimbFrictionStrength, 0.0f),
					new FA2ConfigSchemaFloat(Name_FrictionClimbGripFrictionStrength, 6600.0f),
					new FA2ConfigSchemaFloat(Name_StrongFrictionClimbImpactSurfaceAngleThreshold, 45.0f),
					new FA2ConfigSchemaFloat(Name_WeakFrictionClimbImpactSurfaceAngleThreshold, 75.0f),
					new FA2ConfigSchemaBool(Name_EnableTouchUI, true),
					new FA2ConfigSchemaBool(Name_CanToggleDebugBoost, false),
					new FA2ConfigSchemaBool(Name_CanForceDeath, false)
				}),
				new FA2ConfigSchemaGroup(Name_ballSettings, {
					new FA2ConfigSchemaBool(Name_canHold, true),
					new FA2ConfigSchemaFloat(Name_speedLimitWhileHolding, -1.0f),
					new FA2ConfigSchemaFloat(Name_brakeStrengthWhileHolding, 200.0f),
					new FA2ConfigSchemaFloat(Name_thrusterBeginStrengthWhileHolding, 250.0f),
					new FA2ConfigSchemaFloat(Name_maxSpeed, 0.0f),
					new FA2ConfigSchemaFloat(Name_gravityScale, 1.0f),
					new FA2ConfigSchemaFloat(Name_restitution, 0.6f),
					new FA2ConfigSchemaFloat(Name_pushOffClampDeltaMulti, 0.6f),
					new FA2ConfigSchemaFloat(Name_ballHolderTerminalVelocity, 250.0f),
					new FA2ConfigSchemaFloat(Name_rollingBounceSpeedThreshold, 50.0f),
					new FA2ConfigSchemaBool(Name_frictionAffectsBounceDirection, false),
					new FA2ConfigSchemaFloat(Name_frictionBounceScale, 1.0f),
					new FA2ConfigSchemaFloat(Name_spinBounceFrictionScale, 1.0f),
					new FA2ConfigSchemaFloat(Name_crossSpinCurveStrength, 0.001f),
					new FA2ConfigSchemaFloat(Name_crossSpinAngularDecayFactor, 5.0f),
					new FA2ConfigSchemaFloat(Name_bounceMode, 1.0f),
					new FA2ConfigSchemaFloat(Name_massDistribution, 1.0f),
					new FA2ConfigSchemaBool(Name_useSurfacePhysicsMaterials, true),
					new FA2ConfigSchemaFloat(Name_rollingFriction, 0.05f),
					new FA2ConfigSchemaFloat(Name_kineticFriction, 0.5f),
					new FA2ConfigSchemaFloat(Name_staticFriction, 0.8f),
					new FA2ConfigSchemaFloat(Name_angularDamping, 0.01f),
					new FA2ConfigSchemaFloat(Name_angularDampingWhenStopped, 10.0f),
					new FA2ConfigSchemaFloat(Name_rollingGravityMultiplier, 1.0f),
					new FA2ConfigSchemaFloat(Name_effectiveMass, 0.6f),
					new FA2ConfigSchemaBool(Name_applyMagnusEffect, false),
					new FA2ConfigSchemaFloat(Name_magnusEffectFactor, 1.0f)
				}),
				new FA2ConfigSchemaGroup(Name_gameStateSettings, {
					new FA2ConfigSchemaBool(Name_visualizePriorityProps, false)
				}),
				new FA2ConfigSchemaGroup(Name_ticketSettings, {
					new FA2ConfigSchemaFloat(Name_homeMaxVerifiedTickets, 4.0f),
					new FA2ConfigSchemaFloat(Name_awayMaxVerifiedTickets, 4.0f)
				}),
				new FA2ConfigSchemaGroup(Name_instantReplaySettings, {
					new FA2ConfigSchemaFloat(Name_notablePlayerDistance, 300.0f),
					new FA2ConfigSchemaBool(Name_playOnGoal, false),
					new FA2ConfigSchemaBool(Name_enabled, true),
					new FA2ConfigSchemaBool(Name_highQuality, true)
				}),
				new FA2ConfigSchemaGroup(Name_serverReplaySettings, {
					new FA2ConfigSchemaBool(Name_enableServerReplays, false),
					new FA2ConfigSchemaFloat(Name_maxDurationSeconds, 300.0f),
					new FA2ConfigSchemaFloat(Name_maxSizeMb, 100.0f)
				}),
				new FA2ConfigSchemaGroup(Name_networkingSettings, {
					new FA2ConfigSchemaBool(Name_enableNetFiltering, false)
				}),
				new FA2ConfigSchemaString(Name_defaultUsername, FString("Username123")),
				new FA2ConfigSchemaBool(Name_canFly, true),
				new FA2ConfigSchemaFloat(Name_debugMovingActorSpeed, 400.0f),
				new FA2ConfigSchemaBool(Name_practiceMode, false),
				new FA2ConfigSchemaGroup(Name_controlPanelSettings, {
					new FA2ConfigSchemaBool(Name_allowRestarts, true)
				}),
				new FA2ConfigSchemaBool(Name_allowArenaSettingsPanel, false),
				new FA2ConfigSchemaBool(Name_halfcourtMode1, false),
				new FA2ConfigSchemaBool(Name_halfcourtMode2, false),
				new FA2ConfigSchemaGroup(Name_featureFlags, {
					new FA2ConfigSchemaString(Name_CoolFeatureString, FString("This value is even cooler, seriously"))
				}),
				new FA2ConfigSchemaFloat(Name_manualResetTrigger, 0.0f),
				new FA2ConfigSchemaString(Name_developmentInsightsProfileURL, FString("")),
				new FA2ConfigSchemaString(Name_developmentBotBehavior, FString("")),
				new FA2ConfigSchemaFloat(Name_maxPlayers, 75.0f),
				new FA2ConfigSchemaGroup(Name_stationConfig, {
					new FA2ConfigSchemaString(Name_StationAnnouncement, FString("Welcome to Halcyon Ring")),
					new FA2ConfigSchemaString(Name_BoardTextureUrl1, FString("")),
					new FA2ConfigSchemaString(Name_BoardTextureUrl2, FString("")),
					new FA2ConfigSchemaString(Name_BoardTextureUrl3, FString("")),
					new FA2ConfigSchemaString(Name_BoardTextureUrl4, FString("")),
					new FA2ConfigSchemaString(Name_BoardTextureUrl5, FString("")),
					new FA2ConfigSchemaString(Name_BoardTextureUrl6, FString("")),
					new FA2ConfigSchemaString(Name_BoardTextureUrl7, FString("")),
					new FA2ConfigSchemaString(Name_BoardTextureUrl8, FString("")),
					new FA2ConfigSchemaString(Name_BoardTextureUrl9, FString("")),
					new FA2ConfigSchemaString(Name_BoardTextureUrl10, FString("")),
					new FA2ConfigSchemaString(Name_BoardTextureUrl11, FString("")),
					new FA2ConfigSchemaString(Name_BoardTextureUrl12, FString("")),
					new FA2ConfigSchemaString(Name_BoardTextureUrl13, FString("")),
					new FA2ConfigSchemaString(Name_BoardTextureUrl14, FString("")),
					new FA2ConfigSchemaString(Name_SignPlazaFront, FString("")),
					new FA2ConfigSchemaString(Name_SignPlazaWest, FString("")),
					new FA2ConfigSchemaString(Name_SignPlazaEast, FString("")),
					new FA2ConfigSchemaString(Name_SignComplexWest, FString("")),
					new FA2ConfigSchemaString(Name_SignComplexEast, FString("")),
					new FA2ConfigSchemaString(Name_SignComplexBasement, FString("")),
					new FA2ConfigSchemaString(Name_SignArenaPrime, FString("")),
					new FA2ConfigSchemaString(Name_statusBoardTKBMainUrl, FString("")),
					new FA2ConfigSchemaString(Name_statusBoardTKBSidesUrl, FString("")),
					new FA2ConfigSchemaString(Name_statusBoardTKBBack1Url, FString("")),
					new FA2ConfigSchemaString(Name_statusBoardTKBBack2Url, FString("")),
					new FA2ConfigSchemaString(Name_kingsCourtTeamLogosUrl, FString("")),
					new FA2ConfigSchemaBool(Name_RookieStationLoaded, false),
					new FA2ConfigSchemaBool(Name_enableFanfareTKB, false),
					new FA2ConfigSchemaBool(Name_enableFanfarePKR, false),
					new FA2ConfigSchemaBool(Name_enableFanfareCLB, false),
					new FA2ConfigSchemaBool(Name_enableFanfareAnnex, false)
				}),
				new FA2ConfigSchemaGroup(Name_outOfBoundsSettings, {
					new FA2ConfigSchemaFloat(Name_outOfBoundsMode, 0.0f)
				}),
				new FA2ConfigSchemaBool(Name_enableRoboRoaches, true),
				new FA2ConfigSchemaBool(Name_allowSpectatorVoip, false),
				new FA2ConfigSchemaGroup(Name_spectator, {
					new FA2ConfigSchemaBool(Name_scaleRendererWhenClose, false),
					new FA2ConfigSchemaFloat(Name_scaleRendererWhenCloseDistance, 500.0f),
					new FA2ConfigSchemaBool(Name_disableNetworkPrioritization, false)
				}),
				new FA2ConfigSchemaGroup(Name_visualEffects, {
					new FA2ConfigSchemaBool(Name_fireworksOn, false)
				}),
				new FA2ConfigSchemaGroup(Name_gateKeeperVolumes, {
					new FA2ConfigSchemaBool(Name_circuitLoungeLocked, false),
					new FA2ConfigSchemaBool(Name_driftplexLocked, false),
					new FA2ConfigSchemaBool(Name_complexLocked, false),
					new FA2ConfigSchemaBool(Name_officeLocked, false)
				}),
				new FA2ConfigSchemaGroup(Name_spawnPointSettings, {
					new FA2ConfigSchemaBool(Name_overrideSpawnPoint, false),
					new FA2ConfigSchemaFloat(Name_overriddenSpawnLocationX, 0.00123f),
					new FA2ConfigSchemaFloat(Name_overriddenSpawnLocationY, 0.00123f),
					new FA2ConfigSchemaFloat(Name_overriddenSpawnLocationZ, 0.00123f),
					new FA2ConfigSchemaFloat(Name_overriddenSpawnRotationPitch, 0.00123f),
					new FA2ConfigSchemaFloat(Name_overriddenSpawnRotationYaw, 0.00123f),
					new FA2ConfigSchemaFloat(Name_overriddenSpawnRotationRoll, 0.00123f)
				})
			});
		int32 Counter = 0;
		Root->Layout(Counter);
		return Root;
	}
}

FA2ConfigSchemaGroup* GA2ConfigSchema = BuildA2ConfigSchema();

// 0x149d70090 (static initialiser not located)
FA2ConfigValueBlock GA2ConfigDefaultValues(GA2ConfigSchema);

namespace A2ConfigKeys
{
	FA2ConfigKey allowArenaSettingsPanel(GA2ConfigSchema, Name_allowArenaSettingsPanel); // 0x140f01b20 0x149d71920
	FA2ConfigKey allowRestarts(GA2ConfigSchema, Name_controlPanelSettings, Name_allowRestarts); // 0x140f01b70 0x149d71918
	FA2ConfigKey allowSpectatorVoip(GA2ConfigSchema, Name_allowSpectatorVoip); // 0x140f01be0 0x149d71a70
	FA2ConfigKey angularDamping(GA2ConfigSchema, Name_ballSettings, Name_angularDamping); // 0x140f01c30 0x149d71870
	FA2ConfigKey angularDampingWhenStopped(GA2ConfigSchema, Name_ballSettings, Name_angularDampingWhenStopped); // 0x140f01ca0 0x149d71878
	FA2ConfigKey applyMagnusEffect(GA2ConfigSchema, Name_ballSettings, Name_applyMagnusEffect); // 0x140f01d10 0x149d71890
	FA2ConfigKey awayMaxVerifiedTickets(GA2ConfigSchema, Name_ticketSettings, Name_awayMaxVerifiedTickets); // 0x140f01d80 0x149d718b0
	FA2ConfigKey ballHolderTerminalVelocity(GA2ConfigSchema, Name_ballSettings, Name_ballHolderTerminalVelocity); // 0x140f01df0 0x149d71808
	FA2ConfigKey bigBoosterOnHand(GA2ConfigSchema, Name_player, Name_bigBoosterOnHand); // 0x140f01e60 0x149d713b0
	FA2ConfigKey bigBoosterStrength(GA2ConfigSchema, Name_player, Name_bigBoosterStrength); // 0x140f01ed0 0x149d71390
	FA2ConfigKey bigChinDistance(GA2ConfigSchema, Name_player, Name_bigChinDistance); // 0x140f01f40 0x149d716b8
	FA2ConfigKey BoardTextureUrl10(GA2ConfigSchema, Name_stationConfig, Name_BoardTextureUrl10); // 0x140f01fb0 0x149d719b0
	FA2ConfigKey BoardTextureUrl11(GA2ConfigSchema, Name_stationConfig, Name_BoardTextureUrl11); // 0x140f02020 0x149d719b8
	FA2ConfigKey BoardTextureUrl12(GA2ConfigSchema, Name_stationConfig, Name_BoardTextureUrl12); // 0x140f02090 0x149d719c0
	FA2ConfigKey BoardTextureUrl13(GA2ConfigSchema, Name_stationConfig, Name_BoardTextureUrl13); // 0x140f02100 0x149d719c8
	FA2ConfigKey BoardTextureUrl14(GA2ConfigSchema, Name_stationConfig, Name_BoardTextureUrl14); // 0x140f02170 0x149d719d0
	FA2ConfigKey BoardTextureUrl1(GA2ConfigSchema, Name_stationConfig, Name_BoardTextureUrl1); // 0x140f021e0 0x149d71968
	FA2ConfigKey BoardTextureUrl2(GA2ConfigSchema, Name_stationConfig, Name_BoardTextureUrl2); // 0x140f02250 0x149d71970
	FA2ConfigKey BoardTextureUrl3(GA2ConfigSchema, Name_stationConfig, Name_BoardTextureUrl3); // 0x140f022c0 0x149d71978
	FA2ConfigKey BoardTextureUrl4(GA2ConfigSchema, Name_stationConfig, Name_BoardTextureUrl4); // 0x140f02330 0x149d71980
	FA2ConfigKey BoardTextureUrl5(GA2ConfigSchema, Name_stationConfig, Name_BoardTextureUrl5); // 0x140f023a0 0x149d71988
	FA2ConfigKey BoardTextureUrl6(GA2ConfigSchema, Name_stationConfig, Name_BoardTextureUrl6); // 0x140f02410 0x149d71990
	FA2ConfigKey BoardTextureUrl7(GA2ConfigSchema, Name_stationConfig, Name_BoardTextureUrl7); // 0x140f02480 0x149d71998
	FA2ConfigKey BoardTextureUrl8(GA2ConfigSchema, Name_stationConfig, Name_BoardTextureUrl8); // 0x140f024f0 0x149d719a0
	FA2ConfigKey BoardTextureUrl9(GA2ConfigSchema, Name_stationConfig, Name_BoardTextureUrl9); // 0x140f02560 0x149d719a8
	FA2ConfigKey boostForceCostRate(GA2ConfigSchema, Name_player, Name_boostForceCostRate); // 0x140f025d0 0x149d71508
	FA2ConfigKey boostImpulseCooldown(GA2ConfigSchema, Name_player, Name_boostImpulseCooldown); // 0x140f02640 0x149d714f8
	FA2ConfigKey boostImpulseCost(GA2ConfigSchema, Name_player, Name_boostImpulseCost); // 0x140f026b0 0x149d71500
	FA2ConfigKey boostPowerFactor(GA2ConfigSchema, Name_player, Name_boostPowerFactor); // 0x140f02720 0x149d714d8
	FA2ConfigKey boostRechargeDelay(GA2ConfigSchema, Name_player, Name_boostRechargeDelay); // 0x140f02790 0x149d714f0
	FA2ConfigKey boostRechargeRate(GA2ConfigSchema, Name_player, Name_boostRechargeRate); // 0x140f02800 0x149d714e8
	FA2ConfigKey bounceMode(GA2ConfigSchema, Name_ballSettings, Name_bounceMode); // 0x140f02870 0x149d71840
	FA2ConfigKey brakeHighSpeedThreshold(GA2ConfigSchema, Name_player, Name_brakeHighSpeedThreshold); // 0x140f028e0 0x149d71340
	FA2ConfigKey brakeStrength(GA2ConfigSchema, Name_player, Name_brakeStrength); // 0x140f02950 0x149d71330
	FA2ConfigKey brakeStrengthWhileHolding(GA2ConfigSchema, Name_ballSettings, Name_brakeStrengthWhileHolding); // 0x140f029c0 0x149d717d8
	FA2ConfigKey canFly(GA2ConfigSchema, Name_canFly); // 0x140f02a30 0x149d71900
	FA2ConfigKey CanForceDeath(GA2ConfigSchema, Name_player, Name_CanForceDeath); // 0x140f02a80 0x149d717c0
	FA2ConfigKey canHold(GA2ConfigSchema, Name_ballSettings, Name_canHold); // 0x140f02af0 0x149d717c8
	FA2ConfigKey canMagnetHandStopAnySurface(GA2ConfigSchema, Name_player, Name_canMagnetHandStopAnySurface); // 0x140f02b60 0x149d716e0
	FA2ConfigKey canTackleInitiator(GA2ConfigSchema, Name_player, Name_canTackleInitiator); // 0x140f02bd0 0x149d715b0
	FA2ConfigKey CanToggleDebugBoost(GA2ConfigSchema, Name_player, Name_CanToggleDebugBoost); // 0x140f02c40 0x149d717b8
	FA2ConfigKey chargeBoostStrength(GA2ConfigSchema, Name_player, Name_chargeBoostStrength); // 0x140f02cb0 0x149d71398
	FA2ConfigKey chargeBoostStunnerDuration(GA2ConfigSchema, Name_player, Name_chargeBoostStunnerDuration); // 0x140f02d20 0x149d71420
	FA2ConfigKey circuitLoungeLocked(GA2ConfigSchema, Name_gateKeeperVolumes, Name_circuitLoungeLocked); // 0x140f02d90 0x149d71a98
	FA2ConfigKey clampSpeedOnGrabbed(GA2ConfigSchema, Name_player, Name_clampSpeedOnGrabbed); // 0x140f02e00 0x149d71630
	FA2ConfigKey clientPredictedHits(GA2ConfigSchema, Name_player, Name_clientPredictedHits); // 0x140f02e70 0x149d716b0
	FA2ConfigKey combineBallPushbackStrength(GA2ConfigSchema, Name_player, Name_combineBallPushbackStrength); // 0x140f02ee0 0x149d716f0
	FA2ConfigKey complexLocked(GA2ConfigSchema, Name_gateKeeperVolumes, Name_complexLocked); // 0x140f02f50 0x149d71aa8
	FA2ConfigKey CoolFeatureString(GA2ConfigSchema, Name_featureFlags, Name_CoolFeatureString); // 0x140f02fc0 0x149d71938
	FA2ConfigKey crossSpinAngularDecayFactor(GA2ConfigSchema, Name_ballSettings, Name_crossSpinAngularDecayFactor); // 0x140f03030 0x149d71838
	FA2ConfigKey crossSpinCurveStrength(GA2ConfigSchema, Name_ballSettings, Name_crossSpinCurveStrength); // 0x140f030a0 0x149d71830
	FA2ConfigKey debugMovingActorSpeed(GA2ConfigSchema, Name_debugMovingActorSpeed); // 0x140f03110 0x149d71908
	FA2ConfigKey defaultPlayerGravity(GA2ConfigSchema, Name_player, Name_defaultPlayerGravity); // 0x140f03160 0x149d71328
	FA2ConfigKey defaultUsername(GA2ConfigSchema, Name_defaultUsername); // 0x140f031d0 0x149d718f8
	FA2ConfigKey developmentBotBehavior(GA2ConfigSchema, Name_developmentBotBehavior); // 0x140f03220 0x149d71950
	FA2ConfigKey developmentInsightsProfileURL(GA2ConfigSchema, Name_developmentInsightsProfileURL); // 0x140f03270 0x149d71948
	FA2ConfigKey disableNetworkPrioritization(GA2ConfigSchema, Name_spectator, Name_disableNetworkPrioritization); // 0x140f032c0 0x149d71a88
	FA2ConfigKey discInteractionDebug(GA2ConfigSchema, Name_player, Name_discInteractionDebug); // 0x140f03330 0x149d716a8
	FA2ConfigKey doRollbackAlwaysPushback(GA2ConfigSchema, Name_player, Name_doRollbackAlwaysPushback); // 0x140f033a0 0x149d71700
	FA2ConfigKey doRollbackCombineVel(GA2ConfigSchema, Name_player, Name_doRollbackCombineVel); // 0x140f03410 0x149d716f8
	FA2ConfigKey doRollbackPlayerPushback(GA2ConfigSchema, Name_player, Name_doRollbackPlayerPushback); // 0x140f03480 0x149d71710
	FA2ConfigKey doSpeedDecay(GA2ConfigSchema, Name_player, Name_doSpeedDecay); // 0x140f034f0 0x149d71668
	FA2ConfigKey doSpeedDecayWhileHolding(GA2ConfigSchema, Name_player, Name_doSpeedDecayWhileHolding); // 0x140f03560 0x149d71670
	FA2ConfigKey doTackleballSpeedDecay(GA2ConfigSchema, Name_player, Name_doTackleballSpeedDecay); // 0x140f035d0 0x149d71660
	FA2ConfigKey driftplexLocked(GA2ConfigSchema, Name_gateKeeperVolumes, Name_driftplexLocked); // 0x140f03640 0x149d71aa0
	FA2ConfigKey effectiveMass(GA2ConfigSchema, Name_ballSettings, Name_effectiveMass); // 0x140f036b0 0x149d71888
	FA2ConfigKey enableBallControlHandling(GA2ConfigSchema, Name_player, Name_enableBallControlHandling); // 0x140f03720 0x149d71470
	FA2ConfigKey enableBallDragAfterHit(GA2ConfigSchema, Name_player, Name_enableBallDragAfterHit); // 0x140f03790 0x149d714b0
	FA2ConfigKey enableBallDragAlwaysOn(GA2ConfigSchema, Name_player, Name_enableBallDragAlwaysOn); // 0x140f03800 0x149d714b8
	FA2ConfigKey enableBallDragSpinBounces(GA2ConfigSchema, Name_player, Name_enableBallDragSpinBounces); // 0x140f03870 0x149d714c0
	FA2ConfigKey enableBallPaddleHandling(GA2ConfigSchema, Name_player, Name_enableBallPaddleHandling); // 0x140f038e0 0x149d71480
	FA2ConfigKey enableBallPhysicsHandling(GA2ConfigSchema, Name_player, Name_enableBallPhysicsHandling); // 0x140f03950 0x149d71478
	FA2ConfigKey enableBoost(GA2ConfigSchema, Name_player, Name_enableBoost); // 0x140f039c0 0x149d713e0
	FA2ConfigKey enableBoostEconomy(GA2ConfigSchema, Name_player, Name_enableBoostEconomy); // 0x140f03a30 0x149d714e0
	FA2ConfigKey enableBrake(GA2ConfigSchema, Name_player, Name_enableBrake); // 0x140f03aa0 0x149d713e8
	FA2ConfigKey enableChargeBoost(GA2ConfigSchema, Name_player, Name_enableChargeBoost); // 0x140f03b10 0x149d71418
	FA2ConfigKey enableEasyPaddleSpeedGain(GA2ConfigSchema, Name_player, Name_enableEasyPaddleSpeedGain); // 0x140f03b80 0x149d71458
	FA2ConfigKey enableEdgeOnlyStaticGrabbing(GA2ConfigSchema, Name_player, Name_enableEdgeOnlyStaticGrabbing); // 0x140f03bf0 0x149d71400
	FA2ConfigKey enableEnemyPlayerGrab(GA2ConfigSchema, Name_player, Name_enableEnemyPlayerGrab); // 0x140f03c60 0x149d714c8
	FA2ConfigKey enableFanfareAnnex(GA2ConfigSchema, Name_stationConfig, Name_enableFanfareAnnex); // 0x140f03cd0 0x149d71a58
	FA2ConfigKey enableFanfareCLB(GA2ConfigSchema, Name_stationConfig, Name_enableFanfareCLB); // 0x140f03d40 0x149d71a50
	FA2ConfigKey enableFanfarePKR(GA2ConfigSchema, Name_stationConfig, Name_enableFanfarePKR); // 0x140f03db0 0x149d71a48
	FA2ConfigKey enableFanfareTKB(GA2ConfigSchema, Name_stationConfig, Name_enableFanfareTKB); // 0x140f03e20 0x149d71a40
	FA2ConfigKey enableGrabBoost(GA2ConfigSchema, Name_player, Name_enableGrabBoost); // 0x140f03e90 0x149d71428
	FA2ConfigKey enableHandCollision(GA2ConfigSchema, Name_player, Name_enableHandCollision); // 0x140f03f00 0x149d71568
	FA2ConfigKey enableHandPropBounce(GA2ConfigSchema, Name_player, Name_enableHandPropBounce); // 0x140f03f70 0x149d71410
	FA2ConfigKey enableHeartBall(GA2ConfigSchema, Name_player, Name_enableHeartBall); // 0x140f03fe0 0x149d71358
	FA2ConfigKey enableHockeyStop(GA2ConfigSchema, Name_player, Name_enableHockeyStop); // 0x140f04050 0x149d71438
	FA2ConfigKey enableLaserPointers(GA2ConfigSchema, Name_player, Name_enableLaserPointers); // 0x140f040c0 0x149d71570
	FA2ConfigKey enableMagnetBall(GA2ConfigSchema, Name_player, Name_enableMagnetBall); // 0x140f04130 0x149d716c0
	FA2ConfigKey enableMagnetHands(GA2ConfigSchema, Name_player, Name_enableMagnetHands); // 0x140f041a0 0x149d71468
	FA2ConfigKey enableNetFiltering(GA2ConfigSchema, Name_networkingSettings, Name_enableNetFiltering); // 0x140f04210 0x149d718f0
	FA2ConfigKey enablePalmCollisionOffset(GA2ConfigSchema, Name_player, Name_enablePalmCollisionOffset); // 0x140f04280 0x149d71448
	FA2ConfigKey enablePalmStop(GA2ConfigSchema, Name_player, Name_enablePalmStop); // 0x140f042f0 0x149d71440
	FA2ConfigKey enablePlayerRollback(GA2ConfigSchema, Name_player, Name_enablePlayerRollback); // 0x140f04360 0x149d714d0
	FA2ConfigKey enablePrototypeHandBallVisuals(GA2ConfigSchema, Name_player, Name_enablePrototypeHandBallVisuals); // 0x140f043d0 0x149d71488
	FA2ConfigKey enablePunch(GA2ConfigSchema, Name_player, Name_enablePunch); // 0x140f04440 0x149d71408
	FA2ConfigKey enableRoboRoaches(GA2ConfigSchema, Name_enableRoboRoaches); // 0x140f044b0 0x149d71a68
	FA2ConfigKey enableServerReplays(GA2ConfigSchema, Name_serverReplaySettings, Name_enableServerReplays); // 0x140f04500 0x149d718d8
	FA2ConfigKey enableStaticGrabbing(GA2ConfigSchema, Name_player, Name_enableStaticGrabbing); // 0x140f04570 0x149d713f8
	FA2ConfigKey enableThrowReleaseDampening(GA2ConfigSchema, Name_player, Name_enableThrowReleaseDampening); // 0x140f045e0 0x149d71430
	FA2ConfigKey enableThrusters(GA2ConfigSchema, Name_player, Name_enableThrusters); // 0x140f04650 0x149d713b8
	FA2ConfigKey enableThrustersCancelGravity(GA2ConfigSchema, Name_player, Name_enableThrustersCancelGravity); // 0x140f046c0 0x149d713c8
	FA2ConfigKey enableThrustersCausesDeAccel(GA2ConfigSchema, Name_player, Name_enableThrustersCausesDeAccel); // 0x140f04730 0x149d713c0
	FA2ConfigKey enableThrustersFixedVerticalAccel(GA2ConfigSchema, Name_player, Name_enableThrustersFixedVerticalAccel); // 0x140f047a0 0x149d713d8
	FA2ConfigKey enableTools(GA2ConfigSchema, Name_player, Name_enableTools); // 0x140f04810 0x149d713f0
	FA2ConfigKey EnableTouchUI(GA2ConfigSchema, Name_player, Name_EnableTouchUI); // 0x140f04880 0x149d717b0
	FA2ConfigKey enableUpDirThrustersCancelGravity(GA2ConfigSchema, Name_player, Name_enableUpDirThrustersCancelGravity); // 0x140f048f0 0x149d713d0
	FA2ConfigKey enabled(GA2ConfigSchema, Name_instantReplaySettings, Name_enabled); // 0x140f04960 0x149d718c8
	FA2ConfigKey fireworksOn(GA2ConfigSchema, Name_visualEffects, Name_fireworksOn); // 0x140f049d0 0x149d71a90
	FA2ConfigKey frictionAffectsBounceDirection(GA2ConfigSchema, Name_ballSettings, Name_frictionAffectsBounceDirection); // 0x140f04a40 0x149d71818
	FA2ConfigKey frictionBounceScale(GA2ConfigSchema, Name_ballSettings, Name_frictionBounceScale); // 0x140f04ab0 0x149d71820
	FA2ConfigKey FrictionClimbFrictionStrength(GA2ConfigSchema, Name_player, Name_FrictionClimbFrictionStrength); // 0x140f04b20 0x149d71790
	FA2ConfigKey FrictionClimbGripFrictionStrength(GA2ConfigSchema, Name_player, Name_FrictionClimbGripFrictionStrength); // 0x140f04b90 0x149d71798
	FA2ConfigKey grabIncreasesFriction(GA2ConfigSchema, Name_player, Name_grabIncreasesFriction); // 0x140f04c00 0x149d71460
	FA2ConfigKey gravityScale(GA2ConfigSchema, Name_ballSettings, Name_gravityScale); // 0x140f04c70 0x149d717f0
	FA2ConfigKey halfcourtMode1(GA2ConfigSchema, Name_halfcourtMode1); // 0x140f04ce0 0x149d71928
	FA2ConfigKey halfcourtMode2(GA2ConfigSchema, Name_halfcourtMode2); // 0x140f04d30 0x149d71930
	FA2ConfigKey handsNoSlideImpactAngle(GA2ConfigSchema, Name_player, Name_handsNoSlideImpactAngle); // 0x140f04d80 0x149d71540
	FA2ConfigKey headBounceFriction(GA2ConfigSchema, Name_player, Name_headBounceFriction); // 0x140f04df0 0x149d71518
	FA2ConfigKey headBounceRestitution(GA2ConfigSchema, Name_player, Name_headBounceRestitution); // 0x140f04e60 0x149d71510
	FA2ConfigKey hideBallDuringMagnetHand(GA2ConfigSchema, Name_player, Name_hideBallDuringMagnetHand); // 0x140f04ed0 0x149d714a8
	FA2ConfigKey hideBallOnGripButton(GA2ConfigSchema, Name_player, Name_hideBallOnGripButton); // 0x140f04f40 0x149d714a0
	FA2ConfigKey hideBallWhenHoldingObject(GA2ConfigSchema, Name_player, Name_hideBallWhenHoldingObject); // 0x140f04fb0 0x149d71490
	FA2ConfigKey hideBallWhenNotColliding(GA2ConfigSchema, Name_player, Name_hideBallWhenNotColliding); // 0x140f05020 0x149d71498
	FA2ConfigKey highQuality(GA2ConfigSchema, Name_instantReplaySettings, Name_highQuality); // 0x140f05090 0x149d718d0
	FA2ConfigKey highSpeedBrakeStrength(GA2ConfigSchema, Name_player, Name_highSpeedBrakeStrength); // 0x140f05100 0x149d71338
	FA2ConfigKey holdingPushOffMultiplier(GA2ConfigSchema, Name_player, Name_holdingPushOffMultiplier); // 0x140f05170 0x149d71748
	FA2ConfigKey homeMaxVerifiedTickets(GA2ConfigSchema, Name_ticketSettings, Name_homeMaxVerifiedTickets); // 0x140f051e0 0x149d718a8
	FA2ConfigKey initialPushOffMaxSpeedDelta(GA2ConfigSchema, Name_player, Name_initialPushOffMaxSpeedDelta); // 0x140f05250 0x149d71528
	FA2ConfigKey kineticFriction(GA2ConfigSchema, Name_ballSettings, Name_kineticFriction); // 0x140f052c0 0x149d71860
	FA2ConfigKey kingsCourtTeamLogosUrl(GA2ConfigSchema, Name_stationConfig, Name_kingsCourtTeamLogosUrl); // 0x140f05330 0x149d71a30
	FA2ConfigKey leechAlsoTackles(GA2ConfigSchema, Name_player, Name_leechAlsoTackles); // 0x140f053a0 0x149d715b8
	FA2ConfigKey magnetBallDotOffset(GA2ConfigSchema, Name_player, Name_magnetBallDotOffset); // 0x140f05410 0x149d716d8
	FA2ConfigKey magnetBallStrength(GA2ConfigSchema, Name_player, Name_magnetBallStrength); // 0x140f05480 0x149d716d0
	FA2ConfigKey magnetBallUsesGrip(GA2ConfigSchema, Name_player, Name_magnetBallUsesGrip); // 0x140f054f0 0x149d716c8
	FA2ConfigKey magnusEffectFactor(GA2ConfigSchema, Name_ballSettings, Name_magnusEffectFactor); // 0x140f05560 0x149d71898
	FA2ConfigKey manualResetTrigger(GA2ConfigSchema, Name_manualResetTrigger); // 0x140f055d0 0x149d71940
	FA2ConfigKey massDistribution(GA2ConfigSchema, Name_ballSettings, Name_massDistribution); // 0x140f05620 0x149d71848
	FA2ConfigKey maxBigBoosterSpeed(GA2ConfigSchema, Name_player, Name_maxBigBoosterSpeed); // 0x140f05690 0x149d713a0
	FA2ConfigKey maxDurationSeconds(GA2ConfigSchema, Name_serverReplaySettings, Name_maxDurationSeconds); // 0x140f05700 0x149d718e0
	FA2ConfigKey maxPlayers(GA2ConfigSchema, Name_maxPlayers); // 0x140f05770 0x149d71958
	FA2ConfigKey maxSizeMb(GA2ConfigSchema, Name_serverReplaySettings, Name_maxSizeMb); // 0x140f057c0 0x149d718e8
	FA2ConfigKey maxSpeed(GA2ConfigSchema, Name_ballSettings, Name_maxSpeed); // 0x140f05830 0x149d717e8
	FA2ConfigKey maxThrusterSpeed(GA2ConfigSchema, Name_player, Name_maxThrusterSpeed); // 0x140f058a0 0x149d713a8
	FA2ConfigKey minVelForSlide(GA2ConfigSchema, Name_player, Name_minVelForSlide); // 0x140f05910 0x149d71548
	FA2ConfigKey notablePlayerDistance(GA2ConfigSchema, Name_instantReplaySettings, Name_notablePlayerDistance); // 0x140f05980 0x149d718b8
	FA2ConfigKey officeLocked(GA2ConfigSchema, Name_gateKeeperVolumes, Name_officeLocked); // 0x140f059f0 0x149d71ab0
	FA2ConfigKey outOfBoundsMode(GA2ConfigSchema, Name_outOfBoundsSettings, Name_outOfBoundsMode); // 0x140f05a60 0x149d71a60
	FA2ConfigKey overriddenSpawnLocationX(GA2ConfigSchema, Name_spawnPointSettings, Name_overriddenSpawnLocationX); // 0x140f05ad0 0x149d71ac0
	FA2ConfigKey overriddenSpawnLocationY(GA2ConfigSchema, Name_spawnPointSettings, Name_overriddenSpawnLocationY); // 0x140f05b40 0x149d71ac8
	FA2ConfigKey overriddenSpawnLocationZ(GA2ConfigSchema, Name_spawnPointSettings, Name_overriddenSpawnLocationZ); // 0x140f05bb0 0x149d71ad0
	FA2ConfigKey overriddenSpawnRotationPitch(GA2ConfigSchema, Name_spawnPointSettings, Name_overriddenSpawnRotationPitch); // 0x140f05c20 0x149d71ad8
	FA2ConfigKey overriddenSpawnRotationRoll(GA2ConfigSchema, Name_spawnPointSettings, Name_overriddenSpawnRotationRoll); // 0x140f05c90 0x149d71ae8
	FA2ConfigKey overriddenSpawnRotationYaw(GA2ConfigSchema, Name_spawnPointSettings, Name_overriddenSpawnRotationYaw); // 0x140f05d00 0x149d71ae0
	FA2ConfigKey overrideSpawnPoint(GA2ConfigSchema, Name_spawnPointSettings, Name_overrideSpawnPoint); // 0x140f05d70 0x149d71ab8
	FA2ConfigKey palmStopActivatesOnPaddle(GA2ConfigSchema, Name_player, Name_palmStopActivatesOnPaddle); // 0x140f05de0 0x149d71450
	FA2ConfigKey playOnGoal(GA2ConfigSchema, Name_instantReplaySettings, Name_playOnGoal); // 0x140f05e50 0x149d718c0
	FA2ConfigKey practiceMode(GA2ConfigSchema, Name_practiceMode); // 0x140f05ec0 0x149d71910
	FA2ConfigKey pushOffAlwaysAdds(GA2ConfigSchema, Name_player, Name_pushOffAlwaysAdds); // 0x140f05f10 0x149d71348
	FA2ConfigKey pushOffClampDeltaMulti(GA2ConfigSchema, Name_ballSettings, Name_pushOffClampDeltaMulti); // 0x140f05f80 0x149d71800
	FA2ConfigKey pushOffMomentumBounce(GA2ConfigSchema, Name_player, Name_pushOffMomentumBounce); // 0x140f05ff0 0x149d71538
	FA2ConfigKey pushOffMomentumGainCooldown(GA2ConfigSchema, Name_player, Name_pushOffMomentumGainCooldown); // 0x140f06060 0x149d71530
	FA2ConfigKey pushOffMomentumProjects(GA2ConfigSchema, Name_player, Name_pushOffMomentumProjects); // 0x140f060d0 0x149d71350
	FA2ConfigKey pushOffRechargeBoostRate(GA2ConfigSchema, Name_player, Name_pushOffRechargeBoostRate); // 0x140f06140 0x149d71658
	FA2ConfigKey pushOffRechargesBoost(GA2ConfigSchema, Name_player, Name_pushOffRechargesBoost); // 0x140f061b0 0x149d71648
	FA2ConfigKey pushOffSpeedKey1(GA2ConfigSchema, Name_player, Name_pushOffSpeedKey1); // 0x140f06220 0x149d71750
	FA2ConfigKey pushOffSpeedKey2(GA2ConfigSchema, Name_player, Name_pushOffSpeedKey2); // 0x140f06290 0x149d71758
	FA2ConfigKey pushOffSpeedKey3(GA2ConfigSchema, Name_player, Name_pushOffSpeedKey3); // 0x140f06300 0x149d71760
	FA2ConfigKey pushOffSpeedKey4(GA2ConfigSchema, Name_player, Name_pushOffSpeedKey4); // 0x140f06370 0x149d71768
	FA2ConfigKey pushOffSpeedValue1(GA2ConfigSchema, Name_player, Name_pushOffSpeedValue1); // 0x140f063e0 0x149d71770
	FA2ConfigKey pushOffSpeedValue2(GA2ConfigSchema, Name_player, Name_pushOffSpeedValue2); // 0x140f06450 0x149d71778
	FA2ConfigKey pushOffSpeedValue3(GA2ConfigSchema, Name_player, Name_pushOffSpeedValue3); // 0x140f064c0 0x149d71780
	FA2ConfigKey pushOffSpeedValue4(GA2ConfigSchema, Name_player, Name_pushOffSpeedValue4); // 0x140f06530 0x149d71788
	FA2ConfigKey pushOffWindowInSecs(GA2ConfigSchema, Name_player, Name_pushOffWindowInSecs); // 0x140f065a0 0x149d71520
	FA2ConfigKey restitution(GA2ConfigSchema, Name_ballSettings, Name_restitution); // 0x140f06610 0x149d717f8
	FA2ConfigKey rollbackAlwaysPushbackPct(GA2ConfigSchema, Name_player, Name_rollbackAlwaysPushbackPct); // 0x140f06680 0x149d71708
	FA2ConfigKey rollbackClientRecord(GA2ConfigSchema, Name_player, Name_rollbackClientRecord); // 0x140f066f0 0x149d71740
	FA2ConfigKey rollbackClientVerification(GA2ConfigSchema, Name_player, Name_rollbackClientVerification); // 0x140f06760 0x149d71738
	FA2ConfigKey rollbackInputOffset(GA2ConfigSchema, Name_player, Name_rollbackInputOffset); // 0x140f067d0 0x149d716e8
	FA2ConfigKey rollbackPlayerPushbackPct(GA2ConfigSchema, Name_player, Name_rollbackPlayerPushbackPct); // 0x140f06840 0x149d71718
	FA2ConfigKey rollbackPushbackBallSlowdown(GA2ConfigSchema, Name_player, Name_rollbackPushbackBallSlowdown); // 0x140f068b0 0x149d71720
	FA2ConfigKey rollbackPushbackClamp(GA2ConfigSchema, Name_player, Name_rollbackPushbackClamp); // 0x140f06920 0x149d71728
	FA2ConfigKey rollbackPushbackDisableContactTime(GA2ConfigSchema, Name_player, Name_rollbackPushbackDisableContactTime); // 0x140f06990 0x149d71730
	FA2ConfigKey rollingBounceSpeedThreshold(GA2ConfigSchema, Name_ballSettings, Name_rollingBounceSpeedThreshold); // 0x140f06a00 0x149d71810
	FA2ConfigKey rollingFriction(GA2ConfigSchema, Name_ballSettings, Name_rollingFriction); // 0x140f06a70 0x149d71858
	FA2ConfigKey rollingGravityMultiplier(GA2ConfigSchema, Name_ballSettings, Name_rollingGravityMultiplier); // 0x140f06ae0 0x149d71880
	FA2ConfigKey RookieStationLoaded(GA2ConfigSchema, Name_stationConfig, Name_RookieStationLoaded); // 0x140f06b50 0x149d71a38
	FA2ConfigKey scaleRendererWhenClose(GA2ConfigSchema, Name_spectator, Name_scaleRendererWhenClose); // 0x140f06bc0 0x149d71a78
	FA2ConfigKey scaleRendererWhenCloseDistance(GA2ConfigSchema, Name_spectator, Name_scaleRendererWhenCloseDistance); // 0x140f06c30 0x149d71a80
	FA2ConfigKey shouldClampSpeedOnGrabbed(GA2ConfigSchema, Name_player, Name_shouldClampSpeedOnGrabbed); // 0x140f06ca0 0x149d71628
	FA2ConfigKey showMesh(GA2ConfigSchema, Name_player, Name_showMesh); // 0x140f06d10 0x149d71578
	FA2ConfigKey SignArenaPrime(GA2ConfigSchema, Name_stationConfig, Name_SignArenaPrime); // 0x140f06d80 0x149d71a08
	FA2ConfigKey SignComplexBasement(GA2ConfigSchema, Name_stationConfig, Name_SignComplexBasement); // 0x140f06df0 0x149d71a00
	FA2ConfigKey SignComplexEast(GA2ConfigSchema, Name_stationConfig, Name_SignComplexEast); // 0x140f06e60 0x149d719f8
	FA2ConfigKey SignComplexWest(GA2ConfigSchema, Name_stationConfig, Name_SignComplexWest); // 0x140f06ed0 0x149d719f0
	FA2ConfigKey SignPlazaEast(GA2ConfigSchema, Name_stationConfig, Name_SignPlazaEast); // 0x140f06f40 0x149d719e8
	FA2ConfigKey SignPlazaFront(GA2ConfigSchema, Name_stationConfig, Name_SignPlazaFront); // 0x140f06fb0 0x149d719d8
	FA2ConfigKey SignPlazaWest(GA2ConfigSchema, Name_stationConfig, Name_SignPlazaWest); // 0x140f07020 0x149d719e0
	FA2ConfigKey slideOnlyChecksImpactAngle(GA2ConfigSchema, Name_player, Name_slideOnlyChecksImpactAngle); // 0x140f07090 0x149d71590
	FA2ConfigKey slidingFrictionStrength(GA2ConfigSchema, Name_player, Name_slidingFrictionStrength); // 0x140f07100 0x149d71560
	FA2ConfigKey slidingNormalForceMax(GA2ConfigSchema, Name_player, Name_slidingNormalForceMax); // 0x140f07170 0x149d71558
	FA2ConfigKey slidingNormalForceMin(GA2ConfigSchema, Name_player, Name_slidingNormalForceMin); // 0x140f071e0 0x149d71550
	FA2ConfigKey slidingPreventsDecay(GA2ConfigSchema, Name_player, Name_slidingPreventsDecay); // 0x140f07250 0x149d71678
	FA2ConfigKey slidingRechargeBoostRate(GA2ConfigSchema, Name_player, Name_slidingRechargeBoostRate); // 0x140f072c0 0x149d71650
	FA2ConfigKey slidingRechargesBoost(GA2ConfigSchema, Name_player, Name_slidingRechargesBoost); // 0x140f07330 0x149d71640
	FA2ConfigKey smallThrusterBeginSpeedFalloff(GA2ConfigSchema, Name_player, Name_smallThrusterBeginSpeedFalloff); // 0x140f073a0 0x149d71380
	FA2ConfigKey smallThrusterBeginStrength(GA2ConfigSchema, Name_player, Name_smallThrusterBeginStrength); // 0x140f07410 0x149d71370
	FA2ConfigKey smallThrusterDeAccelAngleStart(GA2ConfigSchema, Name_player, Name_smallThrusterDeAccelAngleStart); // 0x140f07480 0x149d71360
	FA2ConfigKey smallThrusterDeAccelMaxStrength(GA2ConfigSchema, Name_player, Name_smallThrusterDeAccelMaxStrength); // 0x140f074f0 0x149d71368
	FA2ConfigKey smallThrusterEndSpeedFalloff(GA2ConfigSchema, Name_player, Name_smallThrusterEndSpeedFalloff); // 0x140f07560 0x149d71388
	FA2ConfigKey smallThrusterEndStrength(GA2ConfigSchema, Name_player, Name_smallThrusterEndStrength); // 0x140f075d0 0x149d71378
	FA2ConfigKey speedDecayEnd(GA2ConfigSchema, Name_player, Name_speedDecayEnd); // 0x140f07640 0x149d71690
	FA2ConfigKey speedDecayEndRate(GA2ConfigSchema, Name_player, Name_speedDecayEndRate); // 0x140f076b0 0x149d716a0
	FA2ConfigKey speedDecayStart(GA2ConfigSchema, Name_player, Name_speedDecayStart); // 0x140f07720 0x149d71688
	FA2ConfigKey speedDecayStartRate(GA2ConfigSchema, Name_player, Name_speedDecayStartRate); // 0x140f07790 0x149d71698
	FA2ConfigKey speedLimitWhileHolding(GA2ConfigSchema, Name_ballSettings, Name_speedLimitWhileHolding); // 0x140f07800 0x149d717d0
	FA2ConfigKey speedLines(GA2ConfigSchema, Name_player, Name_speedLines); // 0x140f07870 0x149d71638
	FA2ConfigKey spinBounceFrictionScale(GA2ConfigSchema, Name_ballSettings, Name_spinBounceFrictionScale); // 0x140f078e0 0x149d71828
	FA2ConfigKey staticFriction(GA2ConfigSchema, Name_ballSettings, Name_staticFriction); // 0x140f07950 0x149d71868
	FA2ConfigKey StationAnnouncement(GA2ConfigSchema, Name_stationConfig, Name_StationAnnouncement); // 0x140f079c0 0x149d71960
	FA2ConfigKey statusBoardTKBBack1Url(GA2ConfigSchema, Name_stationConfig, Name_statusBoardTKBBack1Url); // 0x140f07a30 0x149d71a20
	FA2ConfigKey statusBoardTKBBack2Url(GA2ConfigSchema, Name_stationConfig, Name_statusBoardTKBBack2Url); // 0x140f07aa0 0x149d71a28
	FA2ConfigKey statusBoardTKBMainUrl(GA2ConfigSchema, Name_stationConfig, Name_statusBoardTKBMainUrl); // 0x140f07b10 0x149d71a10
	FA2ConfigKey statusBoardTKBSidesUrl(GA2ConfigSchema, Name_stationConfig, Name_statusBoardTKBSidesUrl); // 0x140f07b80 0x149d71a18
	FA2ConfigKey StrongFrictionClimbImpactSurfaceAngleThreshold(GA2ConfigSchema, Name_player, Name_StrongFrictionClimbImpactSurfaceAngleThreshold); // 0x140f07bf0 0x149d717a0
	FA2ConfigKey stunOnTackle(GA2ConfigSchema, Name_player, Name_stunOnTackle); // 0x140f07c60 0x149d71598
	FA2ConfigKey stunSelfOnTackle(GA2ConfigSchema, Name_player, Name_stunSelfOnTackle); // 0x140f07cd0 0x149d715a0
	FA2ConfigKey tackleAnchorTackleSpeed(GA2ConfigSchema, Name_player, Name_tackleAnchorTackleSpeed); // 0x140f07d40 0x149d71620
	FA2ConfigKey tackleBehindLeechAngle(GA2ConfigSchema, Name_player, Name_tackleBehindLeechAngle); // 0x140f07db0 0x149d715d0
	FA2ConfigKey tackleDisableBallCollisionMaxSpeedThreshold(GA2ConfigSchema, Name_player, Name_tackleDisableBallCollisionMaxSpeedThreshold); // 0x140f07e20 0x149d71608
	FA2ConfigKey tackleDisableBallCollisionMaxTime(GA2ConfigSchema, Name_player, Name_tackleDisableBallCollisionMaxTime); // 0x140f07e90 0x149d715f8
	FA2ConfigKey tackleDisableBallCollisionMinSpeedThreshold(GA2ConfigSchema, Name_player, Name_tackleDisableBallCollisionMinSpeedThreshold); // 0x140f07f00 0x149d71600
	FA2ConfigKey tackleDisableBallCollisionMinTime(GA2ConfigSchema, Name_player, Name_tackleDisableBallCollisionMinTime); // 0x140f07f70 0x149d715f0
	FA2ConfigKey tackleDisableBallCollisionTacklerMinSpeedThreshold(GA2ConfigSchema, Name_player, Name_tackleDisableBallCollisionTacklerMinSpeedThreshold); // 0x140f07fe0 0x149d71618
	FA2ConfigKey tackleDisableBallCollisionTimeThreshold(GA2ConfigSchema, Name_player, Name_tackleDisableBallCollisionTimeThreshold); // 0x140f08050 0x149d71610
	FA2ConfigKey tackleDisableGrabTime(GA2ConfigSchema, Name_player, Name_tackleDisableGrabTime); // 0x140f080c0 0x149d715e8
	FA2ConfigKey tackleEnemyTeamOnly(GA2ConfigSchema, Name_player, Name_tackleEnemyTeamOnly); // 0x140f08130 0x149d715a8
	FA2ConfigKey tackleMinDropSpeed(GA2ConfigSchema, Name_player, Name_tackleMinDropSpeed); // 0x140f081a0 0x149d715e0
	FA2ConfigKey tackleMinLeechSpeed(GA2ConfigSchema, Name_player, Name_tackleMinLeechSpeed); // 0x140f08210 0x149d715d8
	FA2ConfigKey tackleMinSpeed(GA2ConfigSchema, Name_player, Name_tackleMinSpeed); // 0x140f08280 0x149d715c8
	FA2ConfigKey thrusterBeginStrengthWhileHolding(GA2ConfigSchema, Name_ballSettings, Name_thrusterBeginStrengthWhileHolding); // 0x140f082f0 0x149d717e0
	FA2ConfigKey timeToStartDecay(GA2ConfigSchema, Name_player, Name_timeToStartDecay); // 0x140f08360 0x149d71680
	FA2ConfigKey transferMomentumOnGrab(GA2ConfigSchema, Name_player, Name_transferMomentumOnGrab); // 0x140f083d0 0x149d71588
	FA2ConfigKey transferMomentumStrength(GA2ConfigSchema, Name_player, Name_transferMomentumStrength); // 0x140f08440 0x149d715c0
	FA2ConfigKey useComplexMesh(GA2ConfigSchema, Name_player, Name_useComplexMesh); // 0x140f084b0 0x149d71580
	FA2ConfigKey useSurfacePhysicsMaterials(GA2ConfigSchema, Name_ballSettings, Name_useSurfacePhysicsMaterials); // 0x140f08520 0x149d71850
	FA2ConfigKey visualizePriorityProps(GA2ConfigSchema, Name_gameStateSettings, Name_visualizePriorityProps); // 0x140f08590 0x149d718a0
	FA2ConfigKey WeakFrictionClimbImpactSurfaceAngleThreshold(GA2ConfigSchema, Name_player, Name_WeakFrictionClimbImpactSurfaceAngleThreshold); // 0x140f08600 0x149d717a8
}

