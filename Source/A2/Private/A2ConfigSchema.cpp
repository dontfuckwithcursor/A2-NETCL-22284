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

void FA2ConfigSchemaGroup::Layout()
{
	int32 Cursor = Offset;
	if (Children.Num() != 0)
	{
		for (FA2ConfigSchemaNode* Child : Children)
		{
			Child->Offset = Cursor;
			Child->Layout();
			Cursor = Child->End;
		}
		End = Cursor;
		Size = Cursor - Offset;
	}
	else
	{
		End = Cursor;
		Size = 0;
	}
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

FA2ConfigKey::FA2ConfigKey(const FA2ConfigSchemaGroup* Root, FName Key)
	: Offset(Root->GetChild(Key)->Offset)
{
}

FA2ConfigKey::FA2ConfigKey(const FA2ConfigSchemaGroup* Root, FName Group, FName Key)
	: Offset(static_cast<const FA2ConfigSchemaGroup*>(Root->ChildMap.FindChecked(Group))->GetChild(Key)->Offset)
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
	const FName Name_RookieStationLoaded("RookieStationLoaded"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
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
	const FName Name_transferMomentumStrength("transferMomentumStrength"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_tackleMinSpeed("tackleMinSpeed"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_tackleMinDropSpeed("tackleMinDropSpeed"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_tackleDisableGrabTime("tackleDisableGrabTime"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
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
	const FName Name_halfcourtMode1("halfcourtMode1"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_halfcourtMode2("halfcourtMode2"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_featureFlags("featureFlags"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_CoolFeatureString("CoolFeatureString"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_manualResetTrigger("manualResetTrigger"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_developmentInsightsProfileURL("developmentInsightsProfileURL"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_developmentBotBehavior("developmentBotBehavior"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_stationConfig("stationConfig"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_StationAnnouncement("StationAnnouncement"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_BoardTextureUrl1("BoardTextureUrl1"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_BoardTextureUrl2("BoardTextureUrl2"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_BoardTextureUrl3("BoardTextureUrl3"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_BoardTextureUrl4("BoardTextureUrl4"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_BoardTextureUrl5("BoardTextureUrl5"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_BoardTextureUrl6("BoardTextureUrl6"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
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
	const FName Name_outOfBoundsSettings("outOfBoundsSettings"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_outOfBoundsMode("outOfBoundsMode"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_enableRoboRoaches("enableRoboRoaches"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_allowSpectatorVoip("allowSpectatorVoip"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_spectator("spectator"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_scaleRendererWhenClose("scaleRendererWhenClose"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_scaleRendererWhenCloseDistance("scaleRendererWhenCloseDistance"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_disableNetworkPrioritization("disableNetworkPrioritization"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_spawnPointSettings("spawnPointSettings"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_overrideSpawnPoint("overrideSpawnPoint"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_overriddenSpawnLocationX("overriddenSpawnLocationX"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_overriddenSpawnLocationY("overriddenSpawnLocationY"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_overriddenSpawnLocationZ("overriddenSpawnLocationZ"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_overriddenSpawnRotationPitch("overriddenSpawnRotationPitch"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_overriddenSpawnRotationYaw("overriddenSpawnRotationYaw"); // ANSI, FNAME_Add (FName ctor 0x141149d20)
	const FName Name_overriddenSpawnRotationRoll("overriddenSpawnRotationRoll"); // ANSI, FNAME_Add (FName ctor 0x141149d20)

	// 0x140ef6590[22284]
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
					new FA2ConfigSchemaBool(Name_RookieStationLoaded, true),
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
					new FA2ConfigSchemaFloat(Name_boostPowerFactor, 1.0f),
					new FA2ConfigSchemaBool(Name_enableBoostEconomy, true),
					new FA2ConfigSchemaFloat(Name_boostRechargeRate, 0.0f),
					new FA2ConfigSchemaFloat(Name_boostRechargeDelay, 1.0f),
					new FA2ConfigSchemaFloat(Name_boostImpulseCooldown, 0.0f),
					new FA2ConfigSchemaFloat(Name_boostImpulseCost, 0.25f),
					new FA2ConfigSchemaFloat(Name_boostForceCostRate, 0.5f),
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
					new FA2ConfigSchemaBool(Name_canTackleInitiator, false),
					new FA2ConfigSchemaFloat(Name_transferMomentumStrength, 1.0f),
					new FA2ConfigSchemaFloat(Name_tackleMinSpeed, 200.0f),
					new FA2ConfigSchemaFloat(Name_tackleMinDropSpeed, 400.0f),
					new FA2ConfigSchemaFloat(Name_tackleDisableGrabTime, 0.25f),
					new FA2ConfigSchemaFloat(Name_tackleAnchorTackleSpeed, 200.0f),
					new FA2ConfigSchemaBool(Name_shouldClampSpeedOnGrabbed, true),
					new FA2ConfigSchemaFloat(Name_clampSpeedOnGrabbed, 1200.0f),
					new FA2ConfigSchemaBool(Name_speedLines, true),
					new FA2ConfigSchemaBool(Name_slidingRechargesBoost, false),
					new FA2ConfigSchemaBool(Name_pushOffRechargesBoost, false),
					new FA2ConfigSchemaFloat(Name_slidingRechargeBoostRate, 0.002f),
					new FA2ConfigSchemaFloat(Name_pushOffRechargeBoostRate, 0.05f),
					new FA2ConfigSchemaBool(Name_doTackleballSpeedDecay, false),
					new FA2ConfigSchemaBool(Name_doSpeedDecay, false),
					new FA2ConfigSchemaBool(Name_slidingPreventsDecay, false),
					new FA2ConfigSchemaFloat(Name_timeToStartDecay, 0.0f),
					new FA2ConfigSchemaFloat(Name_speedDecayStart, 400.0f),
					new FA2ConfigSchemaFloat(Name_speedDecayEnd, 800.0f),
					new FA2ConfigSchemaFloat(Name_speedDecayStartRate, 300.0f),
					new FA2ConfigSchemaFloat(Name_speedDecayEndRate, 300.0f),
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
					new FA2ConfigSchemaFloat(Name_rollbackAlwaysPushbackPct, 0.1f),
					new FA2ConfigSchemaBool(Name_doRollbackPlayerPushback, true),
					new FA2ConfigSchemaFloat(Name_rollbackPlayerPushbackPct, 0.15f),
					new FA2ConfigSchemaFloat(Name_rollbackPushbackBallSlowdown, 0.1f),
					new FA2ConfigSchemaFloat(Name_rollbackPushbackClamp, 300.0f),
					new FA2ConfigSchemaFloat(Name_rollbackPushbackDisableContactTime, 0.1f),
					new FA2ConfigSchemaBool(Name_rollbackClientVerification, true),
					new FA2ConfigSchemaBool(Name_rollbackClientRecord, false),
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
					new FA2ConfigSchemaBool(Name_EnableTouchUI, true)
				}),
				new FA2ConfigSchemaGroup(Name_ballSettings, {
					new FA2ConfigSchemaBool(Name_canHold, true),
					new FA2ConfigSchemaFloat(Name_speedLimitWhileHolding, 650.0f),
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
				new FA2ConfigSchemaBool(Name_halfcourtMode1, false),
				new FA2ConfigSchemaBool(Name_halfcourtMode2, false),
				new FA2ConfigSchemaGroup(Name_featureFlags, {
					new FA2ConfigSchemaString(Name_CoolFeatureString, FString("This value is even cooler, seriously"))
				}),
				new FA2ConfigSchemaFloat(Name_manualResetTrigger, 0.0f),
				new FA2ConfigSchemaString(Name_developmentInsightsProfileURL, FString("")),
				new FA2ConfigSchemaString(Name_developmentBotBehavior, FString("")),
				new FA2ConfigSchemaGroup(Name_stationConfig, {
					new FA2ConfigSchemaString(Name_StationAnnouncement, FString("Welcome to Halcyon Ring")),
					new FA2ConfigSchemaString(Name_BoardTextureUrl1, FString("")),
					new FA2ConfigSchemaString(Name_BoardTextureUrl2, FString("")),
					new FA2ConfigSchemaString(Name_BoardTextureUrl3, FString("")),
					new FA2ConfigSchemaString(Name_BoardTextureUrl4, FString("")),
					new FA2ConfigSchemaString(Name_BoardTextureUrl5, FString("")),
					new FA2ConfigSchemaString(Name_BoardTextureUrl6, FString("")),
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
					new FA2ConfigSchemaString(Name_kingsCourtTeamLogosUrl, FString(""))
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
		Root->Layout();
		return Root;
	}
}

FA2ConfigSchemaGroup* GA2ConfigSchema = BuildA2ConfigSchema();

// 0x140ef64e0[22284] (destroyed at exit)
FA2ConfigValueBlock GA2ConfigDefaultValues(GA2ConfigSchema);

namespace A2ConfigKeys
{
	FA2ConfigKey allowSpectatorVoip(GA2ConfigSchema, Name_allowSpectatorVoip); // 0x140efcc80[22284] 0x149c55048[22284]
	FA2ConfigKey angularDamping(GA2ConfigSchema, Name_ballSettings, Name_angularDamping); // 0x140efccb0[22284] 0x149c54f88[22284]
	FA2ConfigKey angularDampingWhenStopped(GA2ConfigSchema, Name_ballSettings, Name_angularDampingWhenStopped); // 0x140efcce0[22284] 0x149c54f8c[22284]
	FA2ConfigKey applyMagnusEffect(GA2ConfigSchema, Name_ballSettings, Name_applyMagnusEffect); // 0x140efcd10[22284] 0x149c54f98[22284]
	FA2ConfigKey awayMaxVerifiedTickets(GA2ConfigSchema, Name_ticketSettings, Name_awayMaxVerifiedTickets); // 0x140efcd40[22284] 0x149c54fa8[22284]
	FA2ConfigKey ballHolderTerminalVelocity(GA2ConfigSchema, Name_ballSettings, Name_ballHolderTerminalVelocity); // 0x140efcd70[22284] 0x149c54f54[22284]
	FA2ConfigKey bigBoosterOnHand(GA2ConfigSchema, Name_player, Name_bigBoosterOnHand); // 0x140efcda0[22284] 0x149c54d60[22284]
	FA2ConfigKey bigBoosterStrength(GA2ConfigSchema, Name_player, Name_bigBoosterStrength); // 0x140efcdd0[22284] 0x149c54d4c[22284]
	FA2ConfigKey bigChinDistance(GA2ConfigSchema, Name_player, Name_bigChinDistance); // 0x140efce00[22284] 0x149c54eb8[22284]
	FA2ConfigKey BoardTextureUrl1(GA2ConfigSchema, Name_stationConfig, Name_BoardTextureUrl1); // 0x140efce30[22284] 0x149c54ff8[22284]
	FA2ConfigKey BoardTextureUrl2(GA2ConfigSchema, Name_stationConfig, Name_BoardTextureUrl2); // 0x140efce60[22284] 0x149c54ffc[22284]
	FA2ConfigKey BoardTextureUrl3(GA2ConfigSchema, Name_stationConfig, Name_BoardTextureUrl3); // 0x140efce90[22284] 0x149c55000[22284]
	FA2ConfigKey BoardTextureUrl4(GA2ConfigSchema, Name_stationConfig, Name_BoardTextureUrl4); // 0x140efcec0[22284] 0x149c55004[22284]
	FA2ConfigKey BoardTextureUrl5(GA2ConfigSchema, Name_stationConfig, Name_BoardTextureUrl5); // 0x140efcef0[22284] 0x149c55008[22284]
	FA2ConfigKey BoardTextureUrl6(GA2ConfigSchema, Name_stationConfig, Name_BoardTextureUrl6); // 0x140efcf20[22284] 0x149c5500c[22284]
	FA2ConfigKey boostForceCostRate(GA2ConfigSchema, Name_player, Name_boostForceCostRate); // 0x140efcf50[22284] 0x149c54e08[22284]
	FA2ConfigKey boostImpulseCooldown(GA2ConfigSchema, Name_player, Name_boostImpulseCooldown); // 0x140efcf80[22284] 0x149c54e00[22284]
	FA2ConfigKey boostImpulseCost(GA2ConfigSchema, Name_player, Name_boostImpulseCost); // 0x140efcfb0[22284] 0x149c54e04[22284]
	FA2ConfigKey boostPowerFactor(GA2ConfigSchema, Name_player, Name_boostPowerFactor); // 0x140efcfe0[22284] 0x149c54df0[22284]
	FA2ConfigKey boostRechargeDelay(GA2ConfigSchema, Name_player, Name_boostRechargeDelay); // 0x140efd010[22284] 0x149c54dfc[22284]
	FA2ConfigKey boostRechargeRate(GA2ConfigSchema, Name_player, Name_boostRechargeRate); // 0x140efd040[22284] 0x149c54df8[22284]
	FA2ConfigKey bounceMode(GA2ConfigSchema, Name_ballSettings, Name_bounceMode); // 0x140efd070[22284] 0x149c54f70[22284]
	FA2ConfigKey brakeHighSpeedThreshold(GA2ConfigSchema, Name_player, Name_brakeHighSpeedThreshold); // 0x140efd0a0[22284] 0x149c54d24[22284]
	FA2ConfigKey brakeStrength(GA2ConfigSchema, Name_player, Name_brakeStrength); // 0x140efd0d0[22284] 0x149c54d1c[22284]
	FA2ConfigKey brakeStrengthWhileHolding(GA2ConfigSchema, Name_ballSettings, Name_brakeStrengthWhileHolding); // 0x140efd100[22284] 0x149c54f3c[22284]
	FA2ConfigKey canFly(GA2ConfigSchema, Name_canFly); // 0x140efd130[22284] 0x149c54fd0[22284]
	FA2ConfigKey canHold(GA2ConfigSchema, Name_ballSettings, Name_canHold); // 0x140efd160[22284] 0x149c54f34[22284]
	FA2ConfigKey canMagnetHandStopAnySurface(GA2ConfigSchema, Name_player, Name_canMagnetHandStopAnySurface); // 0x140efd190[22284] 0x149c54ecc[22284]
	FA2ConfigKey canTackleInitiator(GA2ConfigSchema, Name_player, Name_canTackleInitiator); // 0x140efd1c0[22284] 0x149c54e5c[22284]
	FA2ConfigKey chargeBoostStrength(GA2ConfigSchema, Name_player, Name_chargeBoostStrength); // 0x140efd1f0[22284] 0x149c54d50[22284]
	FA2ConfigKey chargeBoostStunnerDuration(GA2ConfigSchema, Name_player, Name_chargeBoostStunnerDuration); // 0x140efd220[22284] 0x149c54d98[22284]
	FA2ConfigKey clampSpeedOnGrabbed(GA2ConfigSchema, Name_player, Name_clampSpeedOnGrabbed); // 0x140efd250[22284] 0x149c54e78[22284]
	FA2ConfigKey clientPredictedHits(GA2ConfigSchema, Name_player, Name_clientPredictedHits); // 0x140efd280[22284] 0x149c54eb4[22284]
	FA2ConfigKey combineBallPushbackStrength(GA2ConfigSchema, Name_player, Name_combineBallPushbackStrength); // 0x140efd2b0[22284] 0x149c54ed4[22284]
	FA2ConfigKey CoolFeatureString(GA2ConfigSchema, Name_featureFlags, Name_CoolFeatureString); // 0x140efd2e0[22284] 0x149c54fe4[22284]
	FA2ConfigKey crossSpinAngularDecayFactor(GA2ConfigSchema, Name_ballSettings, Name_crossSpinAngularDecayFactor); // 0x140efd310[22284] 0x149c54f6c[22284]
	FA2ConfigKey crossSpinCurveStrength(GA2ConfigSchema, Name_ballSettings, Name_crossSpinCurveStrength); // 0x140efd340[22284] 0x149c54f68[22284]
	FA2ConfigKey debugMovingActorSpeed(GA2ConfigSchema, Name_debugMovingActorSpeed); // 0x140efd370[22284] 0x149c54fd4[22284]
	FA2ConfigKey defaultPlayerGravity(GA2ConfigSchema, Name_player, Name_defaultPlayerGravity); // 0x140efd3a0[22284] 0x149c54d18[22284]
	FA2ConfigKey defaultUsername(GA2ConfigSchema, Name_defaultUsername); // 0x140efd3d0[22284] 0x149c54fcc[22284]
	FA2ConfigKey developmentBotBehavior(GA2ConfigSchema, Name_developmentBotBehavior); // 0x140efd400[22284] 0x149c54ff0[22284]
	FA2ConfigKey developmentInsightsProfileURL(GA2ConfigSchema, Name_developmentInsightsProfileURL); // 0x140efd430[22284] 0x149c54fec[22284]
	FA2ConfigKey disableNetworkPrioritization(GA2ConfigSchema, Name_spectator, Name_disableNetworkPrioritization); // 0x140efd460[22284] 0x149c55054[22284]
	FA2ConfigKey discInteractionDebug(GA2ConfigSchema, Name_player, Name_discInteractionDebug); // 0x140efd490[22284] 0x149c54eb0[22284]
	FA2ConfigKey doRollbackAlwaysPushback(GA2ConfigSchema, Name_player, Name_doRollbackAlwaysPushback); // 0x140efd4c0[22284] 0x149d71700
	FA2ConfigKey doRollbackCombineVel(GA2ConfigSchema, Name_player, Name_doRollbackCombineVel); // 0x140efd4f0[22284] 0x149d716f8
	FA2ConfigKey doRollbackPlayerPushback(GA2ConfigSchema, Name_player, Name_doRollbackPlayerPushback); // 0x140efd520[22284] 0x149d71710
	FA2ConfigKey doSpeedDecay(GA2ConfigSchema, Name_player, Name_doSpeedDecay); // 0x140efd550[22284] 0x149c54e94[22284]
	FA2ConfigKey doTackleballSpeedDecay(GA2ConfigSchema, Name_player, Name_doTackleballSpeedDecay); // 0x140efd580[22284] 0x149c54e90[22284]
	FA2ConfigKey effectiveMass(GA2ConfigSchema, Name_ballSettings, Name_effectiveMass); // 0x140efd5b0[22284] 0x149c54f94[22284]
	FA2ConfigKey enableBallControlHandling(GA2ConfigSchema, Name_player, Name_enableBallControlHandling); // 0x140efd5e0[22284] 0x149d71470
	FA2ConfigKey enableBallDragAfterHit(GA2ConfigSchema, Name_player, Name_enableBallDragAfterHit); // 0x140efd610[22284] 0x149c54de0[22284]
	FA2ConfigKey enableBallDragAlwaysOn(GA2ConfigSchema, Name_player, Name_enableBallDragAlwaysOn); // 0x140efd640[22284] 0x149c54de4[22284]
	FA2ConfigKey enableBallDragSpinBounces(GA2ConfigSchema, Name_player, Name_enableBallDragSpinBounces); // 0x140efd670[22284] 0x149c54de8[22284]
	FA2ConfigKey enableBallPaddleHandling(GA2ConfigSchema, Name_player, Name_enableBallPaddleHandling); // 0x140efd6a0[22284] 0x149d71480
	FA2ConfigKey enableBallPhysicsHandling(GA2ConfigSchema, Name_player, Name_enableBallPhysicsHandling); // 0x140efd6d0[22284] 0x149c54dc4[22284]
	FA2ConfigKey enableBoost(GA2ConfigSchema, Name_player, Name_enableBoost); // 0x140efd700[22284] 0x149c54d78[22284]
	FA2ConfigKey enableBoostEconomy(GA2ConfigSchema, Name_player, Name_enableBoostEconomy); // 0x140efd730[22284] 0x149c54df4[22284]
	FA2ConfigKey enableBrake(GA2ConfigSchema, Name_player, Name_enableBrake); // 0x140efd760[22284] 0x149c54d7c[22284]
	FA2ConfigKey enableChargeBoost(GA2ConfigSchema, Name_player, Name_enableChargeBoost); // 0x140efd790[22284] 0x149c54d94[22284]
	FA2ConfigKey enableEasyPaddleSpeedGain(GA2ConfigSchema, Name_player, Name_enableEasyPaddleSpeedGain); // 0x140efd7c0[22284] 0x149c54db4[22284]
	FA2ConfigKey enableEdgeOnlyStaticGrabbing(GA2ConfigSchema, Name_player, Name_enableEdgeOnlyStaticGrabbing); // 0x140efd7f0[22284] 0x149c54d88[22284]
	FA2ConfigKey enableEnemyPlayerGrab(GA2ConfigSchema, Name_player, Name_enableEnemyPlayerGrab); // 0x140efd820[22284] 0x149c54dec[22284]
	FA2ConfigKey enableGrabBoost(GA2ConfigSchema, Name_player, Name_enableGrabBoost); // 0x140efd850[22284] 0x149c54d9c[22284]
	FA2ConfigKey enableHandCollision(GA2ConfigSchema, Name_player, Name_enableHandCollision); // 0x140efd880[22284] 0x149c54e38[22284]
	FA2ConfigKey enableHandPropBounce(GA2ConfigSchema, Name_player, Name_enableHandPropBounce); // 0x140efd8b0[22284] 0x149c54d90[22284]
	FA2ConfigKey enableHeartBall(GA2ConfigSchema, Name_player, Name_enableHeartBall); // 0x140efd8e0[22284] 0x149d71358
	FA2ConfigKey enableHockeyStop(GA2ConfigSchema, Name_player, Name_enableHockeyStop); // 0x140efd910[22284] 0x149c54da4[22284]
	FA2ConfigKey enableLaserPointers(GA2ConfigSchema, Name_player, Name_enableLaserPointers); // 0x140efd940[22284] 0x149c54e3c[22284]
	FA2ConfigKey enableMagnetBall(GA2ConfigSchema, Name_player, Name_enableMagnetBall); // 0x140efd970[22284] 0x149c54ebc[22284]
	FA2ConfigKey enableMagnetHands(GA2ConfigSchema, Name_player, Name_enableMagnetHands); // 0x140efd9a0[22284] 0x149c54dbc[22284]
	FA2ConfigKey enableNetFiltering(GA2ConfigSchema, Name_networkingSettings, Name_enableNetFiltering); // 0x140efd9d0[22284] 0x149c54fc8[22284]
	FA2ConfigKey enablePalmCollisionOffset(GA2ConfigSchema, Name_player, Name_enablePalmCollisionOffset); // 0x140efda00[22284] 0x149c54dac[22284]
	FA2ConfigKey enablePalmStop(GA2ConfigSchema, Name_player, Name_enablePalmStop); // 0x140efda30[22284] 0x149c54da8[22284]
	FA2ConfigKey enablePrototypeHandBallVisuals(GA2ConfigSchema, Name_player, Name_enablePrototypeHandBallVisuals); // 0x140efda60[22284] 0x149c54dcc[22284]
	FA2ConfigKey enablePunch(GA2ConfigSchema, Name_player, Name_enablePunch); // 0x140efda90[22284] 0x149c54d8c[22284]
	FA2ConfigKey enableRoboRoaches(GA2ConfigSchema, Name_enableRoboRoaches); // 0x140efdac0[22284] 0x149c55044[22284]
	FA2ConfigKey enableServerReplays(GA2ConfigSchema, Name_serverReplaySettings, Name_enableServerReplays); // 0x140efdaf0[22284] 0x149c54fbc[22284]
	FA2ConfigKey enableStaticGrabbing(GA2ConfigSchema, Name_player, Name_enableStaticGrabbing); // 0x140efdb20[22284] 0x149c54d84[22284]
	FA2ConfigKey enableThrowReleaseDampening(GA2ConfigSchema, Name_player, Name_enableThrowReleaseDampening); // 0x140efdb50[22284] 0x149c54da0[22284]
	FA2ConfigKey enableThrusters(GA2ConfigSchema, Name_player, Name_enableThrusters); // 0x140efdb80[22284] 0x149c54d64[22284]
	FA2ConfigKey enableThrustersCancelGravity(GA2ConfigSchema, Name_player, Name_enableThrustersCancelGravity); // 0x140efdbb0[22284] 0x149c54d6c[22284]
	FA2ConfigKey enableThrustersCausesDeAccel(GA2ConfigSchema, Name_player, Name_enableThrustersCausesDeAccel); // 0x140efdbe0[22284] 0x149c54d68[22284]
	FA2ConfigKey enableThrustersFixedVerticalAccel(GA2ConfigSchema, Name_player, Name_enableThrustersFixedVerticalAccel); // 0x140efdc10[22284] 0x149c54d74[22284]
	FA2ConfigKey enableTools(GA2ConfigSchema, Name_player, Name_enableTools); // 0x140efdc40[22284] 0x149c54d80[22284]
	FA2ConfigKey EnableTouchUI(GA2ConfigSchema, Name_player, Name_EnableTouchUI); // 0x140efdc70[22284] 0x149c54f30[22284]
	FA2ConfigKey enableUpDirThrustersCancelGravity(GA2ConfigSchema, Name_player, Name_enableUpDirThrustersCancelGravity); // 0x140efdca0[22284] 0x149c54d70[22284]
	FA2ConfigKey enabled(GA2ConfigSchema, Name_instantReplaySettings, Name_enabled); // 0x140efdcd0[22284] 0x149d718c8
	FA2ConfigKey frictionAffectsBounceDirection(GA2ConfigSchema, Name_ballSettings, Name_frictionAffectsBounceDirection); // 0x140efdd00[22284] 0x149c54f5c[22284]
	FA2ConfigKey frictionBounceScale(GA2ConfigSchema, Name_ballSettings, Name_frictionBounceScale); // 0x140efdd30[22284] 0x149c54f60[22284]
	FA2ConfigKey FrictionClimbFrictionStrength(GA2ConfigSchema, Name_player, Name_FrictionClimbFrictionStrength); // 0x140efdd60[22284] 0x149c54f20[22284]
	FA2ConfigKey FrictionClimbGripFrictionStrength(GA2ConfigSchema, Name_player, Name_FrictionClimbGripFrictionStrength); // 0x140efdd90[22284] 0x149c54f24[22284]
	FA2ConfigKey grabIncreasesFriction(GA2ConfigSchema, Name_player, Name_grabIncreasesFriction); // 0x140efddc0[22284] 0x149c54db8[22284]
	FA2ConfigKey gravityScale(GA2ConfigSchema, Name_ballSettings, Name_gravityScale); // 0x140efddf0[22284] 0x149c54f48[22284]
	FA2ConfigKey halfcourtMode1(GA2ConfigSchema, Name_halfcourtMode1); // 0x140efde20[22284] 0x149c54fdc[22284]
	FA2ConfigKey halfcourtMode2(GA2ConfigSchema, Name_halfcourtMode2); // 0x140efde50[22284] 0x149c54fe0[22284]
	FA2ConfigKey handsNoSlideImpactAngle(GA2ConfigSchema, Name_player, Name_handsNoSlideImpactAngle); // 0x140efde80[22284] 0x149c54e24[22284]
	FA2ConfigKey headBounceFriction(GA2ConfigSchema, Name_player, Name_headBounceFriction); // 0x140efdeb0[22284] 0x149c54e10[22284]
	FA2ConfigKey headBounceRestitution(GA2ConfigSchema, Name_player, Name_headBounceRestitution); // 0x140efdee0[22284] 0x149c54e0c[22284]
	FA2ConfigKey hideBallDuringMagnetHand(GA2ConfigSchema, Name_player, Name_hideBallDuringMagnetHand); // 0x140efdf10[22284] 0x149c54ddc[22284]
	FA2ConfigKey hideBallOnGripButton(GA2ConfigSchema, Name_player, Name_hideBallOnGripButton); // 0x140efdf40[22284] 0x149c54dd8[22284]
	FA2ConfigKey hideBallWhenHoldingObject(GA2ConfigSchema, Name_player, Name_hideBallWhenHoldingObject); // 0x140efdf70[22284] 0x149c54dd0[22284]
	FA2ConfigKey hideBallWhenNotColliding(GA2ConfigSchema, Name_player, Name_hideBallWhenNotColliding); // 0x140efdfa0[22284] 0x149c54dd4[22284]
	FA2ConfigKey highQuality(GA2ConfigSchema, Name_instantReplaySettings, Name_highQuality); // 0x140efdfd0[22284] 0x149d718d0
	FA2ConfigKey highSpeedBrakeStrength(GA2ConfigSchema, Name_player, Name_highSpeedBrakeStrength); // 0x140efe000[22284] 0x149c54d20[22284]
	FA2ConfigKey homeMaxVerifiedTickets(GA2ConfigSchema, Name_ticketSettings, Name_homeMaxVerifiedTickets); // 0x140efe030[22284] 0x149c54fa4[22284]
	FA2ConfigKey initialPushOffMaxSpeedDelta(GA2ConfigSchema, Name_player, Name_initialPushOffMaxSpeedDelta); // 0x140efe060[22284] 0x149c54e18[22284]
	FA2ConfigKey kineticFriction(GA2ConfigSchema, Name_ballSettings, Name_kineticFriction); // 0x140efe090[22284] 0x149c54f80[22284]
	FA2ConfigKey kingsCourtTeamLogosUrl(GA2ConfigSchema, Name_stationConfig, Name_kingsCourtTeamLogosUrl); // 0x140efe0c0[22284] 0x149c5503c[22284]
	FA2ConfigKey magnetBallDotOffset(GA2ConfigSchema, Name_player, Name_magnetBallDotOffset); // 0x140efe0f0[22284] 0x149c54ec8[22284]
	FA2ConfigKey magnetBallStrength(GA2ConfigSchema, Name_player, Name_magnetBallStrength); // 0x140efe120[22284] 0x149c54ec4[22284]
	FA2ConfigKey magnetBallUsesGrip(GA2ConfigSchema, Name_player, Name_magnetBallUsesGrip); // 0x140efe150[22284] 0x149c54ec0[22284]
	FA2ConfigKey magnusEffectFactor(GA2ConfigSchema, Name_ballSettings, Name_magnusEffectFactor); // 0x140efe180[22284] 0x149c54f9c[22284]
	FA2ConfigKey manualResetTrigger(GA2ConfigSchema, Name_manualResetTrigger); // 0x140efe1b0[22284] 0x149c54fe8[22284]
	FA2ConfigKey massDistribution(GA2ConfigSchema, Name_ballSettings, Name_massDistribution); // 0x140efe1e0[22284] 0x149c54f74[22284]
	FA2ConfigKey maxBigBoosterSpeed(GA2ConfigSchema, Name_player, Name_maxBigBoosterSpeed); // 0x140efe210[22284] 0x149c54d54[22284]
	FA2ConfigKey maxDurationSeconds(GA2ConfigSchema, Name_serverReplaySettings, Name_maxDurationSeconds); // 0x140efe240[22284] 0x149c54fc0[22284]
	FA2ConfigKey maxSizeMb(GA2ConfigSchema, Name_serverReplaySettings, Name_maxSizeMb); // 0x140efe270[22284] 0x149c54fc4[22284]
	FA2ConfigKey maxSpeed(GA2ConfigSchema, Name_ballSettings, Name_maxSpeed); // 0x140efe2a0[22284] 0x149c54f44[22284]
	FA2ConfigKey maxThrusterSpeed(GA2ConfigSchema, Name_player, Name_maxThrusterSpeed); // 0x140efe2d0[22284] 0x149c54d58[22284]
	FA2ConfigKey minVelForSlide(GA2ConfigSchema, Name_player, Name_minVelForSlide); // 0x140efe300[22284] 0x149c54e28[22284]
	FA2ConfigKey notablePlayerDistance(GA2ConfigSchema, Name_instantReplaySettings, Name_notablePlayerDistance); // 0x140efe330[22284] 0x149d718b8
	FA2ConfigKey outOfBoundsMode(GA2ConfigSchema, Name_outOfBoundsSettings, Name_outOfBoundsMode); // 0x140efe360[22284] 0x149c55040[22284]
	FA2ConfigKey overriddenSpawnLocationX(GA2ConfigSchema, Name_spawnPointSettings, Name_overriddenSpawnLocationX); // 0x140efe390[22284] 0x149c5505c[22284]
	FA2ConfigKey overriddenSpawnLocationY(GA2ConfigSchema, Name_spawnPointSettings, Name_overriddenSpawnLocationY); // 0x140efe3c0[22284] 0x149c55060[22284]
	FA2ConfigKey overriddenSpawnLocationZ(GA2ConfigSchema, Name_spawnPointSettings, Name_overriddenSpawnLocationZ); // 0x140efe3f0[22284] 0x149c55064[22284]
	FA2ConfigKey overriddenSpawnRotationPitch(GA2ConfigSchema, Name_spawnPointSettings, Name_overriddenSpawnRotationPitch); // 0x140efe420[22284] 0x149c55068[22284]
	FA2ConfigKey overriddenSpawnRotationRoll(GA2ConfigSchema, Name_spawnPointSettings, Name_overriddenSpawnRotationRoll); // 0x140efe450[22284] 0x149c55070[22284]
	FA2ConfigKey overriddenSpawnRotationYaw(GA2ConfigSchema, Name_spawnPointSettings, Name_overriddenSpawnRotationYaw); // 0x140efe480[22284] 0x149c5506c[22284]
	FA2ConfigKey overrideSpawnPoint(GA2ConfigSchema, Name_spawnPointSettings, Name_overrideSpawnPoint); // 0x140efe4b0[22284] 0x149c55058[22284]
	FA2ConfigKey palmStopActivatesOnPaddle(GA2ConfigSchema, Name_player, Name_palmStopActivatesOnPaddle); // 0x140efe4e0[22284] 0x149c54db0[22284]
	FA2ConfigKey playOnGoal(GA2ConfigSchema, Name_instantReplaySettings, Name_playOnGoal); // 0x140efe510[22284] 0x149d718c0
	FA2ConfigKey practiceMode(GA2ConfigSchema, Name_practiceMode); // 0x140efe540[22284] 0x149c54fd8[22284]
	FA2ConfigKey pushOffAlwaysAdds(GA2ConfigSchema, Name_player, Name_pushOffAlwaysAdds); // 0x140efe570[22284] 0x149c54d28[22284]
	FA2ConfigKey pushOffClampDeltaMulti(GA2ConfigSchema, Name_ballSettings, Name_pushOffClampDeltaMulti); // 0x140efe5a0[22284] 0x149c54f50[22284]
	FA2ConfigKey pushOffMomentumBounce(GA2ConfigSchema, Name_player, Name_pushOffMomentumBounce); // 0x140efe5d0[22284] 0x149c54e20[22284]
	FA2ConfigKey pushOffMomentumGainCooldown(GA2ConfigSchema, Name_player, Name_pushOffMomentumGainCooldown); // 0x140efe600[22284] 0x149c54e1c[22284]
	FA2ConfigKey pushOffMomentumProjects(GA2ConfigSchema, Name_player, Name_pushOffMomentumProjects); // 0x140efe630[22284] 0x149c54d2c[22284]
	FA2ConfigKey pushOffRechargeBoostRate(GA2ConfigSchema, Name_player, Name_pushOffRechargeBoostRate); // 0x140efe660[22284] 0x149c54e8c[22284]
	FA2ConfigKey pushOffRechargesBoost(GA2ConfigSchema, Name_player, Name_pushOffRechargesBoost); // 0x140efe690[22284] 0x149c54e84[22284]
	FA2ConfigKey pushOffSpeedKey1(GA2ConfigSchema, Name_player, Name_pushOffSpeedKey1); // 0x140efe6c0[22284] 0x149c54f00[22284]
	FA2ConfigKey pushOffSpeedKey2(GA2ConfigSchema, Name_player, Name_pushOffSpeedKey2); // 0x140efe6f0[22284] 0x149c54f04[22284]
	FA2ConfigKey pushOffSpeedKey3(GA2ConfigSchema, Name_player, Name_pushOffSpeedKey3); // 0x140efe720[22284] 0x149c54f08[22284]
	FA2ConfigKey pushOffSpeedKey4(GA2ConfigSchema, Name_player, Name_pushOffSpeedKey4); // 0x140efe750[22284] 0x149c54f0c[22284]
	FA2ConfigKey pushOffSpeedValue1(GA2ConfigSchema, Name_player, Name_pushOffSpeedValue1); // 0x140efe780[22284] 0x149c54f10[22284]
	FA2ConfigKey pushOffSpeedValue2(GA2ConfigSchema, Name_player, Name_pushOffSpeedValue2); // 0x140efe7b0[22284] 0x149c54f14[22284]
	FA2ConfigKey pushOffSpeedValue3(GA2ConfigSchema, Name_player, Name_pushOffSpeedValue3); // 0x140efe7e0[22284] 0x149c54f18[22284]
	FA2ConfigKey pushOffSpeedValue4(GA2ConfigSchema, Name_player, Name_pushOffSpeedValue4); // 0x140efe810[22284] 0x149c54f1c[22284]
	FA2ConfigKey pushOffWindowInSecs(GA2ConfigSchema, Name_player, Name_pushOffWindowInSecs); // 0x140efe840[22284] 0x149c54e14[22284]
	FA2ConfigKey restitution(GA2ConfigSchema, Name_ballSettings, Name_restitution); // 0x140efe870[22284] 0x149c54f4c[22284]
	FA2ConfigKey rollbackAlwaysPushbackPct(GA2ConfigSchema, Name_player, Name_rollbackAlwaysPushbackPct); // 0x140efe8a0[22284] 0x149d71708
	FA2ConfigKey rollbackClientRecord(GA2ConfigSchema, Name_player, Name_rollbackClientRecord); // 0x140efe8d0[22284] 0x149d71740
	FA2ConfigKey rollbackClientVerification(GA2ConfigSchema, Name_player, Name_rollbackClientVerification); // 0x140efe900[22284] 0x149d71738
	FA2ConfigKey rollbackInputOffset(GA2ConfigSchema, Name_player, Name_rollbackInputOffset); // 0x140efe930[22284] 0x149c54ed0[22284]
	FA2ConfigKey rollbackPlayerPushbackPct(GA2ConfigSchema, Name_player, Name_rollbackPlayerPushbackPct); // 0x140efe960[22284] 0x149d71718
	FA2ConfigKey rollbackPushbackBallSlowdown(GA2ConfigSchema, Name_player, Name_rollbackPushbackBallSlowdown); // 0x140efe990[22284] 0x149d71720
	FA2ConfigKey rollbackPushbackClamp(GA2ConfigSchema, Name_player, Name_rollbackPushbackClamp); // 0x140efe9c0[22284] 0x149d71728
	FA2ConfigKey rollbackPushbackDisableContactTime(GA2ConfigSchema, Name_player, Name_rollbackPushbackDisableContactTime); // 0x140efe9f0[22284] 0x149d71730
	FA2ConfigKey rollingBounceSpeedThreshold(GA2ConfigSchema, Name_ballSettings, Name_rollingBounceSpeedThreshold); // 0x140efea20[22284] 0x149c54f58[22284]
	FA2ConfigKey rollingFriction(GA2ConfigSchema, Name_ballSettings, Name_rollingFriction); // 0x140efea50[22284] 0x149c54f7c[22284]
	FA2ConfigKey rollingGravityMultiplier(GA2ConfigSchema, Name_ballSettings, Name_rollingGravityMultiplier); // 0x140efea80[22284] 0x149c54f90[22284]
	FA2ConfigKey RookieStationLoaded(GA2ConfigSchema, Name_player, Name_RookieStationLoaded); // 0x140efeab0[22284] 0x149c54d5c[22284]
	FA2ConfigKey scaleRendererWhenClose(GA2ConfigSchema, Name_spectator, Name_scaleRendererWhenClose); // 0x140efeae0[22284] 0x149c5504c[22284]
	FA2ConfigKey scaleRendererWhenCloseDistance(GA2ConfigSchema, Name_spectator, Name_scaleRendererWhenCloseDistance); // 0x140efeb10[22284] 0x149c55050[22284]
	FA2ConfigKey shouldClampSpeedOnGrabbed(GA2ConfigSchema, Name_player, Name_shouldClampSpeedOnGrabbed); // 0x140efeb40[22284] 0x149c54e74[22284]
	FA2ConfigKey showMesh(GA2ConfigSchema, Name_player, Name_showMesh); // 0x140efeb70[22284] 0x149c54e40[22284]
	FA2ConfigKey SignArenaPrime(GA2ConfigSchema, Name_stationConfig, Name_SignArenaPrime); // 0x140efeba0[22284] 0x149c55028[22284]
	FA2ConfigKey SignComplexBasement(GA2ConfigSchema, Name_stationConfig, Name_SignComplexBasement); // 0x140efebd0[22284] 0x149c55024[22284]
	FA2ConfigKey SignComplexEast(GA2ConfigSchema, Name_stationConfig, Name_SignComplexEast); // 0x140efec00[22284] 0x149c55020[22284]
	FA2ConfigKey SignComplexWest(GA2ConfigSchema, Name_stationConfig, Name_SignComplexWest); // 0x140efec30[22284] 0x149c5501c[22284]
	FA2ConfigKey SignPlazaEast(GA2ConfigSchema, Name_stationConfig, Name_SignPlazaEast); // 0x140efec60[22284] 0x149c55018[22284]
	FA2ConfigKey SignPlazaFront(GA2ConfigSchema, Name_stationConfig, Name_SignPlazaFront); // 0x140efec90[22284] 0x149c55010[22284]
	FA2ConfigKey SignPlazaWest(GA2ConfigSchema, Name_stationConfig, Name_SignPlazaWest); // 0x140efecc0[22284] 0x149c55014[22284]
	FA2ConfigKey slideOnlyChecksImpactAngle(GA2ConfigSchema, Name_player, Name_slideOnlyChecksImpactAngle); // 0x140efecf0[22284] 0x149c54e4c[22284]
	FA2ConfigKey slidingFrictionStrength(GA2ConfigSchema, Name_player, Name_slidingFrictionStrength); // 0x140efed20[22284] 0x149c54e34[22284]
	FA2ConfigKey slidingNormalForceMax(GA2ConfigSchema, Name_player, Name_slidingNormalForceMax); // 0x140efed50[22284] 0x149c54e30[22284]
	FA2ConfigKey slidingNormalForceMin(GA2ConfigSchema, Name_player, Name_slidingNormalForceMin); // 0x140efed80[22284] 0x149c54e2c[22284]
	FA2ConfigKey slidingPreventsDecay(GA2ConfigSchema, Name_player, Name_slidingPreventsDecay); // 0x140efedb0[22284] 0x149c54e98[22284]
	FA2ConfigKey slidingRechargeBoostRate(GA2ConfigSchema, Name_player, Name_slidingRechargeBoostRate); // 0x140efede0[22284] 0x149c54e88[22284]
	FA2ConfigKey slidingRechargesBoost(GA2ConfigSchema, Name_player, Name_slidingRechargesBoost); // 0x140efee10[22284] 0x149c54e80[22284]
	FA2ConfigKey smallThrusterBeginSpeedFalloff(GA2ConfigSchema, Name_player, Name_smallThrusterBeginSpeedFalloff); // 0x140efee40[22284] 0x149c54d44[22284]
	FA2ConfigKey smallThrusterBeginStrength(GA2ConfigSchema, Name_player, Name_smallThrusterBeginStrength); // 0x140efee70[22284] 0x149c54d3c[22284]
	FA2ConfigKey smallThrusterDeAccelAngleStart(GA2ConfigSchema, Name_player, Name_smallThrusterDeAccelAngleStart); // 0x140efeea0[22284] 0x149c54d34[22284]
	FA2ConfigKey smallThrusterDeAccelMaxStrength(GA2ConfigSchema, Name_player, Name_smallThrusterDeAccelMaxStrength); // 0x140efeed0[22284] 0x149c54d38[22284]
	FA2ConfigKey smallThrusterEndSpeedFalloff(GA2ConfigSchema, Name_player, Name_smallThrusterEndSpeedFalloff); // 0x140efef00[22284] 0x149c54d48[22284]
	FA2ConfigKey smallThrusterEndStrength(GA2ConfigSchema, Name_player, Name_smallThrusterEndStrength); // 0x140efef30[22284] 0x149c54d40[22284]
	FA2ConfigKey speedDecayEnd(GA2ConfigSchema, Name_player, Name_speedDecayEnd); // 0x140efef60[22284] 0x149c54ea4[22284]
	FA2ConfigKey speedDecayEndRate(GA2ConfigSchema, Name_player, Name_speedDecayEndRate); // 0x140efef90[22284] 0x149c54eac[22284]
	FA2ConfigKey speedDecayStart(GA2ConfigSchema, Name_player, Name_speedDecayStart); // 0x140efefc0[22284] 0x149c54ea0[22284]
	FA2ConfigKey speedDecayStartRate(GA2ConfigSchema, Name_player, Name_speedDecayStartRate); // 0x140efeff0[22284] 0x149c54ea8[22284]
	FA2ConfigKey speedLimitWhileHolding(GA2ConfigSchema, Name_ballSettings, Name_speedLimitWhileHolding); // 0x140eff020[22284] 0x149c54f38[22284]
	FA2ConfigKey speedLines(GA2ConfigSchema, Name_player, Name_speedLines); // 0x140eff050[22284] 0x149c54e7c[22284]
	FA2ConfigKey spinBounceFrictionScale(GA2ConfigSchema, Name_ballSettings, Name_spinBounceFrictionScale); // 0x140eff080[22284] 0x149c54f64[22284]
	FA2ConfigKey staticFriction(GA2ConfigSchema, Name_ballSettings, Name_staticFriction); // 0x140eff0b0[22284] 0x149c54f84[22284]
	FA2ConfigKey StationAnnouncement(GA2ConfigSchema, Name_stationConfig, Name_StationAnnouncement); // 0x140eff0e0[22284] 0x149c54ff4[22284]
	FA2ConfigKey statusBoardTKBBack1Url(GA2ConfigSchema, Name_stationConfig, Name_statusBoardTKBBack1Url); // 0x140eff110[22284] 0x149c55034[22284]
	FA2ConfigKey statusBoardTKBBack2Url(GA2ConfigSchema, Name_stationConfig, Name_statusBoardTKBBack2Url); // 0x140eff140[22284] 0x149c55038[22284]
	FA2ConfigKey statusBoardTKBMainUrl(GA2ConfigSchema, Name_stationConfig, Name_statusBoardTKBMainUrl); // 0x140eff170[22284] 0x149c5502c[22284]
	FA2ConfigKey statusBoardTKBSidesUrl(GA2ConfigSchema, Name_stationConfig, Name_statusBoardTKBSidesUrl); // 0x140eff1a0[22284] 0x149c55030[22284]
	FA2ConfigKey StrongFrictionClimbImpactSurfaceAngleThreshold(GA2ConfigSchema, Name_player, Name_StrongFrictionClimbImpactSurfaceAngleThreshold); // 0x140eff1d0[22284] 0x149c54f28[22284]
	FA2ConfigKey stunOnTackle(GA2ConfigSchema, Name_player, Name_stunOnTackle); // 0x140eff200[22284] 0x149c54e50[22284]
	FA2ConfigKey stunSelfOnTackle(GA2ConfigSchema, Name_player, Name_stunSelfOnTackle); // 0x140eff230[22284] 0x149c54e54[22284]
	FA2ConfigKey tackleAnchorTackleSpeed(GA2ConfigSchema, Name_player, Name_tackleAnchorTackleSpeed); // 0x140eff260[22284] 0x149c54e70[22284]
	FA2ConfigKey tackleDisableGrabTime(GA2ConfigSchema, Name_player, Name_tackleDisableGrabTime); // 0x140eff290[22284] 0x149c54e6c[22284]
	FA2ConfigKey tackleEnemyTeamOnly(GA2ConfigSchema, Name_player, Name_tackleEnemyTeamOnly); // 0x140eff2c0[22284] 0x149c54e58[22284]
	FA2ConfigKey tackleMinDropSpeed(GA2ConfigSchema, Name_player, Name_tackleMinDropSpeed); // 0x140eff2f0[22284] 0x149c54e68[22284]
	FA2ConfigKey tackleMinSpeed(GA2ConfigSchema, Name_player, Name_tackleMinSpeed); // 0x140eff320[22284] 0x149c54e64[22284]
	FA2ConfigKey thrusterBeginStrengthWhileHolding(GA2ConfigSchema, Name_ballSettings, Name_thrusterBeginStrengthWhileHolding); // 0x140eff350[22284] 0x149c54f40[22284]
	FA2ConfigKey timeToStartDecay(GA2ConfigSchema, Name_player, Name_timeToStartDecay); // 0x140eff380[22284] 0x149c54e9c[22284]
	FA2ConfigKey transferMomentumOnGrab(GA2ConfigSchema, Name_player, Name_transferMomentumOnGrab); // 0x140eff3b0[22284] 0x149c54e48[22284]
	FA2ConfigKey transferMomentumStrength(GA2ConfigSchema, Name_player, Name_transferMomentumStrength); // 0x140eff3e0[22284] 0x149c54e60[22284]
	FA2ConfigKey useComplexMesh(GA2ConfigSchema, Name_player, Name_useComplexMesh); // 0x140eff410[22284] 0x149c54e44[22284]
	FA2ConfigKey useSurfacePhysicsMaterials(GA2ConfigSchema, Name_ballSettings, Name_useSurfacePhysicsMaterials); // 0x140eff440[22284] 0x149c54f78[22284]
	FA2ConfigKey visualizePriorityProps(GA2ConfigSchema, Name_gameStateSettings, Name_visualizePriorityProps); // 0x140eff470[22284] 0x149c54fa0[22284]
	FA2ConfigKey WeakFrictionClimbImpactSurfaceAngleThreshold(GA2ConfigSchema, Name_player, Name_WeakFrictionClimbImpactSurfaceAngleThreshold); // 0x140eff4a0[22284] 0x149c54f2c[22284]
}

