// @reconstructed CL 31419
// Rollback movement modules of UA2RollbackPlayer (FA2Rollback*Movement, A2Types.h). Each module's vtable slot 2 is called by
// UA2RollbackPlayer::Simulate (0x145550d10). Helpers marked TODO(ida31419 stub) are not transcribed yet (CODE_DEVIATIONS D-31419-STUBS).
#include "A2Types.h"

#include "AVRPawn.h"
#include "UA2GravityComponent.h"
#include "UA2RollbackPlayer.h"
#include "UBasicBoostComponent.h"
#include "UGrabbableComponent.h"
#include "UGrabbableComponentCache.h"
#include "URollbackPlayerConfig.h"
#include "Components/SphereComponent.h"
#include "Engine/World.h"
#include "A2SlideMoveHelpers.h"
#include "URollbackGrabberRef.h"
#include "Components/StaticMeshComponent.h"
#include "Curves/CurveFloat.h"
#include "GameFramework/Pawn.h"
#include "Kismet/KismetSystemLibrary.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "ADiscEntity.h"
#include "AVRPlayerController.h"
#include "A2ConfigSchema.h"
#include "UA2Config.h"
#include "UA2PhysicsSync.h"
#include "UA2PlayerEntity.h"
#include "UA2PlayerTeamComponent.h"
#include "UGrabComponent.h"
#include "UGrabConfig.h"
#include "UGrabbableReference.h"
#include "UPropMovementComponent.h"
#include "Components/MeshComponent.h"
#include "PhysicsEngine/BodySetup.h"

// ---------------------------------------------------------------------------------------------------------------------------------
// Paddle tunables (.data / .bss of the CL 31419 paddle code; successors of the 22284 AVRPawnMovementCalls globals)

namespace A2RollbackPaddle
{
	static float MomentumTransferRange = 100.0f;        // 0x1496f9458
	static float HandNewNormalCos = 0.707106769f;       // 0x1496fa1a8
	static float HandSlideMaxSurfaceAngle = 45.0f;      // 0x1496fa1b0
	static float MagnetHandFrictionMax = 1250.0f;       // 0x1496fa1b4
	static float MagnetHandFrictionMin = 200.0f;        // 0x1496fa1b8
	static float HandAngularSpeedThreshold = 4.5f;      // 0x1496fa1bc
	static float HandSphereRadius = 3.6500001f;         // 0x1496fa1c0
	static float HandReleasePushOffScale = 1.10000002f; // 0x1496fa1c4
	static float PushOffSampleWindow = 0.0823332965f;   // 0x1496fa1c8 (also the carve over-turn time limit)
	static int32 PushOffSampleCount = 7;                // 0x1496fa1cc
	static float HandGrabResetNormalSpeed = 140.0f;     // 0x1496fa1d0
	static float HandGrabResetMinSpeed = 190.0f;        // 0x1496fa1d4
	static float GrabFrictionStrength = 6600.0f;        // 0x1496fa1d8
	static float HandGrabResetDistance = 20.0f;         // 0x1496fa1dc
	static FVector LeftHandCollisionOffset(-3.1, -3.0, -4.4); // 0x1496fa1e0
	static FVector RightHandCollisionOffset(-3.1, 3.0, -4.4); // 0x1496fa1f8
	static bool bPaddleKeepsSliding = true;             // 0x1496fa210
	static float PaddleCorrectionScale = 1.0f;          // 0x1496fa214
	static float CarveTurnMinSpeed = 2275.0f;           // 0x1496fa218
	static float CarveTurnSpeedScale = 1.9625001f;      // 0x1496fa21c
	static float CarveBrakeRate = 400.0f;               // 0x1496fa220
	static bool bHandContactHaptics = true;             // 0x1496fa224
	static bool bPaddleKeepsSlideSpeed = true;          // 0x1496fa225
	static float HandRotVelDivisor = 1.0f;              // 0x1496fa228
	// .bss, filled by dynamic initialisers from MomentumTransferRange
	static float HandSlideTangentialSpeedMax = MomentumTransferRange * 0.05f; // 0x149d7c708
	static float HandMoveAlongAccel = MomentumTransferRange * 9.0f;          // 0x149d7c70c
	static float HandMoveLinearSpeed = MomentumTransferRange * 3.0f;         // 0x149d7c710
	static float HandMoveTangentSpeed = MomentumTransferRange * 3.0f;        // 0x149d7c714
	static float ClimbMomentumKeepSpeed = MomentumTransferRange * 0.3f;      // 0x149d7c718
	static float HandGrabResetFastNormalSpeed = 0.0f;   // 0x149d7c780
	static bool bPushOffWithoutHandContact = false;     // 0x149d7c784
}

// 0x14552ddd0
FTransform FA2RollbackMovementBase::GetHandCollisionTransform(const FRollbackPlayerState& State, int32 Hand, bool bWorldSpace) const
{
	const FVector& Offset = Hand == 1 ? A2RollbackPaddle::RightHandCollisionOffset : A2RollbackPaddle::LeftHandCollisionOffset;
	FTransform Transform = State.GetHandTransform(Hand, bWorldSpace); // 0x14552e0e0
	Transform.SetTranslation(Transform.GetTranslation() + Transform.GetRotation().RotateVector(Offset));
	return Transform;
}

// ---------------------------------------------------------------------------------------------------------------------------------
// Gravity

// vtable slot 2, 0x145550310
void FA2RollbackGravityMovement::Simulate(double DT, double WorldTime, const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config)
{
	UA2GravityComponent* Gravity = Player->Pawn->GravityComponent; // +0x1050 -> +0x1A20
	State.GravityDir = Gravity->GetGravityDir();   // 0x1453c6ed0
	State.bGravityIsZeroG = Gravity->IsZeroG();    // 0x1453c97e0
	if (!State.bGravityIsZeroG && (float)((State.Velocity + State.QueuedImpulse) | State.GravityDir) < Config->Float030)
	{
		const FVector Impulse = Gravity->GetGravityImpulse((float)DT);
		State.QueuedImpulse += Impulse;
		if (State.BigChinContact.Colliding) // +0x580
		{
			// Standing on something with the chin: drop the part of the impulse that pushes into the surface.
			const FVector Normal = State.BigChinContact.Hit.ImpactNormal; // +0x4E0
			const double Dot = -(Gravity->GetGravityDir() | Normal);
			if (FMath::Abs(1.0 - Dot) <= 1e-8)
			{
				if (!State.QueuedImpulse.IsNearlyZero(1e-4))
				{
					State.QueuedImpulse -= Impulse;
					if (State.QueuedImpulse.IsNearlyZero(1e-4))
					{
						State.QueuedImpulse = FVector::ZeroVector;
					}
				}
			}
			else
			{
				State.QueuedImpulse -= Normal * (Normal | Impulse);
			}
		}
	}

	const int8 Climber = State.CurrentClimber;
	const UGrabbableComponent* ClimbGrabbable = Climber < 0 ? nullptr : (Climber == 1 ? State.RightGrabber : State.LeftGrabber).CurrentGrabbable;
	if (State.bQueuedToUpdateRotationMode) // +0x5FC
	{
		if (!(State.BigChinContact.Colliding || ClimbGrabbable != nullptr || State.HandContacts[0].bColliding || State.HandContacts[1].bColliding))
		{
			return;
		}
		if (State.RotationMode == State.QueuedRotationMode) // +0x5AA / +0x5AB
		{
			return;
		}
		State.bQueuedToUpdateRotationMode = false;
		State.RotationMode = State.QueuedRotationMode;
	}
	UpdateReorientation(State, Config, (float)DT);
}

// CL 31419 0x14554e3a0 (name INFERRED)
void FA2RollbackGravityMovement::SetRotationMode(FRollbackPlayerState& State, ERotationMode NewRotationMode, bool bSetAsDefault, bool bSetRotationModeAfterNextTouch)
{
	if (State.RotationMode == NewRotationMode) // +0x5AA
	{
		return;
	}
	if (bSetRotationModeAfterNextTouch)
	{
		State.bQueuedToUpdateRotationMode = true; // +0x5FC
		State.QueuedRotationMode = NewRotationMode; // +0x5AB
		return;
	}
	State.bQueuedToUpdateRotationMode = false;
	State.RotationMode = NewRotationMode;
	if (bSetAsDefault)
	{
		State.DefaultRotationMode = NewRotationMode; // +0x5AC
	}
}

// 0x145548710. The CL 31419 form of the 22284 AVRPawn::UpdateRotation (0x1454FEB70) on the rollback state: the actor rotation is
// State.Rotation (+0x1F0, written as a quat without the 22284 FRotator round trip), the analog modes have no stick input (MANUAL_ANALOG
// takes the whole angle, MANUAL_ANALOG_SNAP does nothing) and TOUCH snaps once the slerp alpha reaches 1.
void FA2RollbackGravityMovement::UpdateReorientation(FRollbackPlayerState& State, const URollbackPlayerConfig* Config, float DT)
{
	// head rotation through an FRotator round trip (FQuat::Rotator 0x1410ad8b0, FRotator::Quaternion 0x1410a9780), relative to itself
	const FQuat HeadQuat = State.Rotation * State.HMDRotation; // +0x1F0, +0x210
	const FQuat HeadRotationDelta = HeadQuat.Inverse() * HeadQuat.Rotator().Quaternion();
	UA2GravityComponent* Gravity = Player->Pawn->GravityComponent; // +0x1050 -> +0x1A20
	if (Gravity->GetGravityScale() <= 0.f) // 0x1453b13b0
	{
		State.bReorientOnTouch = false; // +0x5A9
		return;
	}
	const FVector TargetUp = Gravity->GetOrientationGravityTargetUpVector(); // 0x1453c7290
	const FVector Up = State.Rotation.GetUpVector();
	if (TargetUp.Equals(Up) || Gravity->GetOrientationGravityTargetUpVector().IsNearlyZero()) // 1e-4; the second read is a second call
	{
		State.bReorientOnTouch = false;
		return;
	}

	const double Dot = Up | TargetUp;
	const float Angle = FMath::Acos(Dot >= -1.0 ? FMath::Min((float)Dot, 1.0f) : -1.0f); // acosf
	const float AngleDegrees = Angle * 57.295776f;
	if (!(AngleDegrees > 0.0000000099999999f))
	{
		return;
	}

	const FVector Cross = Up ^ TargetUp;
	FVector TurnAxis = Cross.GetSafeNormal();
	if (TurnAxis.IsNearlyZero())
	{
		TurnAxis = FVector::YAxisVector; // 0x147413440 (0, 1, 0)
	}
	if ((float)(Up.RotateAngleAxis(AngleDegrees, TurnAxis) | TargetUp) < Dot) // inlined FVector::RotateAngleAxis
	{
		TurnAxis = (TargetUp ^ Up).GetSafeNormal();
	}

	switch (State.RotationMode) // +0x5AA
	{
	case SMOOTH_EASE:
	case MANUAL_ANALOG_SNAP:
		return;

	case SMOOTH_LINEAR:
	{
		const FQuat ActorQuat = State.Rotation;
		const FQuat TargetQuat(FRotationMatrix::Make(FQuat(TurnAxis, Angle) * ActorQuat)); // 0x143727090, 0x141089160
		const float Alpha = FMath::Max(FMath::Min(Config->smoothReorientationSpeed * DT / AngleDegrees, 1.0f), 0.0f); // +0x1F4
		State.Rotation = FQuat::Slerp(ActorQuat, TargetQuat, Alpha); // 0x1410b1870 + normalize
		return;
	}

	case MANUAL_ROTATE_TOWARDS:
	case MANUAL_ROTATE_AWAY:
	case MANUAL_ROTATE_ALL:
	{
		const FVector RotationAxis = Cross.GetSafeNormal();
		FVector HeadAxis;
		float HeadAngle;
		HeadRotationDelta.ToAxisAndAngle(HeadAxis, HeadAngle);
		const float ScaledHeadAngle = HeadAngle > UE_PI ? (HeadAngle - UE_TWO_PI) * State.manualReorientScale : State.manualReorientScale * HeadAngle; // +0x5F8
		const float Step = FMath::Min((float)(HeadAxis | RotationAxis) * ScaledHeadAngle, Angle);
		const FQuat NewQuat = FQuat(RotationAxis, Step) * State.Rotation;
		const double BaseDot = Up.GetSafeNormal() | TargetUp.GetSafeNormal();
		const float NewDot = (float)(NewQuat.GetUpVector().GetSafeNormal() | TargetUp.GetSafeNormal());
		if ((State.RotationMode == MANUAL_ROTATE_TOWARDS || State.RotationMode == MANUAL_ROTATE_ALL) && NewDot > BaseDot)
		{
			State.Rotation = NewQuat;
		}
		if ((State.RotationMode == MANUAL_ROTATE_AWAY || State.RotationMode == MANUAL_ROTATE_ALL) && NewDot < BaseDot)
		{
			State.Rotation = FQuat(RotationAxis, -Step) * State.Rotation;
		}
		return;
	}

	case MANUAL_ANALOG:
	{
		const FQuat NewQuat = FQuat(TurnAxis, Angle) * State.Rotation;
		const double BaseDot = TargetUp.GetSafeNormal() | Up.GetSafeNormal();
		const double NewDot = TargetUp.GetSafeNormal() | NewQuat.GetUpVector().GetSafeNormal();
		if (NewDot > BaseDot)
		{
			State.Rotation = NewQuat;
		}
		return;
	}

	case MANUAL_HAND_PUSH:
	{
		FGravityReorientationState& Reorient = State.gravityReorientationState; // +0x5B0
		FVector ReorientAxis = Cross;
		if (ReorientAxis.Normalize(UE_KINDA_SMALL_NUMBER))
		{
			const FTransform ActorTransform(State.Rotation, State.Position, FVector::OneVector);
			const FVector LeftPush = ComputeHandReorientationPush(Config->HandReorientationParams, Reorient.HandStates[0], State.LeftHandState.Position, // +0x230
				State.HandContacts[0].bColliding, State.HandContacts[0], ActorTransform, ReorientAxis, DT); // 0x1455559d0
			const FVector RightPush = ComputeHandReorientationPush(Config->HandReorientationParams, Reorient.HandStates[1], State.RightHandState.Position, // +0x270
				State.HandContacts[1].bColliding, State.HandContacts[1], ActorTransform, ReorientAxis, DT);
			FVector Push;
			FVector PivotHandLocation;
			if (LeftPush.SizeSquared() <= RightPush.SizeSquared())
			{
				Push = RightPush;
				PivotHandLocation = State.RightHandState.Position;
			}
			else
			{
				Push = LeftPush;
				PivotHandLocation = State.LeftHandState.Position;
			}

			const FHandReorientationParams& Params = Config->HandReorientationParams; // +0x1F8
			double Step = FMath::Min(Push.Size() * (double)Params.ReorientationScale, (double)Angle);
			const float LerpOutRange = Params.LerpOutRangeDegrees * 0.017453292f;
			if (Step >= LerpOutRange || Params.LerpOut == 0.f)
			{
				const double PreviousStep = DT * Reorient.HandReorientRate; // +0x5F0
				const float LerpSpeed = Step > PreviousStep ? Params.LerpIn : Params.LerpOut;
				if (LerpSpeed != 0.f)
				{
					Step = (Step - PreviousStep) * (double)FMath::Min(LerpSpeed * DT, 1.f) + PreviousStep;
				}
			}
			else
			{
				Step = Step * (double)(float)(1.0 - Step / LerpOutRange);
			}
			if (Step > UE_SMALL_NUMBER)
			{
				Step = FMath::Min((double)Angle, Step);
				const FQuat DeltaQuat(ReorientAxis, Step);
				State.Rotation = DeltaQuat * State.Rotation;
				// keep the pushing hand where it was: rotate the body around the hand's (pawn-space) location
				State.Position = DeltaQuat.RotateVector(PivotHandLocation) + (State.Position - PivotHandLocation);
			}
			Reorient.HandReorientRate = Step / DT;
			return;
		}

		// no usable axis (up and target nearly opposite): rebuild the rotation from the body axes projected onto the target plane
		const FVector Forward = State.Rotation.GetAxisX();
		const FVector NewForward = (Forward - TargetUp * (Forward | TargetUp)).GetSafeNormal(UE_SMALL_NUMBER, FVector::XAxisVector); // 0x1495cc3a0
		const FVector Right = State.Rotation.GetAxisY();
		const FVector NewRight = (Right - TargetUp * (TargetUp | Right) - NewForward * (Right | NewForward))
			.GetSafeNormal(UE_SMALL_NUMBER, FVector::YAxisVector); // 0x1495cc3b8
		State.Rotation = FQuat(FMatrix(NewForward, NewRight, TargetUp, State.Position)); // 0x141089160
		Reorient.HandReorientRate = 0.0;
		return;
	}

	case TOUCH:
	{
		if (State.BigChinContact.Colliding || State.HandContacts[0].bColliding || State.HandContacts[1].bColliding // +0x580 / +0x868 / +0xAE0
			|| [&State]()
			{
				// shipping copies both contacts (0x145338ca0, right first) and tests the right copy before the left one
				const FHandContactPoint RightContact = State.HandContacts[1];
				const FHandContactPoint LeftContact = State.HandContacts[0];
				return RightContact.bColliding || RightContact.bSliding || RightContact.bSlidePaddling || RightContact.Hit.GetComponent() != nullptr
					|| LeftContact.bColliding || LeftContact.bSliding || LeftContact.bSlidePaddling || LeftContact.Hit.GetComponent() != nullptr;
			}())
		{
			State.bReorientOnTouch = true;
		}
		if (!State.bReorientOnTouch)
		{
			return;
		}
		const FQuat ActorQuat = State.Rotation;
		const FQuat TargetQuat(FRotationMatrix::Make(FQuat(TurnAxis, Angle) * ActorQuat));
		const float Alpha = FMath::Max(FMath::Min(Config->smoothReorientationSpeed * DT / AngleDegrees, 1.0f), 0.0f);
		if (Alpha == 1.0f)
		{
			State.Rotation = FQuat::FindBetween(Up, TargetUp) * State.Rotation; // 0x14109a870
		}
		else
		{
			State.Rotation = FQuat::Slerp(ActorQuat, TargetQuat, Alpha);
		}
		return;
	}

	default: // SNAP
		State.Rotation = FQuat::FindBetween(Up, TargetUp) * State.Rotation;
		return;
	}
}

// 0x1455559d0. The 22284 AVRPawnRotationCalls::ComputeHandReorientationPush as a member.
FVector FA2RollbackGravityMovement::ComputeHandReorientationPush(const FHandReorientationParams& Params, FRollbackHandReorientState& HandState,
	const FVector& HandLocation, bool bHandContact, const FHandContactPoint& Contact, const FTransform& ActorTransform, const FVector& Axis, float DT) const
{
	const FVector HandDirection = HandLocation.GetSafeNormal();
	FVector Push;
	if (HandState.LingerTimer > 0.f)
	{
		// swing of the hand direction since the last step, in world space, projected on the reorientation axis (never negative)
		const FVector Swing = ActorTransform.TransformVector(HandDirection ^ HandState.PreviousHandDirection);
		Push = Axis * FMath::Max(Axis | Swing, 0.0);
	}
	else
	{
		Push = FVector::ZeroVector;
	}
	const bool bTouching = bHandContact || Contact.bSliding || Contact.bSlidePaddling || Contact.Hit.GetComponent() != nullptr; // +0x1F1 / +0x1F2 / +0xD8
	bool bKeepLingering;
	if (Params.bRequireSurfaceContact)
	{
		bKeepLingering = bTouching;
	}
	else
	{
		const double InvDT = 1.0 / DT;
		const double VX = (HandDirection.X - HandState.PreviousHandDirection.X) * InvDT;
		const double VY = (HandDirection.Y - HandState.PreviousHandDirection.Y) * InvDT;
		bKeepLingering = bTouching || VY * VY + VX * VX > (double)Params.MinHorizontalSwimHandSpeed; // compared unsquared
	}
	HandState.LingerTimer = bKeepLingering ? Params.LingerTime : FMath::Max(HandState.LingerTimer - DT, 0.f);
	HandState.PreviousHandDirection = HandDirection;
	return Push;
}

// ---------------------------------------------------------------------------------------------------------------------------------
// Thruster

// vtable slot 2, 0x1455508c0
void FA2RollbackThrusterMovement::Simulate(double DT, double WorldTime, const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config)
{
	if (State.bIsClimbing)
	{
		return;
	}
	const bool bMKB = Input.bIsMKBInput;
	if ((*Config->CfgEnableBrake || bMKB) && (Input.LeftHand.bBrake || Input.RightHand.bBrake))
	{
		float BrakeStrength = *Config->CfgBrakeStrength;
		if (bMKB)
		{
			BrakeStrength *= 2.5f;
		}
		State.Velocity = FMath::VInterpConstantTo(State.QueuedImpulse + State.Velocity, FVector::ZeroVector, (float)DT, BrakeStrength); // 0x1410b4600
	}
	else if (Config->bEnableThrusters && Player->Pawn->BoostComponent->ThrusterDisablingComponents.Num() == 0) // +0x101, +0x1948 -> +0x148
	{
		UpdateThrusters(Input.LeftHand.Thruster, Input.RightHand.Thruster, (float)DT, Input, State, Config);
	}
}

// 0x1455454f0
void FA2RollbackThrusterMovement::UpdateThrusters(float LeftThrust, float RightThrust, float DT, const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config)
{
	if (LeftThrust <= 0.f && RightThrust <= 0.f)
	{
		return;
	}
	// Thrust along each hand's forward axis, weighted by its trigger.
	FVector Direction = FVector::ZeroVector;
	if (LeftThrust > 0.f)
	{
		Direction += LeftThrust * State.GetHandTransform(0, true).GetRotation().RotateVector(FVector::ForwardVector); // 0x14552e0e0, (1, 0, 0) 0x1474132d0
	}
	if (RightThrust > 0.f)
	{
		Direction += RightThrust * State.GetHandTransform(1, true).GetRotation().RotateVector(FVector::ForwardVector);
	}
	Direction = Direction.GetSafeNormal();

	// Strength falls from the begin to the end strength as the speed rises between the two falloff speeds.
	const FVector CurrentVelocity = State.QueuedImpulse + State.Velocity; // +0x10 / +0x450
	const float BeginSpeed = *Config->CfgSmallThrusterBeginSpeedFalloff; // +0x70
	const float EndSpeed = *Config->CfgSmallThrusterEndSpeedFalloff;     // +0x78
	float Strength;
	if (FMath::Abs(BeginSpeed - EndSpeed) >= 0.0001f)
	{
		Strength = FMath::Clamp(((float)CurrentVelocity.Size() - BeginSpeed) / (EndSpeed - BeginSpeed), 0.f, 1.f)
			* (Config->SmallThrusterEndStrength - Config->SmallThrusterBeginStrength) + Config->SmallThrusterBeginStrength; // +0x60 / +0x58
	}
	else
	{
		Strength = Config->SmallThrusterEndStrength;
	}
	FVector Force = FVector::ZeroVector;
	Player->Pawn->BoostComponent->ApplyForce(Force, Direction, Strength, DT); // +0x1050 -> +0x1948, 0x1453639e0

	// Thrusting never pushes past the larger of the current speed and the speed limit.
	float SpeedLimit = State.SpeedLimit; // +0x480
	if (SpeedLimit < 0.f)
	{
		SpeedLimit = Config->MaxThrusterSpeed; // +0x4C
	}
	const float MaxSpeed = (float)FMath::Max(CurrentVelocity.Size(), (double)FMath::Min(Config->MaxThrusterSpeed, SpeedLimit));
	FVector NewVelocity = Force + CurrentVelocity;
	if (NewVelocity.Size() > MaxSpeed)
	{
		NewVelocity = NewVelocity.GetSafeNormal() * MaxSpeed;
	}
	FVector Delta = NewVelocity - CurrentVelocity;
	if (Delta.IsNearlyZero(0.0001f))
	{
		return;
	}
	if (*Config->CfgEnableUpDirThrustersCancelGravity && !Input.bIsMKBInput) // +0x168
	{
		UA2GravityComponent* Gravity = Player->Pawn->GravityComponent; // +0x1A20
		const double UpAmount = FMath::Max(FMath::Min(-(Direction | Gravity->GetGravityDir()), 2.0), 0.0); // 0x1453c6ed0
		if (UpAmount > 0.0)
		{
			Delta -= Gravity->GetGravityImpulse(DT * (float)UpAmount);
		}
	}
	if (Input.bIsMKBInput)
	{
		Delta *= 3.0;
	}
	State.QueuedImpulse += Delta;
}

// ---------------------------------------------------------------------------------------------------------------------------------
// Turn

// vtable slot 2, 0x145550a10
void FA2RollbackTurnMovement::Simulate(double DT, double WorldTime, const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config)
{
	if (Input.bIsMKBInput || FMath::Abs(Input.TurnX) >= Config->Float028)
	{
		const double Angle = Config->Float02C * DT * Input.TurnX;
		if (Angle != 0.0)
		{
			// Yaw around the pawn's own up axis: FQuat::Exp of the half-angle rotation vector (0x141099e20).
			const FVector Up = State.Rotation.RotateVector(FVector::UpVector);
			const FQuat HalfAngleAxis(Angle * Up.X * 0.5, Angle * Up.Y * 0.5, Angle * Up.Z * 0.5, 0.0);
			State.Rotation = HalfAngleAxis.Exp() * State.Rotation;
		}
	}
}

// ---------------------------------------------------------------------------------------------------------------------------------
// Big chin

// vtable slot 2, 0x14554fc60
void FA2RollbackBigChinMovement::Simulate(double DT, double WorldTime, const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config)
{
	if (!State.BigChinContact.Colliding)
	{
		State.bWasBigChinLookAheadHit = false;
	}
	State.bWasBigChinColliding = State.BigChinContact.Colliding;
	State.BigChinContact.Colliding = false;
	SweepBigChin(State, Config);
	if (State.BigChinContact.Colliding)
	{
		ResolveBigChinHit((float)DT, State, Config);
	}
}

// 0x1455271e0. The CL 31419 form of the 22284 AVRPawn::UpdateSoccerChin (0x1454E0920) on the rollback state.
void FA2RollbackBigChinMovement::SweepBigChin(FRollbackPlayerState& State, const URollbackPlayerConfig* Config)
{
	const FVector GravityDir = Player->Pawn->GravityComponent->GetGravityDir(); // 0x1453c6ed0 (+0x1050 -> +0x1A20)
	const FVector Start = State.Position; // +0x1D8
	const float TraceLength = *Config->CfgBigChinDistance + *Config->CfgBigChinDistance; // +0x38
	const FVector End = GravityDir * (double)TraceLength + Start;
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(Player->Pawn);
	TArray<FHitResult> OutHits;
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic));  // 0x1438c3a90(0)
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldDynamic)); // 0x1438c3a90(1)
	const bool bHit = UKismetSystemLibrary::LineTraceMultiForObjects(Player->GetWorld(), Start, End, ObjectTypes, true, ActorsToIgnore,
		EDrawDebugTrace::None, OutHits, true, FLinearColor::Red, FLinearColor::Green, 5.0f);
	FHitResult& FloorHit = State.BigChinContact.Hit; // +0x488
	FloorHit = FindBigChinFloorHit(OutHits, Config); // 0x14552ec10
	if (!FloorHit.HasValidHitObjectHandle()) // 0x1438d4de0 on +0x540
	{
		State.CurrentBigChinDistance = *Config->CfgBigChinDistance; // +0x58C
		return;
	}

	const double HeadHeight = (State.PreviousHeadLocation - FloorHit.ImpactPoint) | FloorHit.ImpactNormal; // +0x468
	if (HeadHeight <= (double)State.CurrentBigChinDistance && FloorHit.Distance <= *Config->CfgBigChinDistance)
	{
		FloorHit.Distance = FMath::Max(FloorHit.Distance, (float)HeadHeight); // maxss
	}

	if (State.bWasBigChinColliding && !State.bWasBigChinLookAheadHit) // +0x588 / +0x589
	{
		if (!bHit)
		{
			State.CurrentBigChinDistance = *Config->CfgBigChinDistance;
			return;
		}
	}
	else
	{
		if (!bHit)
		{
			State.CurrentBigChinDistance = *Config->CfgBigChinDistance;
			return;
		}
		if (!(*Config->CfgBigChinDistance < FloorHit.Distance))
		{
			const double FloorUpAlignment = -(GravityDir | FloorHit.ImpactNormal);
			if (FloorUpAlignment < 0.99000001)
			{
				// not on a flat floor: trace again, a quarter second of velocity ahead
				const FVector VelocityDirection = State.Velocity.GetSafeNormal(); // +0x450
				const double Speed = State.Velocity.Size();
				const FVector AheadStart = VelocityDirection * Speed * 0.25 + Start;
				const float AheadLength = (float)((double)TraceLength + (double)TraceLength);
				TArray<FHitResult> AheadHits;
				bool bLookAheadFloor = false;
				if (UKismetSystemLibrary::LineTraceMultiForObjects(Player->GetWorld(), Start, GravityDir * (double)AheadLength + AheadStart, ObjectTypes, true,
					ActorsToIgnore, EDrawDebugTrace::None, AheadHits, true, FLinearColor::Red, FLinearColor::Green, 5.0f))
				{
					const FHitResult AheadHit = FindBigChinFloorHit(AheadHits, Config);
					if (!AheadHit.HasValidHitObjectHandle())
					{
						bLookAheadFloor = true; // keep the current floor hit
					}
					else
					{
						const float ChinDistance = *Config->CfgBigChinDistance;
						if (AheadHit.Distance <= ChinDistance || FVector::Dist(AheadHit.ImpactPoint, AheadStart) <= (double)ChinDistance)
						{
							State.bWasBigChinLookAheadHit = true;
							FloorHit = AheadHit;
							bLookAheadFloor = true;
						}
						else if (AheadHit.Distance <= ChinDistance + 10.0f)
						{
							FloorHit = AheadHit;
							FloorHit.Distance = *Config->CfgBigChinDistance;
							bLookAheadFloor = true;
						}
					}
				}
				if (!bLookAheadFloor)
				{
					// falling off the edge: no chin contact this step
					State.BigChinContact.Colliding = false;
					State.bWasBigChinColliding = false;
					State.bWasBigChinLookAheadHit = false;
					return;
				}
			}
			else
			{
				State.bWasBigChinLookAheadHit = false;
			}
		}
	}

	float FloorDistance = FloorHit.Distance;
	if (FloorDistance > State.CurrentBigChinDistance)
	{
		if (FloorDistance <= *Config->CfgBigChinDistance)
		{
			State.CurrentBigChinDistance = FloorDistance;
			State.BigChinContact.Colliding = true; // +0x580
			return;
		}
		State.CurrentBigChinDistance = *Config->CfgBigChinDistance;
		return;
	}
	const float MinFloorDistance = Player->RootCollision->GetScaledSphereRadius() * 2.5f; // +0x1000
	if (FloorDistance < MinFloorDistance)
	{
		FloorDistance = MinFloorDistance;
	}
	State.CurrentBigChinDistance = FloorDistance;
	State.BigChinContact.Colliding = true;
}

// 0x1455306b0. The CL 31419 form of the 22284 AVRPawn::UpdateSoccerChinLowerBody (0x1454EE540).
void FA2RollbackBigChinMovement::ResolveBigChinHit(float DT, FRollbackPlayerState& State, const URollbackPlayerConfig* Config)
{
	const FVector FloorNormal = State.BigChinContact.Hit.ImpactNormal; // +0x4E0
	const FVector GravityDir = Player->Pawn->GravityComponent->GetGravityDir();
	const double IntoFloorSpeed = FloorNormal | State.Velocity;
	if (IntoFloorSpeed < 0.0)
	{
		State.Velocity -= FloorNormal * IntoFloorSpeed;
		State.ProjectionBoostLastPushOffVector = FVector::ZeroVector; // +0xBA0
	}
	const float FrictionStrength = FMath::Min(State.PaddlingSettings[1].FrictionStrength, State.PaddlingSettings[0].FrictionStrength); // fminf(+0x644, +0x608)
	const double UpAlignment = -(GravityDir | FloorNormal);
	if (Config->Bool048) // +0x48
	{
		const UPhysicalMaterial* Material = FA2RollbackPaddleMovement::GetHitPhysicalMaterial(State.BigChinContact.Hit); // 0x14552e650
		if (Material != nullptr && Material->Friction >= 1.0f && FrictionStrength > 0.0000000099999999f)
		{
			State.Velocity += ComputeSlidingFriction(DT, State.Velocity, (float)-IntoFloorSpeed, FrictionStrength, Config); // 0x145526ce0
			return;
		}
	}
	const double Speed = State.Velocity.Size();
	if (Speed < (double)Config->Float040 && UpAlignment > 0.99000001) // +0x40
	{
		const FVector Friction = ComputeSlidingFriction(DT, State.Velocity, -1.0f, Config->Float044, Config); // +0x44
		const double Scale = 1.0 / FMath::Max((double)DT * Speed, 1.0);
		State.Velocity += Friction * Scale;
		if (State.Velocity.SizeSquared() < 10000.0)
		{
			const float ChinDistance = State.CurrentBigChinDistance; // +0x58C
			if (FMath::Abs(ChinDistance - *Config->CfgBigChinDistance) > 5.0f)
			{
				float NewChinDistance = *Config->CfgBigChinDistance - 1.0f;
				const float Remaining = NewChinDistance - ChinDistance;
				if (Remaining * Remaining >= 0.0000000099999999f)
				{
					NewChinDistance = FMath::Max(FMath::Min(DT * 10.0f, Remaining), -(DT * 10.0f)) + ChinDistance;
				}
				const float Step = NewChinDistance - ChinDistance;
				FHitResult Hit;
				Player->MoveRoot(Hit, -(GravityDir * (double)Step)); // 0x14552a650
			}
		}
	}
}

// 0x14552ec10. The 22284 AVRPawn::FindSoccerChinFloorHit (0x1454EC0F0) with the config distance.
FHitResult FA2RollbackBigChinMovement::FindBigChinFloorHit(const TArray<FHitResult>& Hits, const URollbackPlayerConfig* Config) const
{
	FHitResult Result; // 0x1432dff10
	float BestDistance = *Config->CfgBigChinDistance + *Config->CfgBigChinDistance;
	for (const FHitResult Hit : Hits)
	{
		if (Hit.GetComponent() != nullptr && Cast<UStaticMeshComponent>(Hit.GetComponent()) != nullptr)
		{
			// slot 180 (+0x5A0) = GetCollisionObjectType, +0x293 = CanCharacterStepUpOn
			if ((Hit.GetComponent()->GetCollisionObjectType() != ECC_WorldDynamic || Hit.GetComponent()->CanCharacterStepUpOn == ECB_Owner)
				&& (Hit.GetComponent()->GetCollisionObjectType() != ECC_WorldStatic || Hit.GetComponent()->CanCharacterStepUpOn != ECB_No)
				&& Hit.Distance <= BestDistance)
			{
				BestDistance = Hit.Distance;
				Result = Hit;
			}
		}
	}
	return Result;
}

// 0x145526ce0
FVector FA2RollbackBigChinMovement::ComputeSlidingFriction(float DT, const FVector& Velocity, float NormalForce, float FrictionStrength, const URollbackPlayerConfig* Config) const
{
	float Deceleration = FMath::Max(FMath::Min(*Config->CfgSlidingNormalForceMax, NormalForce), *Config->CfgSlidingNormalForceMin) * FrictionStrength * DT; // +0xC8 / +0xC0
	const double Speed = Velocity.Size();
	if ((double)Deceleration > Speed)
	{
		Deceleration = (float)Speed;
	}
	return Velocity.GetSafeNormal() * (double)-Deceleration;
}

// ---------------------------------------------------------------------------------------------------------------------------------
// Paddle

// vtable slot 1, 0x145531810
void FA2RollbackPaddleMovement::Init(UA2RollbackPlayer* InPlayer, FRollbackPlayerState& State)
{
	Player = InPlayer;
	ResetHandContacts(State);
}

// 0x14554b000
void FA2RollbackPaddleMovement::ResetHandContacts(FRollbackPlayerState& State)
{
	Player->RightHandCollision->SetWorldLocation(State.Position); // +0x1008
	State.RightHandCollisionPos = State.Position;
	Player->LeftHandCollision->SetWorldLocation(State.Position);  // +0x1010
	State.LeftHandCollisionPos = State.Position;
	for (FHandContactPoint& Contact : State.HandContacts)
	{
		Contact.Hit = FHitResult();
		Contact.PreviousHit = FHitResult();
		Contact.PreviousHit.bBlockingHit = false;
		Contact.bColliding = false;
		Contact.bSliding = false;
		Contact.bSlidePaddling = false;
		Contact.bCarving = false;
		Contact.CarvingStartTime = 0.0;
		Contact.HandSweepVelocity = FVector::ZeroVector;
		Contact.ContactTime = 0.f;
	}
}

// vtable slot 2, 0x145550670
void FA2RollbackPaddleMovement::Simulate(double DT, double WorldTime, const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config)
{
	const float DeltaSeconds = (float)DT;
	State.DisableMagnetHandsTimer = State.DisableMagnetHandsTimer <= 0.f ? 0.f : State.DisableMagnetHandsTimer - DeltaSeconds; // +0xB98
	State.SlipperyHandsTimer = State.SlipperyHandsTimer > 0.f ? State.SlipperyHandsTimer - DeltaSeconds : 0.f;                 // +0xB9C

	UpdatePaddling(DeltaSeconds, WorldTime, Input, State, Config, State.PendingHeadMoveDelta);

	if (Player->Pawn->Bool1752 || State.HandContacts[1].bColliding || State.HandContacts[0].bColliding)
	{
		State.TimeSinceGotFullPushOffSpeed += DeltaSeconds; // +0xBC0
		State.timeSinceFloating += DeltaSeconds;            // +0xBC4
	}
	else
	{
		State.timeSinceFloating = 0.f;
		State.TimeSinceGotFullPushOffSpeed += DeltaSeconds;
		if (State.TimeSinceGotFullPushOffSpeed > *Config->CfgPushOffMomentumGainCooldown // +0x178
			|| State.Velocity.Size() < State.currentPushOffMomentum.Size())
		{
			State.TimeSinceGotFullPushOffSpeed = 0.f;
			State.currentPushOffMomentum = State.Velocity;  // +0xB68
			State.startingPushOffMomentum = State.Velocity; // +0xB80
		}
	}
	State.LeftHandCollisionPos = Player->LeftHandCollision->GetComponentLocation();   // +0x1010
	State.RightHandCollisionPos = Player->RightHandCollision->GetComponentLocation(); // +0x1008
}

// 0x14553f760. The CL 31419 form of the 22284 AVRPawn::UpdateHandCollisions (pawn fields moved into State / Config / PaddlingSettings).
void FA2RollbackPaddleMovement::UpdatePaddling(float DT, double WorldTime, const FRollbackPlayerInputs& Input, FRollbackPlayerState& State,
	const URollbackPlayerConfig* Config, const FVector& MoveDelta)
{
	using namespace A2RollbackPaddle;
	using AVRPawnSlide::FacingImpactNormal;
	AVRPawn* Pawn = Player->Pawn;                          // +0x1050
	UA2GravityComponent* Gravity = Pawn->GravityComponent; // +0x1A20
	const bool bPawnFlag = Pawn->Bool1752;                 // +0x1752 (keeps the slide / push-off code out, like 22284 bClimbing)

	// ---- prologue: hand collision targets (right first) moved by this step's root move ----
	FTransform HandTargetTransforms[2];
	HandTargetTransforms[1] = GetHandCollisionTransform(State, 1, true); // 0x14552ddd0
	HandTargetTransforms[1].AddToTranslation(MoveDelta);
	HandTargetTransforms[0] = GetHandCollisionTransform(State, 0, true);
	HandTargetTransforms[0].AddToTranslation(MoveDelta);
	FVector HandTargets[2] = { HandTargetTransforms[0].GetTranslation(), HandTargetTransforms[1].GetTranslation() };
	USphereComponent* const HandCollisions[2] = { Player->LeftHandCollision, Player->RightHandCollision }; // +0x1010 / +0x1008
	FSafeMoveUtil* const HandMoveUtils[2] = { &Player->LeftHandMoveUtil, &Player->RightHandMoveUtil };   // +0x1018 / +0x1030
	const FVector HandStartLocations[2] = { HandCollisions[0]->GetComponentLocation(), HandCollisions[1]->GetComponentLocation() };
	const FQuat HandStartQuats[2] = { HandCollisions[0]->GetComponentQuat(), HandCollisions[1]->GetComponentQuat() };
	FHandContactPoint PrevContacts[2]; // contact snapshots taken before each sweep
	bool bPushedOff = false;
	BuildPaddlingSettings(Input, State, Config); // 0x145556270

	FVector HandCorrection[2] = { FVector::ZeroVector, FVector::ZeroVector };
	int32 CorrectingHandCount = 0;
	int32 SlidingHandCount = 0;
	const double InvDT = 1.0 / DT;
	const double DTd = DT;

	// ---- loop 1: sweep each hand, push-off, hand correction ----
	for (int32 Hand = 0; Hand < 2; ++Hand)
	{
		USphereComponent* HandCollision = HandCollisions[Hand];
		FHandContactPoint& Contact = State.HandContacts[Hand];
		const FPaddlingSettings& Settings = State.PaddlingSettings[Hand];
		const FHandContactPoint& Prev = PrevContacts[Hand];

		// zero-g: a sliding hand pushes the head off the surface
		if (Gravity->IsZeroG() && Contact.bSliding && Contact.Hit.Time < 1.f)
		{
			State.QueuedImpulse += Contact.Hit.Normal * DTd * -2000.0;
		}
		Contact.HandSweepVelocity = (HandTargets[Hand] - HandCollision->GetComponentLocation()) * InvDT;
		UpdateHandContactState(Input, State, Config, Hand); // 0x145555da0
		if (Settings.bZeroGSlideLimit && State.Velocity.Size() >= Config->Float1DC
			&& (State.Velocity - Contact.HandSweepVelocity).Size() < Config->Float1E0 && Contact.bSliding && Contact.bColliding)
		{
			State.AddImpulse(-(Contact.Hit.Normal * DTd * (double)Config->Float1E4), false); // 0x145522e90
		}
		PrevContacts[Hand] = Contact;

		FHitResult SweepHit;
		FHitResult SweepSecondaryHit;
		SweepHandCollision(State, Config, HandCollision, *HandMoveUtils[Hand], Hand, DT, HandTargetTransforms[Hand], SweepHit, SweepSecondaryHit); // 0x145537890
		Contact.SideAssistScale = 0.f;

		// magnet-hand side assist (zero-g, hand free, grip held without a grabbable)
		if (Gravity->IsZeroG() && !Contact.bColliding && Settings.bMagnetHand && !Contact.bGrabResetPending && State.DisableMagnetHandsTimer <= 0.f)
		{
			const FTransform HandTransform = State.GetHandTransform(Hand, true); // 0x14552e0e0
			const FRollbackPlayerGrabberState& Grabber = Hand == 1 ? State.RightGrabber : State.LeftGrabber;
			if (Grabber.CurrentGrabbable == nullptr)
			{
				TrySideHandAssist(State, Config, HandTransform, DT, Contact.SideAssistScale); // 0x1455372a0
			}
		}

		// push-off when the hand leaves a surface it was paddling on
		if (Settings.bEasyPaddleSpeedGain || Settings.Float18 < 1.0f)
		{
			const bool bLeftSurface = Prev.bColliding && !Contact.bColliding && Prev.bSlidePaddling;
			const bool bStoppedPaddling = Prev.bColliding && Prev.bSlidePaddling && !Contact.bSlidePaddling;
			if (!Prev.bCarving && (bLeftSurface || (bStoppedPaddling && !Settings.Byte0E)))
			{
				FVector PushOffDelta;
				if (Player->Byte0A8) // +0xA8: the pawn's samplers (+0x7B8 / +0x7F8)
				{
					PushOffDelta = Pawn->VelocitySampler720.GetAverage(PushOffSampleWindow) - Pawn->VelocitySampler760.GetAverage(PushOffSampleWindow); // 0x14556c490
				}
				else
				{
					PushOffDelta = State.HeadVelTracker.GetAverageVelocity(PushOffSampleCount) - State.HMDVelTracker.GetAverageVelocity(PushOffSampleCount); // 0x1454f6310
				}
				State.SetVelocity(ComputePushOffVelocity(State, Config, PushOffDelta), false); // 0x145527c40, 0x14554eb90
				bPushedOff = true;
			}
		}

		if (!Contact.bColliding)
		{
			continue;
		}

		// contact normal facing the hand, palm rotational velocity
		const FVector ContactNormal = FacingImpactNormal(Contact.Hit);
		const FTransform HandTransform = HandCollision->GetComponentTransform();
		FVector RotVel = FVector::ZeroVector;
		if (Settings.bPalmCollision && IsHandMovingAlongSurface(Input, State, Hand, ContactNormal)) // 0x1455301b0
		{
			const FQuat HandQuat = HandTransform.GetRotation();
			const FVector PalmOffset = HandQuat.UnrotateVector(ContactNormal) * HandSphereRadius;
			RotVel = (HandQuat.RotateVector(PalmOffset) - HandStartQuats[Hand].RotateVector(PalmOffset)) * (1.0 / (double)HandRotVelDivisor);
			const double NormalPart = FacingImpactNormal(Contact.Hit) | RotVel;
			RotVel -= FacingImpactNormal(Contact.Hit) * NormalPart; // 0x14552e580
		}

		const FVector HandLocation = HandTransform.GetLocation();
		if (Prev.bColliding && Contact.bSliding && Contact.bSlidePaddling && FMath::Abs(Input.TurnX) < Config->Float028) // +0x1AC, Config +0x28
		{
			// paddling: keep the hand on the surface, limit the along-velocity part
			const FVector A = (HandLocation - HandTargets[Hand]) + ContactNormal * (RotVel | ContactNormal);
			FVector B = ((State.Velocity * DTd + HandStartLocations[Hand]) - HandTargets[Hand]) + RotVel;
			B -= ContactNormal * (ContactNormal | B);
			const FVector VelP = State.Velocity - ContactNormal * (ContactNormal | State.Velocity);
			const FVector Dir = VelP.GetSafeNormal();
			const FVector VelPdt = VelP * DTd;
			const float Factor = Settings.bEasyPaddleSpeedGain ? 0.3f : 0.4f;
			FVector Along = Dir * (Dir | B);
			FVector Perp = B - Along;
			if (Contact.bCarving)
			{
				const float CarveScale = (float)(FMath::Sqrt(VelP.SizeSquared()) * (1.0 / 420.0));
				if (CarveScale > 1.0f)
				{
					const double AlongSize = Along.Size();
					if (AlongSize > UE_SMALL_NUMBER)
					{
						const double VelPdtSize = VelPdt.Size();
						if (VelPdtSize > UE_SMALL_NUMBER)
						{
							const double PerpSize = FMath::Sqrt(Perp.SizeSquared());
							const float PerpSizeF = (float)PerpSize;
							const float Ratio = (float)(PerpSize / AlongSize * VelPdtSize);
							const float NewPerpSize = FMath::Max(FMath::Min(PerpSizeF * CarveScale, Ratio), PerpSizeF);
							Perp = Perp.GetSafeNormal() * (double)NewPerpSize;
						}
					}
				}
			}
			const double FactorD = (double)Factor;
			if (Along.Size() > VelPdt.Size() * FactorD && (Along | Dir) > 0.0)
			{
				Along -= VelPdt * FactorD;
			}
			else if ((Along | Dir) > 0.0)
			{
				Along = FVector::ZeroVector;
			}
			const double Scale = (double)PaddleCorrectionScale; // 0x1496fa214
			HandCorrection[Hand] += A + Along * Scale + Perp * Scale;
		}
		else if (Prev.bColliding && !Contact.bSliding)
		{
			HandCorrection[Hand] += HandStartLocations[Hand] - HandTargets[Hand];
		}
		else
		{
			HandCorrection[Hand] += RotVel;
			HandCorrection[Hand] += HandCollision->GetComponentLocation() - HandTargets[Hand];
		}
		++CorrectingHandCount;
		if (Contact.bSliding)
		{
			++SlidingHandCount;
		}
	}

	// ---- root move ----
	FVector Correction = FVector::ZeroVector;
	if (CorrectingHandCount != 0)
	{
		const double InvCount = 1.0 / (double)CorrectingHandCount;
		Correction.X = (HandCorrection[1].X + HandCorrection[0].X) * InvCount;
		Correction.Y = (HandCorrection[1].Y + HandCorrection[0].Y) * InvCount;
		Correction.Z = (HandCorrection[1].Z + HandCorrection[0].Z) * InvCount;
	}
	FHitResult RootHit;
	Player->MoveRoot(RootHit, Correction + MoveDelta); // 0x14552a650

	// ---- loop 2: re-sweep the hands from their start after the root move ----
	HandTargetTransforms[1] = GetHandCollisionTransform(State, 1, true);
	HandTargetTransforms[0] = GetHandCollisionTransform(State, 0, true);
	HandTargets[0] = HandTargetTransforms[0].GetTranslation();
	HandTargets[1] = HandTargetTransforms[1].GetTranslation();
	for (int32 Hand = 0; Hand < 2; ++Hand)
	{
		FHandContactPoint& Contact = State.HandContacts[Hand];
		USphereComponent* HandCollision = HandCollisions[Hand];
		if (Contact.bSlidePaddling || FVector::Dist(HandCollision->GetComponentLocation(), HandTargets[Hand]) >= 1e-4f)
		{
			const FHandContactPoint LoopOneContact = Contact;
			Contact = PrevContacts[Hand];
			FHitResult SweepHit;
			FHitResult SweepSecondaryHit;
			HandCollision->SetWorldLocation(HandStartLocations[Hand], false, nullptr, ETeleportType::None); // 0x1437e1670
			SweepHandCollision(State, Config, HandCollision, *HandMoveUtils[Hand], Hand, DT, HandTargetTransforms[Hand], SweepHit, SweepSecondaryHit);
			UpdateStuckHandRecovery(State, Config, Hand, HandTargetTransforms[Hand], SweepHit); // 0x145531010
			if (SweepHit.Time >= 1.f || LoopOneContact.PreviousHit.Time < 1.f)
			{
				Contact = LoopOneContact;
			}
		}
	}

	// ---- velocity samplers ----
	FVector RootVelocity;
	if (Player->Byte0A8)
	{
		Pawn->VelocitySampler720.AddSample(DT, (float)Player->GetWorld()->TimeSeconds, State.Position); // 0x145595060
		const FVector HeadSamplePosition = Pawn->VelocitySampler760.LastPosition + State.Rotation.RotateVector(Input.HMDDelta); // 0x141065c40
		Pawn->VelocitySampler760.AddSample(DT, (float)Player->GetWorld()->TimeSeconds, HeadSamplePosition);
		RootVelocity = Pawn->VelocitySampler720.GetAverage(PushOffSampleWindow);
	}
	else
	{
		State.HeadVelTracker.AddDelta(State.Position - State.PreviousHeadLocation); // 0x145519010
		State.HMDVelTracker.AddDelta(State.Rotation.RotateVector(Input.HMDDelta));
		RootVelocity = State.HeadVelTracker.GetAverageVelocity(PushOffSampleCount);
	}
	const auto HeadVelocity = [&]() -> FVector
	{
		return Player->Byte0A8 ? Pawn->VelocitySampler760.GetAverage(PushOffSampleWindow) : State.HMDVelTracker.GetAverageVelocity(PushOffSampleCount);
	};

	// ---- root velocity minus head motion (only its carve-normal part while carving) ----
	bool bCarvingHand = false;
	if (CorrectingHandCount > 0 && (State.HandContacts[0].bCarving || State.HandContacts[1].bCarving))
	{
		bCarvingHand = true;
		FVector CarveNormal = FVector::ZeroVector;
		for (int32 Hand = 0; Hand < 2; ++Hand)
		{
			const FHandContactPoint& Contact = State.HandContacts[Hand];
			if (Contact.bColliding && Contact.bCarving)
			{
				CarveNormal = FacingImpactNormal(Contact.Hit);
				break;
			}
		}
		const double NormalPart = CarveNormal | HeadVelocity();
		if (NormalPart > 0.0)
		{
			RootVelocity -= CarveNormal * NormalPart;
		}
		else
		{
			float GravityScale = 0.f;
			if (!Gravity->IsZeroG())
			{
				const FVector GravityDir = Gravity->GetGravityDir(); // 0x1453c6ed0
				const double Facing = FMath::Max(FMath::Min(CarveNormal | -GravityDir, 1.0), 0.0);
				GravityScale = 1.f - FMath::Max(FMath::Min((float)Facing * 2.5f, 1.f), 0.f);
			}
			RootVelocity -= (CarveNormal * NormalPart) * (double)GravityScale;
		}
	}
	else
	{
		RootVelocity -= HeadVelocity();
	}

	bool bAllHandsSliding = false;
	if (CorrectingHandCount > 0)
	{
		// gravity into the push-off momentum, skipped while a hand slide-paddles without carving
		if (!(State.HandContacts[0].bSlidePaddling || State.HandContacts[1].bSlidePaddling) || bCarvingHand)
		{
			FVector GravityImpulse = Gravity->GetGravityImpulse(DT);
			for (int32 Hand = 0; Hand < 2; ++Hand)
			{
				const FHandContactPoint& Contact = State.HandContacts[Hand];
				if (Contact.bColliding)
				{
					const FVector Normal = FacingImpactNormal(Contact.Hit);
					GravityImpulse -= Normal * (GravityImpulse | Normal);
				}
			}
			const FVector NewMomentum = GravityImpulse + State.currentPushOffMomentum;
			if (NewMomentum.Size() > State.currentPushOffMomentum.Size())
			{
				State.currentPushOffMomentum = NewMomentum;
			}
		}
		bAllHandsSliding = CorrectingHandCount == SlidingHandCount;
	}
	else if (bPushedOff && bPushOffWithoutHandContact) // 0x149d7c784
	{
		State.SetVelocity(ComputePushOffVelocity(State, Config, RootVelocity), false); // inlined 0x14554eb90
	}
	if (!bAllHandsSliding && CorrectingHandCount > 0 && !bPawnFlag)
	{
		DecayPushOffMomentum(Input, State, Config, DT, State.HeadVelTracker.GetLatestVelocity() * DTd); // 0x145546280, 0x1454f8900
	}
	UpdateFrictionClimb(State, Config, DT); // 0x145523210

	// ---- loop 3: contact timers, grab reset, slide solver, outputs, haptics ----
	const double CorrectionSizeSquared = Correction.SizeSquared();
	for (int32 Hand = 0; Hand < 2; ++Hand)
	{
		FHandContactPoint& Contact = State.HandContacts[Hand];
		const FPaddlingSettings& Settings = State.PaddlingSettings[Hand];
		if (!Contact.bColliding || !Contact.bCarving)
		{
			Contact.CarveOverTurnTime = 0.0;
		}
		if (!Contact.bColliding)
		{
			Contact.ContactTime = 0.f;
			Contact.LastFreeHandLocation = GetHandCollisionTransform(State, Hand, false).GetTranslation();
			Contact.SlideTime = 0.f;
		}
		else
		{
			Contact.ContactTime += DT;
			const FVector ContactNormal = FacingImpactNormal(Contact.Hit);
			// hand sweep velocity split at the contact plane (read by the sliding friction)
			const double HandNormalSpeed = Contact.HandSweepVelocity | ContactNormal;
			const float HandIntoSurfaceSpeed = (float)-HandNormalSpeed;
			const FVector HandTangentVelocity = Contact.HandSweepVelocity - ContactNormal * HandNormalSpeed;

			// grab reset: a magnet hand remembers where it touched down
			const UPhysicalMaterial* ContactMaterial = nullptr;
			if (Settings.bMagnetHand && State.DisableMagnetHandsTimer <= 0.f
				&& !((ContactMaterial = GetHitPhysicalMaterial(Contact.Hit)) != nullptr && ContactMaterial->Friction <= 0.f))
			{
				if (Contact.GrabResetVector.Size() < UE_SMALL_NUMBER)
				{
					Contact.GrabResetVector = GetHandCollisionTransform(State, Hand, false).GetTranslation();
					if (State.CurrentClimber >= 0)
					{
						const FRollbackPlayerGrabberState& Climber = State.CurrentClimber == 1 ? State.RightGrabber : State.LeftGrabber;
						if (Climber.CurrentGrabbable != nullptr && Climber.CurrentGrabbable->GetOwner()->IsA(APawn::StaticClass()))
						{
							URollbackGrabberRef* ClimberRef = State.CurrentClimber == 0 ? Player->LeftGrabberRef.Get()
								: State.CurrentClimber == 1 ? Player->RightGrabberRef.Get() : nullptr;
							ClimberRef->ForceRelease(false); // inlined: GrabbingMovement.ReleaseGrab 0x145554e00
						}
					}
				}
				Contact.SlideTime += DT;
				const double RootSpeed = RootVelocity.Size();
				const double NormalSpeed = ContactNormal | RootVelocity;
				const bool bPushingAway = (RootSpeed > (double)Settings.GrabResetMinSpeed && NormalSpeed > (double)Settings.GrabResetFastNormalSpeed)
					|| NormalSpeed > (double)Settings.GrabResetNormalSpeed;
				const FVector HandLocation = GetHandCollisionTransform(State, Hand, false).GetTranslation();
				const bool bMovedAway = (float)(Contact.GrabResetVector - HandLocation).Size() > Settings.GrabResetDistance;
				const float SurfaceAngle = GetHandContactSurfaceAngle(State, Hand); // 0x14552e010
				if ((!Gravity->IsZeroG() && SurfaceAngle > HandSlideMaxSurfaceAngle) || (bPushingAway && bMovedAway))
				{
					Contact.bGrabResetPending = true;
				}
			}

			if (!Contact.bSliding && !bPawnFlag)
			{
				// not sliding: push off with the root velocity, or stop
				const double RootSpeed = RootVelocity.Size();
				if (RootSpeed <= (double)ClimbMomentumKeepSpeed)
				{
					State.SetVelocity(FVector::ZeroVector, false); // 0x14554eb90
				}
				else
				{
					State.SetVelocity(ComputePushOffVelocity(State, Config, RootVelocity.GetSafeNormal() * RootSpeed * (double)HandReleasePushOffScale), false);
				}
			}
			else if (bAllHandsSliding && !bPawnFlag)
			{
				// ---- sliding solver ----
				// (a) the previous sweep hit still blocks: drop the velocity part going into it
				if (Contact.PreviousHit.Time < 1.f)
				{
					const FVector PrevNormal = FacingImpactNormal(Contact.PreviousHit);
					const double PrevNormalSpeed = PrevNormal | State.Velocity;
					if (!((float)PrevNormalSpeed > 0.f))
					{
						State.Velocity -= PrevNormal * PrevNormalSpeed;
					}
				}

				// (b) split the velocity at the contact normal
				float NormalSpeed = (float)(ContactNormal | State.Velocity);
				FVector NormalVelocity = ContactNormal * (double)NormalSpeed;
				FVector TangentVelocity = State.Velocity - NormalVelocity;

				// (c) a fresh contact on an overhang keeps the last push-off speed for 0.8 s
				if (!Gravity->IsZeroG())
				{
					const FVector NormalDir = ContactNormal.GetSafeNormal();
					const FVector GravityDir = Gravity->GetGravityDir().GetSafeNormal();
					const float NormalGravityAngle = (float)FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(GravityDir | NormalDir, -1.0, 1.0)));
					const FVector VelocityDir = State.Velocity.GetSafeNormal();
					const double VelocityNormalAngle = FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(VelocityDir | ContactNormal.GetSafeNormal(), -1.0, 1.0)));
					if (!PrevContacts[Hand].bColliding
						&& TangentVelocity.Size() < State.ProjectionBoostLastPushOffVector.Size()
						&& NormalGravityAngle > 145.f
						&& VelocityNormalAngle < 120.0
						&& State.ProjectionBoostLastPushOffTime - WorldTime > (double)-0.8f
						&& TangentVelocity.Size() > 400.0)
					{
						TangentVelocity = TangentVelocity.GetSafeNormal() * State.ProjectionBoostLastPushOffVector.Size();
					}
				}

				// (d) friction strength for this contact
				float FrictionStrength = Settings.FrictionStrength;
				bool bApplyFriction = Settings.bGrabFriction;
				if (Settings.Byte0C && FrictionStrength > 0.f)
				{
					FrictionStrength = ComputeSurfaceFrictionStrength(Input, State, Config, FrictionStrength, Hand); // 0x145523510
				}
				if (!State.bFrictionClimbActive && Settings.bMagnetHand && !IsHandSlideAllowed(State, Config, Hand)) // inlined 0x145526e30
				{
					// magnet hand that may not slide: friction falls from MagnetHandFrictionMax as the surface tilts past 45 deg
					const float Alpha = (GetHandContactSurfaceAngle(State, Hand) - HandSlideMaxSurfaceAngle) / (90.f - HandSlideMaxSurfaceAngle);
					const float Ramp = Alpha * (MagnetHandFrictionMax - MagnetHandFrictionMin) + MagnetHandFrictionMin;
					const float Clamped = Ramp >= MagnetHandFrictionMin ? FMath::Min(Ramp, MagnetHandFrictionMax) : MagnetHandFrictionMin;
					FrictionStrength = State.DisableMagnetHandsTimer > 0.f ? 0.f : MagnetHandFrictionMax - Clamped;
				}

				// (e) floor friction while slow on an upward-facing surface (or in zero-g)
				const double TangentSpeed = TangentVelocity.Size();
				if (TangentSpeed < (double)Config->Float040 && !Contact.bSlidePaddling)
				{
					const FVector GravityDir = Gravity->GetGravityDir();
					const float UpFacing = FMath::Max(FMath::Min((float)-(ContactNormal | GravityDir), 1.f), 0.f);
					if (UpFacing > 0.99f || Gravity->IsZeroG())
					{
						const float FloorFriction = Config->Float044 / (float)FMath::Max((double)DT * TangentSpeed, 1.0);
						if (FloorFriction > FrictionStrength)
						{
							FrictionStrength = FloorFriction;
							bApplyFriction = true;
						}
					}
				}

				// (f) sliding friction from the hand's push into the surface (inlined 22284 0x145526ce0)
				if (HandIntoSurfaceSpeed > 0.f || bApplyFriction)
				{
					float Friction = FMath::Max(FMath::Min(*Config->CfgSlidingNormalForceMax, HandIntoSurfaceSpeed), *Config->CfgSlidingNormalForceMin) * FrictionStrength * DT;
					const double HandTangentSpeed = HandTangentVelocity.Size();
					if ((double)Friction > HandTangentSpeed)
					{
						Friction = (float)HandTangentSpeed;
					}
					TangentVelocity += HandTangentVelocity.GetSafeNormal() * (double)-Friction;
				}
				else
				{
					FrictionStrength = 0.f;
				}
				Contact.SlidingFrictionStrength = FrictionStrength; // +0x270

				// (g) root velocity into the surface; paddle / carve handling of the along-surface velocity
				const FVector TangentVelocityIn = TangentVelocity;
				const double RootNormalSpeed = ContactNormal | RootVelocity;
				if (RootNormalSpeed > (double)ClimbMomentumKeepSpeed || Contact.bSlidePaddling)
				{
					NormalVelocity = ContactNormal * RootNormalSpeed;
					if (Contact.bSlidePaddling)
					{
						if (!Settings.bEasyPaddleSpeedGain && !Contact.bCarving)
						{
							if (!Settings.bEasyPaddleSpeedGain) // re-tested in shipping
							{
								const float PaddleBlend = Settings.Float18;
								if (PaddleBlend >= 1.f && !Contact.bCarving)
								{
									TangentVelocity = RootVelocity - NormalVelocity;
								}
								else
								{
									const float Blend = Contact.bCarving ? Settings.Float1C : PaddleBlend;
									TangentVelocity += ((RootVelocity - NormalVelocity) - TangentVelocity) * (double)Blend;
								}
							}
						}
						else
						{
							// keep only the part along the root's surface velocity
							const FVector RootTangent = RootVelocity - NormalVelocity;
							const FVector RootTangentDir = RootTangent.GetSafeNormal();
							const FVector Perpendicular = TangentVelocity - RootTangentDir * (RootTangentDir | TangentVelocity);
							TangentVelocity -= Perpendicular;
							if (bPaddleKeepsSlideSpeed) // 0x1496fa225
							{
								TangentVelocity = TangentVelocity.GetSafeNormal() * TangentVelocityIn.Size();
							}
							const FVector Along = RootTangentDir * (RootTangentDir | TangentVelocity);
							const FVector Remainder = RootTangent - Along;
							if ((Remainder | Along) < 0.0 && !Contact.bCarving)
							{
								TangentVelocity += Remainder.GetClampedToMaxSize(Along.Size());
							}
						}
					}
					NormalSpeed = (float)(NormalVelocity | ContactNormal);
					if (Contact.bCarving)
					{
						// carving turns the slide toward the hand direction at a limited rate; braking only after a sustained over-turn
						const FVector CarveVelocity = TangentVelocity.GetSafeNormal() * TangentVelocityIn.Size();
						if (RootNormalSpeed < 125.0)
						{
							NormalSpeed = 0.f;
							NormalVelocity = FVector::ZeroVector;
						}
						const float TurnDelta = (float)(CarveVelocity - TangentVelocityIn).Size();
						const double CarveSpeed = CarveVelocity.Size();
						const float MaxTurn = (float)FMath::Max((double)CarveTurnSpeedScale * CarveSpeed, (double)CarveTurnMinSpeed) * DT; // 0x1496fa21c, 0x1496fa218
						Contact.CarvingTurnForce = FMath::Max(FMath::Min(TurnDelta / MaxTurn, 1.f), 0.f);
						TangentVelocity = CarveVelocity;
						if (TurnDelta <= MaxTurn)
						{
							Contact.CarveOverTurnTime = 0.0;
						}
						else
						{
							if (Contact.CarveOverTurnTime <= 0.0)
							{
								Contact.CarveOverTurnAngle = 0.0;
							}
							Contact.CarveOverTurnTime = (double)DT + Contact.CarveOverTurnTime;
							const float TurnCos = FMath::Clamp((float)(CarveVelocity.GetSafeNormal() | TangentVelocityIn.GetSafeNormal()), -1.f, 1.f);
							Contact.CarveOverTurnAngle = (double)(float)(FMath::Abs(FMath::Acos(TurnCos)) * 57.295776f) + Contact.CarveOverTurnAngle; // acosf
							if (Contact.CarveOverTurnTime > (double)PushOffSampleWindow || Contact.CarveOverTurnAngle > 20.0)
							{
								const float Excess = TurnDelta - MaxTurn;
								float Brake = FMath::Max(FMath::Min(Excess / (DT * CarveBrakeRate), 1.f), 0.f) * Excess; // 0x1496fa220
								if ((double)Brake > CarveSpeed)
								{
									Brake = (float)CarveSpeed;
								}
								TangentVelocity = CarveVelocity - CarveVelocity.GetSafeNormal() * (double)Brake;
							}
						}
					}
				}

				// (h) no push into the surface; the push-off momentum follows the slide
				if (!(NormalSpeed > 0.f))
				{
					NormalVelocity = FVector::ZeroVector;
				}
				if (!Contact.bSlidePaddling || Contact.bCarving)
				{
					const double MomentumSize = FMath::Min(State.currentPushOffMomentum.Size(), (TangentVelocity + NormalVelocity).Size());
					State.currentPushOffMomentum = TangentVelocity.GetSafeNormal() * MomentumSize;
				}
				else
				{
					const double MomentumNormal = ContactNormal | State.currentPushOffMomentum;
					if (MomentumNormal < 0.0)
					{
						State.currentPushOffMomentum -= ContactNormal * MomentumNormal;
					}
				}

				// (i) the slide velocity becomes the velocity
				const FVector SlideVelocity = ComputePushOffVelocity(State, Config, TangentVelocity + NormalVelocity); // 0x145527c40
				State.ProjectionBoostLastPushOffVector = SlideVelocity; // +0xBA0
				State.ProjectionBoostLastPushOffTime = WorldTime;       // +0xBB8
				State.SetVelocity(SlideVelocity, false);                 // inlined 0x14554eb90
				if (PrevContacts[Hand].bColliding && !Contact.bSlidePaddling)
				{
					Contact.LastFreeHandLocation = GetHandCollisionTransform(State, Hand, false).GetTranslation();
				}
			}

			// outputs (read by the renderer side; replace the 22284 APlayerRenderer::SetHandContact call)
			State.OutputHandTranslation[Hand] = HandStartLocations[Hand] - HandCollisions[Hand]->GetComponentLocation(); // +0xE30
			State.OutputHandNormal[Hand] = ContactNormal;                                                                 // +0xE60
		}

		if (bHandContactHaptics) // 0x1496fa224
		{
			float CorrectionSpeed = 0.f;
			float HandSpeed = 0.f;
			if (Contact.bColliding)
			{
				const float InvDTF = (float)(1.0 / DT);
				HandSpeed = (float)(HandStartLocations[Hand] - HandCollisions[Hand]->GetComponentLocation()).Size() * InvDTF;
				double CorrectionSize = HandCorrection[Hand].Size();
				if (CorrectingHandCount == 2)
				{
					const double AverageCorrectionSize = FMath::Sqrt(CorrectionSizeSquared);
					if (AverageCorrectionSize < CorrectionSize && CorrectionSize > 1e-8)
					{
						CorrectionSize = AverageCorrectionSize;
					}
				}
				CorrectionSpeed = (float)((double)InvDTF * CorrectionSize);
				if (PrevContacts[Hand].bColliding && !Contact.bSliding)
				{
					HandSpeed = 0.f;
				}
			}
			UpdateHandContactHaptics(Input, State, Config, Hand, CorrectionSpeed, HandSpeed); // 0x145544880
		}
	}
}

// 0x145556270
void FA2RollbackPaddleMovement::BuildPaddlingSettings(const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config)
{
	using namespace A2RollbackPaddle;
	// shipping unrolls this per hand (left +0x600, right +0x63C)
	for (int32 Hand = 0; Hand < 2; ++Hand)
	{
		FPaddlingSettings& Settings = State.PaddlingSettings[Hand];
		Settings.bEasyPaddleSpeedGain = *Config->CfgEnableEasyPaddleSpeedGain; // +0xD8
		Settings.NoSlideImpactAngle = *Config->CfgHandsNoSlideImpactAngle;     // +0xB8
		Settings.FrictionStrength = *Config->CfgSlidingFrictionStrength;       // +0xD0
		Settings.bGrabFriction = false;
		Settings.bMagnetHand = false;
		Settings.MinVelForSlide = *Config->CfgMinVelForSlide;                  // +0xB0
		Settings.Byte0C = false;
		Settings.Byte0D = false;
		Settings.Byte0E = false;
		Settings.bPalmCollision = true;
		Settings.Byte21 = true;
		Settings.Float18 = 0.5f;
		Settings.Float1C = 1.0f;
		const FRollbackPlayerTrackedDeviceInput& HandInput = Hand == 0 ? Input.LeftHand : Input.RightHand;
		const FRollbackPlayerGrabberState& Grabber = Hand == 0 ? State.LeftGrabber : State.RightGrabber;
		const bool bEmptyGrip = Grabber.CurrentGrabbable == nullptr ? HandInput.bGrab : false; // +0xD4 / +0x144
		if (*Config->CfgGrabIncreasesFriction && State.DisableMagnetHandsTimer <= 0.f && bEmptyGrip) // +0xE8
		{
			Settings.FrictionStrength = GrabFrictionStrength; // 0x1496fa1d8
			Settings.NoSlideImpactAngle = 42.0f;
			Settings.bGrabFriction = true;
			if (!*Config->CfgEnableMagnetHands) // +0xF0
			{
				Settings.NoSlideImpactAngle = *Config->CfgHandsNoSlideImpactAngle;
				Settings.Byte0C = true;
			}
		}
		if (*Config->CfgEnableMagnetHands)
		{
			Settings.bMagnetHand = bEmptyGrip;
		}
		if (State.BigChinContact.Colliding) // +0x580
		{
			const UPhysicalMaterial* Material = GetHitPhysicalMaterial(State.BigChinContact.Hit); // +0x488
			if (Material != nullptr && Material->Friction >= 1.0f)
			{
				Settings.FrictionStrength = GrabFrictionStrength;
				Settings.bGrabFriction = true;
				Settings.Byte0C = true;
				Settings.Byte0D = true;
			}
		}
		if (Player->Pawn->GravityComponent->IsZeroG())
		{
			Settings.bZeroG = true;
			Settings.GrabResetNormalSpeed = Config->Float1C8;
			Settings.GrabResetFastNormalSpeed = Config->Float1CC;
			Settings.GrabResetMinSpeed = Config->Float1D0;
			Settings.GrabResetDistance = Config->Float1D4;
			Settings.MaxSlideTime = 0.2f;
			Settings.bZeroGSlideLimit = true;
		}
		else
		{
			Settings.GrabResetMinSpeed = HandGrabResetMinSpeed;            // 0x1496fa1d4
			Settings.GrabResetNormalSpeed = HandGrabResetNormalSpeed;      // 0x1496fa1d0
			Settings.GrabResetFastNormalSpeed = HandGrabResetFastNormalSpeed; // 0x149d7c780
			Settings.GrabResetDistance = HandGrabResetDistance;            // 0x1496fa1dc
			Settings.bZeroG = false;
			Settings.MaxSlideTime = -1.0f;
			Settings.bZeroGSlideLimit = false;
		}
	}
}

// 0x145555da0
void FA2RollbackPaddleMovement::UpdateHandContactState(const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config, int32 Hand)
{
	using namespace A2RollbackPaddle;
	FHandContactPoint& Contact = State.HandContacts[Hand];
	const UPhysicalMaterial* Material = GetHitPhysicalMaterial(Contact.Hit);
	if ((Material != nullptr && Material->Friction <= 0.f) || State.SlipperyHandsTimer > 0.f)
	{
		// frictionless: always slide, never stick
		Contact.bSliding = true;
		Contact.bSlidePaddling = false;
		Contact.bCarving = false;
		Contact.GrabResetVector = FVector::ZeroVector;
		Contact.bGrabResetPending = true;
		State.DisableMagnetHandsTimer = 0.1f;
		return;
	}
	Material = GetHitPhysicalMaterial(Contact.Hit);
	if (Material != nullptr && Material->Friction >= 100.0f && Material->Restitution <= 0.f)
	{
		// sticky-dead surface: slide, and lose three quarters of the speed
		Contact.bSliding = true;
		Contact.bSlidePaddling = false;
		Contact.bCarving = false;
		Contact.GrabResetVector = FVector::ZeroVector;
		Contact.bGrabResetPending = true;
		State.DisableMagnetHandsTimer = 0.25f;
		State.Velocity *= 0.25;
		State.QueuedImpulse *= 0.25;
		State.currentPushOffMomentum *= 0.25;
		return;
	}
	Material = GetHitPhysicalMaterial(Contact.Hit);
	if (Material != nullptr && Material->Friction > 0.f && Material->Friction < 0.15000001f)
	{
		Contact.GrabResetVector = FVector::ZeroVector;
		Contact.bGrabResetPending = true;
		State.DisableMagnetHandsTimer = 0.25f;
	}
	if (Contact.bColliding && Contact.bSliding)
	{
		const FVector Normal = AVRPawnSlide::FacingImpactNormal(Contact.Hit);
		const FVector TangentVelocity = State.Velocity - Normal * (Normal | State.Velocity);
		const bool bMovingAlong = IsHandMovingAlongSurface(Input, State, Hand, Normal); // 0x1455301b0
		const bool bCarve = IsHandCarving(Input, State, Hand, Normal);                 // 0x14552f1c0
		if (bMovingAlong
			|| (TangentVelocity.Size() < (double)HandSlideTangentialSpeedMax && IsHandSlideAllowed(State, Config, Hand) && State.DisableMagnetHandsTimer <= 0.f))
		{
			if (bPaddleKeepsSliding && TangentVelocity.Size() > (double)HandSlideTangentialSpeedMax) // 0x1496fa210
			{
				Contact.bSlidePaddling = true;
			}
			else
			{
				Contact.bSliding = false;
			}
			Contact.bCarving = false;
		}
		else if (bCarve)
		{
			Contact.bSlidePaddling = true;
			Contact.bCarving = true;
			Contact.CarvingStartTime = State.WorldTime;
		}
		else if (Contact.bSlidePaddling && (!Contact.bCarving || State.WorldTime - Contact.CarvingStartTime > 0.08888888888888889))
		{
			Contact.bSlidePaddling = false;
			Contact.bCarving = false;
		}
	}
	const float MaxSlideTime = State.PaddlingSettings[Hand].MaxSlideTime;
	if (MaxSlideTime > 0.f && MaxSlideTime <= Contact.SlideTime)
	{
		Contact.bSliding = false;
		Contact.bSlidePaddling = false;
		Contact.bCarving = false;
	}
}

// 0x145537890. The 22284 AVRPawn::SweepHandCollision on the rollback state, plus the zero-g magnet-hand stop at the end.
void FA2RollbackPaddleMovement::SweepHandCollision(FRollbackPlayerState& State, const URollbackPlayerConfig* Config, USphereComponent* HandCollision,
	FSafeMoveUtil& MoveUtil, int32 Hand, float DT, const FTransform& Target, FHitResult& OutHit, FHitResult& OutSecondaryHit)
{
	using namespace AVRPawnSlide;
	FHandContactPoint& Contact = State.HandContacts[Hand];
	const FPaddlingSettings& Settings = State.PaddlingSettings[Hand];
	FHitResult Hit;
	FVector Delta = Target.GetTranslation() - HandCollision->GetComponentLocation();

	// contact normals (Hit / PreviousHit) facing the hand; zero when not colliding
	FVector HitNormal = FVector::ZeroVector;
	FVector PreviousHitNormal = FVector::ZeroVector;
	if (Contact.bColliding)
	{
		HitNormal = FacingImpactNormal(Contact.Hit);
		PreviousHitNormal = FacingImpactNormal(Contact.PreviousHit);
	}

	// magnet hand stuck to a surface: hold the contact (not sliding) or slide along it
	if (Settings.bMagnetHand && Contact.bColliding && !Contact.bGrabResetPending)
	{
		const FHandContactPoint& OtherContact = State.HandContacts[Hand == 1 ? 0 : 1];
		if (!OtherContact.bColliding && State.DisableMagnetHandsTimer <= 0.f)
		{
			if (!Contact.bSliding)
			{
				OutHit = Contact.Hit;
				OutSecondaryHit = FHitResult();
				return;
			}
			Delta = Delta - HitNormal * (HitNormal | Delta);
		}
	}

	MoveUtil.SafeMoveUpdatedComponent(Delta, Target.GetRotation(), true, Hit, ETeleportType::None); // 0x14557e1a0
	const FHitResult FirstHit = Hit;
	FHitResult SecondaryHit;
	SecondaryHit.bBlockingHit = false;
	if (!Contact.bColliding)
	{
		UpdateHandContact(State, Config, Hand, Hit, SecondaryHit); // 0x145530ae0
	}

	if (!Contact.bSliding || !Contact.bColliding)
	{
		if (Hit.Time < 1.0f)
		{
			Hit = RetraceHandImpactNormal(HandCollision, Hand, Hit); // 0x14554cd00
		}
	}
	else
	{
		const float Radius = A2RollbackPaddle::HandSphereRadius; // 0x1496fa1c0
		bool bSlid = false;
		bool bNotPenetrating = false;
		float PercentApplied = Hit.Time;
		const bool bNoInitialHit = Hit.Time >= 1.0f;
		FVector PalmNormal = HitNormal;
		FVector SlideNormal = HitNormal;
		FVector LatestNormal = HitNormal;
		FVector WallNormal = HitNormal;
		bool bPalmTest = false;
		FHitResult TempHit;

		if (!bNoInitialHit)
		{
			Hit = RetraceHandImpactNormal(HandCollision, Hand, Hit);
			SlideNormal = FacingImpactNormal(Hit);
			PalmNormal = SlideNormal;
			WallNormal = SlideNormal;
			bool bDone = false;
			if ((SlideNormal | HitNormal) >= 0.99000001)
			{
				// still on the same surface: slide along it
				TempHit = ClearedHit();
				SlideAlongSurface(MoveUtil, Delta, 1.0f - PercentApplied, SlideNormal, TempHit); // 0x1455861a0
				bSlid = true;
				PercentApplied += (1.0f - PercentApplied) * TempHit.Time;
				if (TempHit.Time >= 1.0f)
				{
					if (TempHit.Distance > 0.0f)
					{
						bPalmTest = true;
						bDone = true;
					}
				}
				else
				{
					bNotPenetrating = !TempHit.bStartPenetrating;
					Hit = RetraceHandImpactNormal(HandCollision, Hand, TempHit);
					LatestNormal = FacingImpactNormal(Hit);
				}
				WallNormal = SlideNormal;
			}
			if (!bDone && PercentApplied < 1.0f)
			{
				// hand ahead of the contact plane: unless a static line trace along the move finds a wall within four radii, try pushing
				// out from the surface and sliding the remaining move (0x14558f5d0)
				const FVector HandLocation = HandCollision->GetComponentLocation();
				bool bTryPushOut = Radius > (float)((Hit.ImpactPoint - HandLocation) | HitNormal) + Radius;
				if (bTryPushOut)
				{
					TArray<AActor*> ActorsToIgnore;
					ActorsToIgnore.Add(Player->Pawn);
					TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
					ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic)); // 0x1438c3a90(0)
					TempHit = ClearedHit();
					const FVector MoveDir = Delta.GetSafeNormal(1e-8);
					const FVector TraceEnd = HandLocation + MoveDir * (double)(Radius * 4.0f);
					if (UKismetSystemLibrary::LineTraceSingleForObjects(Player->GetWorld(), HandLocation, TraceEnd, ObjectTypes, true, ActorsToIgnore,
						EDrawDebugTrace::None, TempHit, true, FLinearColor::Red, FLinearColor::Green, 5.0f)) // 0x143a139a0
					{
						bTryPushOut = false;
					}
					if (bTryPushOut)
					{
						const FVector SlideMove = ComputeSlideVector(Delta, 1.0f - PercentApplied, HitNormal); // 0x145567a50
						TempHit = ClearedHit();
						if (PushOutAndMove(MoveUtil, Radius, SlideMove, HitNormal, TempHit))
						{
							Hit = Contact.Hit; // keep the existing contact
							bDone = true;
							bPalmTest = bNoInitialHit;
						}
					}
				}
				if (!bDone && !bSlid)
				{
					TempHit = ClearedHit();
					SlideAlongSurface(MoveUtil, Delta, 1.0f - PercentApplied, SlideNormal, TempHit);
					const float Applied = PercentApplied + (1.0f - PercentApplied) * TempHit.Time;
					if (TempHit.Time >= 1.0f)
					{
						if (TempHit.Distance > 0.0f)
						{
							bPalmTest = true;
							bDone = true;
						}
					}
					else
					{
						bNotPenetrating = !TempHit.bStartPenetrating;
						Hit = RetraceHandImpactNormal(HandCollision, Hand, TempHit);
						LatestNormal = FacingImpactNormal(Hit);
						PalmNormal = LatestNormal;
					}
					if (!bDone && Applied >= 1.0f)
					{
						bDone = true;
						bPalmTest = bNoInitialHit;
					}
					WallNormal = SlideNormal;
				}
				if (!bDone && bNotPenetrating)
				{
					// second wall: pick the normal to slide against (the previous contacts when the new one matches)
					FVector NormalA = WallNormal;
					if ((LatestNormal | WallNormal) > 0.99000001)
					{
						if ((LatestNormal | HitNormal) >= 0.99000001)
						{
							if (!(Contact.PreviousHit.Time >= 1.0f || (LatestNormal | PreviousHitNormal) >= 0.99000001))
							{
								NormalA = PreviousHitNormal;
							}
						}
						else
						{
							NormalA = HitNormal;
						}
					}
					if ((LatestNormal | NormalA) < 0.99000001)
					{
						TempHit = ClearedHit();
						const FVector TwoWallMove = TwoWallSlide(MoveUtil, Delta, 1.0f - PercentApplied, NormalA, LatestNormal, TempHit); // 0x145586280
						SecondaryHit = FirstHit;
						if (TempHit.Time < 1.0f)
						{
							TempHit = RetraceHandImpactNormal(HandCollision, Hand, TempHit);
							const FVector ThirdNormal = FacingImpactNormal(TempHit);
							if ((ThirdNormal | NormalA) <= 0.99000001 && (ThirdNormal | LatestNormal) <= 0.99000001)
							{
								Hit = RetraceHandImpactNormal(HandCollision, Hand, TempHit);
								bPalmTest = bNoInitialHit;
							}
							else
							{
								// wedged between the two walls: push out along their average normal with the rest of the move
								const FVector Average = (NormalA + LatestNormal).GetSafeNormal(1e-8);
								FHitResult PushHit = ClearedHit();
								PushOutAndMove(MoveUtil, Radius, TwoWallMove * (double)(1.0f - TempHit.Time), Average, PushHit);
								PalmNormal = LatestNormal;
								bPalmTest = true;
							}
						}
						else if (TempHit.Distance > 0.0f)
						{
							PalmNormal = LatestNormal;
							bPalmTest = true;
						}
						else
						{
							bPalmTest = bNoInitialHit;
						}
					}
					else
					{
						bPalmTest = bNoInitialHit;
					}
				}
				else if (!bDone)
				{
					bPalmTest = bNoInitialHit;
				}
			}
			else if (!bDone)
			{
				bPalmTest = bNoInitialHit;
			}
		}
		else
		{
			bPalmTest = true;
		}

		if (bPalmTest)
		{
			// short sweep into the contact; a hit facing within 45 degrees of the probe normal becomes the contact
			FHitResult PalmHit = ClearedHit();
			const FVector Start = HandCollision->GetComponentLocation();
			const FVector End = Start - PalmNormal * (double)PalmStopProbeDistance; // 0x1496fa1ac
			if (PalmStopSweep(MoveUtil, Start, End, HandCollision->GetComponentQuat(), PalmHit)) // 0x14558fe20
			{
				PalmHit = RetraceHandImpactNormal(HandCollision, Hand, PalmHit);
				if ((FacingImpactNormal(PalmHit) | PalmNormal) >= A2RollbackPaddle::HandNewNormalCos) // 0x1496fa1a8
				{
					Hit = PalmHit;
				}
			}
		}
	}

	// zero-g magnet hand that slid off into free space: stop sliding and keep the old contact
	if (Settings.bZeroG && Settings.bMagnetHand && !Contact.bGrabResetPending && Contact.bColliding && !Hit.bBlockingHit && Contact.bSliding)
	{
		Contact.bSliding = false;
		Contact.bSlidePaddling = false;
		Contact.bCarving = false;
		OutHit = Contact.Hit;
		OutSecondaryHit = FHitResult();
		return;
	}

	OutHit = Hit;
	OutSecondaryHit = SecondaryHit;
	if (Contact.PreviousHit.Time < 1.0f && SecondaryHit.Time < 1.0f)
	{
		const FVector SecondaryNormal = FacingImpactNormal(OutSecondaryHit);
		const FVector OutNormal = FacingImpactNormal(OutHit);
		// swap when each new hit matches the other old contact better
		if ((SecondaryNormal | PreviousHitNormal) < (SecondaryNormal | HitNormal)
			&& (OutNormal | HitNormal) < (OutNormal | PreviousHitNormal))
		{
			const FHitResult Swap = OutHit;
			OutHit = OutSecondaryHit;
			OutSecondaryHit = Swap;
		}
	}
	UpdateHandContact(State, Config, Hand, OutHit, OutSecondaryHit); // 0x145530ae0
}

// 0x145530ae0
void FA2RollbackPaddleMovement::UpdateHandContact(FRollbackPlayerState& State, const URollbackPlayerConfig* Config, int32 Hand, FHitResult Hit, FHitResult SecondaryHit)
{
	using namespace A2RollbackPaddle;
	FHandContactPoint& Contact = State.HandContacts[Hand];
	FPaddlingSettings& Settings = State.PaddlingSettings[Hand];
	const FVector OldNormal = AVRPawnSlide::FacingImpactNormal(Contact.Hit);
	const FVector NewNormal = AVRPawnSlide::FacingImpactNormal(Hit);
	if (Hit.Time < 1.0f && (!Contact.bColliding || (NewNormal | OldNormal) < (double)HandNewNormalCos))
	{
		// new contact (or a new face): decide whether the hand slides
		const double NormalSpeed = State.Velocity | NewNormal;
		const FVector Tangential = State.Velocity - NewNormal * NormalSpeed;
		bool bTooSteep = false;
		if (!(*Config->CfgHandsNoSlideImpactAngle >= 90.0f || NormalSpeed > 0.0))
		{
			bTooSteep = (float)(FMath::Tan(Settings.NoSlideImpactAngle * 0.017453292f) * FMath::Abs(NormalSpeed)) > FMath::Sqrt(Tangential.SizeSquared()); // tanf
		}
		if (!Config->Bool100 || bTooSteep || FMath::Sqrt(Tangential.SizeSquared()) < (double)Settings.MinVelForSlide) // Config +0x100
		{
			Contact.bSlidePaddling = false;
			Contact.bCarving = false;
			Contact.bSliding = false;
		}
		else
		{
			Contact.bSliding = true;
		}
		if (!IsHandSlideAllowed(State, Config, Hand) || State.DisableMagnetHandsTimer > 0.f) // 0x145526e30
		{
			Contact.bSliding = true;
		}
	}

	Contact.Hit = Hit;
	Contact.bColliding = Hit.Time < 1.0f;
	Contact.PreviousHit = SecondaryHit;
	if (Contact.bColliding)
	{
		const UPhysicalMaterial* Material = GetHitPhysicalMaterial(Contact.Hit);
		if (Material != nullptr && Material->Friction >= 1.0f)
		{
			Settings.FrictionStrength = GrabFrictionStrength;
			Settings.NoSlideImpactAngle = *Config->CfgHandsNoSlideImpactAngle;
			Settings.bGrabFriction = true;
			Settings.Byte0C = true;
			Settings.Byte0D = true;
		}
	}
	else
	{
		Contact.bSlidePaddling = false;
		Contact.bCarving = false;
		Contact.bSliding = false;
		Contact.bGrabResetPending = false;
		Contact.GrabResetVector = FVector::ZeroVector;
	}
}

// 0x14554cd00
FHitResult FA2RollbackPaddleMovement::RetraceHandImpactNormal(USphereComponent* HandCollision, int32 Hand, const FHitResult& Hit) const
{
	FHitResult Result = Hit;
	if (Hit.Time < 1.0f)
	{
		TArray<AActor*> ActorsToIgnore;
		ActorsToIgnore.Add(Player->Pawn); // +0x1050
		FHitResult TraceHit;
		TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
		ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic)); // 0x1438c3a90(0)
		const FVector Start = HandCollision->GetComponentLocation();
		const FVector Direction = (Hit.ImpactPoint - Start).GetSafeNormal();
		const FVector End = Start + Direction * 100.0;
		if (UKismetSystemLibrary::LineTraceSingleForObjects(Player->GetWorld(), Start, End, ObjectTypes, true, ActorsToIgnore, EDrawDebugTrace::None,
			TraceHit, true, FLinearColor::Red, FLinearColor::Green, 5.0f)) // 0x143a139a0
		{
			Result.ImpactNormal = TraceHit.ImpactNormal;
		}
	}
	return Result;
}

// 0x1455301b0
bool FA2RollbackPaddleMovement::IsHandMovingAlongSurface(const FRollbackPlayerInputs& Input, const FRollbackPlayerState& State, int32 Hand, const FVector& Normal) const
{
	using namespace A2RollbackPaddle;
	const FRollbackPlayerTrackedDeviceInput& HandInput = Hand != 0 ? Input.RightHand : Input.LeftHand;
	const float Range = MomentumTransferRange;
	FVector LinearVelocity = State.Rotation.RotateVector(FVector(HandInput.RawUnpredictLinVel) * Range);
	const FVector LinearAccel = State.Rotation.RotateVector(FVector(HandInput.RawUnpredictLinAccel) * Range);
	const float NormalPart = (float)(LinearVelocity | Normal);
	const float TangentialSize = (float)(LinearVelocity - Normal * (double)NormalPart).Size();
	if (NormalPart > 0.f)
	{
		LinearVelocity -= Normal * (double)NormalPart;
	}
	const double Speed = LinearVelocity.Size();
	if ((LinearAccel | LinearVelocity.GetSafeNormal()) > (double)(Range * 3.0f) && LinearAccel.Size() > (double)HandMoveAlongAccel)
	{
		return true;
	}
	if (Speed > (double)HandMoveLinearSpeed || TangentialSize > HandMoveTangentSpeed)
	{
		return true;
	}
	return FVector(HandInput.RawUnpredictAngVel).Size() > (double)HandAngularSpeedThreshold;
}

// 0x14552f1c0. The 22284 AVRPawn::IsHandCarving with the head, hand velocities and pawn velocity taken from the rollback state / input.
bool FA2RollbackPaddleMovement::IsHandCarving(const FRollbackPlayerInputs& Input, const FRollbackPlayerState& State, int32 Hand, const FVector& SurfaceNormal) const
{
	using namespace A2RollbackPaddle;
	static_cast<void>(SurfaceNormal); // recomputed from the contact
	const FHandContactPoint& Contact = State.HandContacts[Hand];
	if (!Contact.bColliding || !State.PaddlingSettings[Hand].Byte21)
	{
		return false;
	}
	const FTransform HandTransform = GetHandCollisionTransform(State, Hand, true); // 0x14552ddd0
	const FVector Normal = AVRPawnSlide::FacingImpactNormal(Contact.Hit);
	// body anchor 10 units behind and below the head (Rotation * HMDRotation, inline SIMD)
	const FQuat HeadRotation = State.Rotation * State.HMDRotation;
	const FVector BodyAnchor = State.Position - HeadRotation.GetAxisX() * 10.0 - HeadRotation.GetAxisZ() * 10.0;
	const FVector HandOffset = HandTransform.GetTranslation() - BodyAnchor;
	const FVector HandOffsetPlanar = HandOffset - Normal * (HandOffset | Normal);
	const FVector HandOffsetDir = HandOffsetPlanar.GetSafeNormal();
	const FVector VelocityPlanar = State.Velocity - Normal * (State.Velocity | Normal);
	const FVector VelocityDir = VelocityPlanar.GetSafeNormal();
	const float AlongVelocity = (float)(HandOffsetPlanar | VelocityDir);
	const FVector AlongPart = VelocityDir * (double)AlongVelocity;
	const FVector AcrossPart = HandOffsetPlanar - AlongPart;
	const FVector BehindPart = AlongVelocity >= 0.f ? FVector::ZeroVector : AlongPart;
	const FVector HandForward = HandTransform.GetRotation().GetForwardVector();

	const FRollbackPlayerTrackedDeviceInput& HandInput = Hand != 0 ? Input.RightHand : Input.LeftHand;
	const FVector Linear = State.Rotation.RotateVector(FVector(HandInput.RawUnpredictLinVel) * MomentumTransferRange); // 0x1496f9458
	const FVector Angular = HandInput.RawUnpredictAngVel;
	FVector HandSide = HandTransform.GetRotation().RotateVector(FVector::RightVector); // 0x1495cc370
	if (Hand == 1)
	{
		HandSide = -HandSide;
	}
	const bool bCarving = Contact.bCarving;
	const FVector AngularAlongSide = HandSide * (HandSide | Angular);
	const FVector AngularAlongNormal = Normal * (Angular | Normal);
	if (!bCarving)
	{
		const float MinAngularSpeed = HandAngularSpeedThreshold * 0.15000001f;
		if (AngularAlongSide.Size() < MinAngularSpeed && AngularAlongNormal.Size() < MinAngularSpeed)
		{
			return false;
		}
		if ((HandForward | HandOffsetDir) < 0.75)
		{
			return false;
		}
		if (AcrossPart.Size() < 38.1f && BehindPart.Size() < 0.75)
		{
			return false;
		}
	}
	const FVector LinearPlanar = Linear - Normal * (Linear | Normal);
	const FVector LinearDir = LinearPlanar.GetSafeNormal();
	FVector Tangent = FVector::CrossProduct(Normal, HandOffsetDir).GetSafeNormal();
	if ((Tangent | LinearDir) < 0.0)
	{
		Tangent *= -1.0;
	}
	const float TangentAngle = FMath::Acos(FMath::Clamp((float)(Tangent | LinearDir), -1.f, 1.f)); // acosf
	const float BackAngle = FMath::Acos(FMath::Clamp((float)(-VelocityDir | LinearDir), -1.f, 1.f));
	const float MaxTangentAngle = bCarving ? 60.f : 40.f;
	const float MinLinearSpeed = bCarving ? 15.f : 25.f;
	if (TangentAngle > FMath::DegreesToRadians(MaxTangentAngle) || LinearPlanar.Size() < MinLinearSpeed || BackAngle > 1.2217305f)
	{
		return false;
	}
	FVector Side = FVector::CrossProduct(Normal, VelocityDir).GetSafeNormal();
	if ((Side | HandOffsetDir) < 0.0)
	{
		Side *= -1.0;
	}
	return (Side | LinearPlanar) <= (double)UE_SMALL_NUMBER;
}

// 0x145526e30
bool FA2RollbackPaddleMovement::IsHandSlideAllowed(const FRollbackPlayerState& State, const URollbackPlayerConfig* Config, int32 Hand) const
{
	const UPhysicalMaterial* Material = GetHitPhysicalMaterial(State.HandContacts[Hand].Hit);
	if ((Material != nullptr && Material->Friction <= 0.f) || State.DisableMagnetHandsTimer > 0.f)
	{
		return false;
	}
	if (*Config->CfgCanMagnetHandStopAnySurface || State.bGravityIsZeroG) // +0xF8, +0x5A8
	{
		return true;
	}
	return A2RollbackPaddle::HandSlideMaxSurfaceAngle > GetHandContactSurfaceAngle(State, Hand);
}

// 0x14552e010
float FA2RollbackPaddleMovement::GetHandContactSurfaceAngle(const FRollbackPlayerState& State, int32 Hand) const
{
	const FVector Normal = AVRPawnSlide::FacingImpactNormal(State.HandContacts[Hand].Hit);
	const double Up = -(Normal | State.GravityDir); // +0x590
	const float Clamped = Up >= -1.0 ? FMath::Min((float)Up, 1.0f) : -1.0f;
	return FMath::Acos(Clamped) * 57.295776f; // acosf
}

// 0x14552e650
UPhysicalMaterial* FA2RollbackPaddleMovement::GetHitPhysicalMaterial(const FHitResult& Hit)
{
	if (!Hit.Location.IsNearlyZero())
	{
		if (Hit.PhysMaterial.IsValid()) // 0x1413a27e0
		{
			return Hit.PhysMaterial.Get(); // 0x1413a2580
		}
		if (Hit.Component.IsValid())
		{
			FBodyInstance& Body = Hit.Component.Get()->BodyInstance;
			if (Body.IsValidBodyInstance() && Body.GetSimplePhysicalMaterial() != nullptr && Body.GetSimplePhysicalMaterial() != nullptr)
			{
				return Body.GetSimplePhysicalMaterial(); // 0x143c8a5c0 (called three times in shipping)
			}
		}
	}
	return nullptr;
}

// 0x145527c40
FVector FA2RollbackPaddleMovement::ComputePushOffVelocity(const FRollbackPlayerState& State, const URollbackPlayerConfig* Config, const FVector& Delta) const
{
	const bool bHolding = State.LeftGrabber.CurrentGrabbable != nullptr || State.RightGrabber.CurrentGrabbable != nullptr;
	const FVector& Momentum = State.currentPushOffMomentum; // +0xB68
	float MomentumSpeed = (float)Momentum.Size();
	float BaseScale = 1.0f;
	float GainedScale = 1.0f;
	if (MomentumSpeed > 0.1f)
	{
		const float Cos = (float)(Delta.GetSafeNormal() | Momentum.GetSafeNormal());
		const float AngleDeg = FMath::Acos(Cos >= -1.0f ? FMath::Min(Cos, 1.0f) : -1.0f) * 57.2957802f; // acosf, 0x147413198
		BaseScale = Config->clampPushOffBaseSpeedCurve->GetFloatValue(AngleDeg);     // +0x110, 0x143854820
		GainedScale = Config->clampPushOffGainedSpeedCurve->GetFloatValue(AngleDeg); // +0x108
	}
	// a climbed grabbable can raise the base push-off speed
	float ClimbableSpeed = 0.f;
	if (!State.ClimbableReferenceVel.IsNearlyZero() && State.CurrentClimber >= 0) // +0xD68, +0xD34
	{
		const FRollbackPlayerGrabberState& Climber = State.CurrentClimber == 1 ? State.RightGrabber : State.LeftGrabber;
		if (Climber.CurrentGrabbable != nullptr)
		{
			ClimbableSpeed = Climber.CurrentGrabbable->ClimbableMaxPushOffSpeed; // +0x260
		}
	}
	float PushOffSpeed = FMath::Max(Config->PushOffSpeedCurve->GetFloatValue(MomentumSpeed), ClimbableSpeed); // +0x118
	if (!*Config->CfgPushOffAlwaysAdds) // +0x128
	{
		if (*Config->CfgPushOffMomentumProjects) // +0x130
		{
			PushOffSpeed *= GainedScale;
			MomentumSpeed = (float)FMath::Max(FMath::Min(Delta.GetSafeNormal() | Momentum, (double)MomentumSpeed), 0.0);
		}
		else
		{
			PushOffSpeed *= GainedScale;
			MomentumSpeed = BaseScale * MomentumSpeed;
		}
	}
	if (bHolding)
	{
		PushOffSpeed *= *Config->CfgHoldingPushOffMultiplier; // +0x120
	}
	float MinSpeed = *Config->CfgInitialPushOffMaxSpeedDelta; // +0x140
	const double DeltaSize = Delta.Size();
	double Speed = FMath::Min((double)(MomentumSpeed + PushOffSpeed), DeltaSize);
	if (bHolding)
	{
		MinSpeed *= *Config->CfgHoldingPushOffMultiplier;
	}
	if (Speed < (double)MinSpeed)
	{
		Speed = FMath::Min((double)MinSpeed, DeltaSize);
	}
	return Delta.GetSafeNormal() * Speed;
}

// 0x1455372a0
bool FA2RollbackPaddleMovement::TrySideHandAssist(FRollbackPlayerState& State, const URollbackPlayerConfig* Config, const FTransform& HandTransform, float DT, float& OutScale)
{
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic)); // 0x1438c3a90(0)
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(Player->Pawn);
	const FVector Start = HandTransform.GetTranslation();
	const FVector End = Start + (State.QueuedImpulse + State.Velocity) * (double)DT;
	TArray<FHitResult> OutHits;
	UKismetSystemLibrary::SphereTraceMultiForObjects(Player->GetWorld(), Start, End, 25.0f, ObjectTypes, true, ActorsToIgnore, EDrawDebugTrace::None,
		OutHits, true, FLinearColor::Red, FLinearColor::Green, 5.0f);
	for (const FHitResult& Hit : OutHits)
	{
		if (Hit.Component.IsValid() && Hit.Component.Get()->IsA(UStaticMeshComponent::StaticClass()))
		{
			// closer surfaces pull harder (scale 1 at the hand, 0.1 from 25 units out)
			const float Distance = (float)FMath::Sqrt((Start - Hit.ImpactPoint).SizeSquared()) * 0.035999998f;
			OutScale = 1.0f - (Distance >= 0.f ? FMath::Min(Distance, 0.89999998f) : 0.f);
			FVector PullDir = -Hit.Normal;
			PullDir.Normalize();
			State.QueuedImpulse += PullDir * (double)DT * (double)Config->Float1D8 * (double)OutScale; // Config +0x1D8
			// keep the velocity's normal part, brake the tangential part
			const double NormalSpeed = State.Velocity | Hit.Normal;
			const FVector Tangential = State.Velocity - Hit.Normal * NormalSpeed;
			State.Velocity = Hit.Normal * NormalSpeed;
			const float NewTangentialSpeed = FMath::Max((float)FMath::Sqrt(Tangential.SizeSquared()) - DT * OutScale * 3500.0f, 0.f);
			State.Velocity += Tangential.GetSafeNormal() * (double)NewTangentialSpeed;
			return true;
		}
	}
	return false;
}

// 0x145531010
void FA2RollbackPaddleMovement::UpdateStuckHandRecovery(FRollbackPlayerState& State, const URollbackPlayerConfig* Config, int32 Hand, const FTransform& Target, FHitResult& Hit)
{
	USphereComponent* HandCollision = Hand == 1 ? Player->RightHandCollision : Player->LeftHandCollision; // +0x1008 / +0x1010
	FSafeMoveUtil& MoveUtil = Hand == 1 ? Player->RightHandMoveUtil : Player->LeftHandMoveUtil;         // +0x1030 / +0x1018
	const FVector Delta = Target.GetTranslation() - HandCollision->GetComponentLocation();
	if (Delta.Size() <= (double)Config->Float1C0)
	{
		return;
	}
	TArray<FVector>& Samples = State.HandPushSamples[Hand]; // +0xBD8
	if (Samples.Num() == Config->Int1C4)
	{
		Samples.RemoveAt(0);
	}
	Samples.Add(Delta);
	++State.HandPushSampleCounts[Hand]; // +0xBC8
	if (State.HandPushSampleCounts[Hand] >= Config->Int1C4)
	{
		FVector& Sum = State.HandPushSampleSums[Hand]; // +0xBE8
		for (const FVector& Sample : Samples)
		{
			Sum += Sample;
		}
		Sum *= 1.0 / (double)Config->Int1C4;
		if (Sum.Size() > (double)Config->Float1C0)
		{
			// the hand has been pushing against something for the whole window: restart it from the head
			HandCollision->SetWorldLocation(State.Position, false, nullptr, ETeleportType::None); // 0x1437e1670
			MoveUtil.SafeMoveUpdatedComponent(Delta, Target.GetRotation(), true, Hit, ETeleportType::None);
		}
		Samples.Empty();
		Sum = FVector::ZeroVector;
		State.HandPushSampleCounts[Hand] = 0;
	}
}

// 0x145546280
void FA2RollbackPaddleMovement::DecayPushOffMomentum(const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config, float DT, const FVector& Move)
{
	using namespace A2RollbackPaddle;
	const float Window = State.timeSinceFloating; // +0xBC4
	const float SlowHeadSpeed = MomentumTransferRange * 1.5f;
	const float FullDecay = MomentumTransferRange * 20.0f;
	if (Window < 0.5f)
	{
		return;
	}
	const FVector HeadAverage = Player->Byte0A8 ? Player->Pawn->VelocitySampler720.GetAverage(Window) : State.HeadVelTracker.GetAverageVelocity((int32)(Window / DT));
	double Rate = 0.0;
	const double InvDT = 1.0 / DT;
	if (!State.bIsClimbing) // +0xDC8
	{
		if ((Move * InvDT).Size() < (double)ClimbMomentumKeepSpeed)
		{
			Rate = FullDecay;
		}
	}
	else if (FMath::Abs(Input.TurnX) <= Config->Float028)
	{
		const FVector MomentumDir = State.currentPushOffMomentum.GetSafeNormal();
		if ((Move | MomentumDir) < UE_SMALL_NUMBER || HeadAverage.Size() < (double)SlowHeadSpeed)
		{
			Rate = State.currentPushOffMomentum.Size() * InvDT;
		}
	}
	else
	{
		Rate = FullDecay;
	}
	const float Amount = (float)(Rate * DT);
	if ((double)Amount <= State.currentPushOffMomentum.Size())
	{
		State.currentPushOffMomentum -= State.currentPushOffMomentum.GetSafeNormal() * (double)Amount;
	}
	else
	{
		State.currentPushOffMomentum = FVector::ZeroVector;
	}
}

// 0x145523210
void FA2RollbackPaddleMovement::UpdateFrictionClimb(FRollbackPlayerState& State, const URollbackPlayerConfig* Config, float DT)
{
	State.bFrictionClimbActive = false; // +0xC00
	FHandContactPoint& Left = State.HandContacts[0];
	FHandContactPoint& Right = State.HandContacts[1];
	if (!Left.bColliding || !Right.bColliding)
	{
		return;
	}
	const UPhysicalMaterial* LeftMaterial = GetHitPhysicalMaterial(Left.Hit);
	if (LeftMaterial != nullptr && LeftMaterial->Friction <= 0.f)
	{
		return;
	}
	const UPhysicalMaterial* RightMaterial = GetHitPhysicalMaterial(Right.Hit);
	if (RightMaterial != nullptr && RightMaterial->Friction <= 0.f)
	{
		return;
	}
	if (State.FrictionClimbSlipTimer > 0.f) // +0xBF8
	{
		State.FrictionClimbSlipTimer -= DT;
		return;
	}
	FPaddlingSettings& LeftSettings = State.PaddlingSettings[0];
	FPaddlingSettings& RightSettings = State.PaddlingSettings[1];
	const bool bLeftGrip = LeftSettings.bMagnetHand && State.DisableMagnetHandsTimer <= 0.f;
	const bool bRightGrip = RightSettings.bMagnetHand && State.DisableMagnetHandsTimer <= 0.f;
	const float LeftStrength = bLeftGrip ? *Config->CfgFrictionClimbGripFrictionStrength : *Config->CfgFrictionClimbFrictionStrength;   // +0x220 / +0x218
	const float RightStrength = bRightGrip ? *Config->CfgFrictionClimbGripFrictionStrength : *Config->CfgFrictionClimbFrictionStrength;
	if (State.FrictionClimbTimer > 0.f) // +0xBFC
	{
		State.FrictionClimbTimer -= DT;
		if (State.FrictionClimbTimer <= 0.f)
		{
			State.FrictionClimbSlipTimer = Config->FrictionClimbSlipDuration;
			State.FrictionClimbTimer = -1.0f;
			return;
		}
		State.bFrictionClimbActive = true;
		if (State.FrictionClimbTimer < Config->FrictionClimbTimeLimitWeakening)
		{
			const float Alpha = State.FrictionClimbTimer / Config->FrictionClimbTimeLimitWeakening;
			LeftSettings.FrictionStrength = FMath::Max(LeftSettings.FrictionStrength, Alpha * LeftStrength);
			RightSettings.FrictionStrength = FMath::Max(Alpha * RightStrength, RightSettings.FrictionStrength);
		}
		else
		{
			LeftSettings.FrictionStrength = FMath::Max(LeftSettings.FrictionStrength, LeftStrength);
			RightSettings.FrictionStrength = FMath::Max(RightStrength, RightSettings.FrictionStrength);
		}
	}
	else
	{
		// hands pressing on opposing surfaces start a friction climb
		const double Facing = Left.Hit.ImpactNormal | Right.Hit.ImpactNormal;
		if (Facing < (double)Config->StrongFrictionClimbImpactSurfaceAngleThreshold) // +0x228
		{
			State.bFrictionClimbActive = true;
			State.FrictionClimbTimer = -1.0f;
		}
		if (!State.bFrictionClimbActive)
		{
			if (Facing >= (double)Config->WeakFrictionClimbImpactSurfaceAngleThreshold) // +0x22C
			{
				return;
			}
			State.bFrictionClimbActive = true;
			State.FrictionClimbTimer = Config->FrictionClimbTimeLimitWeakening + Config->FrictionClimbTimeLimitStrong; // +0x234 + +0x230
		}
		LeftSettings.FrictionStrength = FMath::Max(LeftStrength, LeftSettings.FrictionStrength);
		RightSettings.FrictionStrength = FMath::Max(RightStrength, RightSettings.FrictionStrength);
	}
	RightSettings.bGrabFriction = true;
	LeftSettings.bGrabFriction = true;
}

// 0x145523510
float FA2RollbackPaddleMovement::ComputeSurfaceFrictionStrength(const FRollbackPlayerInputs& Input, const FRollbackPlayerState& State, const URollbackPlayerConfig* Config,
	float FrictionStrength, int32 Hand) const
{
	const FHandContactPoint& Contact = State.HandContacts[Hand];
	const FVector Normal = AVRPawnSlide::FacingImpactNormal(Contact.Hit);
	if (!IsHandMovingAlongSurface(Input, State, Hand, Normal) && !Contact.bSlidePaddling)
	{
		return FrictionStrength;
	}
	const FVector VelocityDir = (State.Velocity - Normal * (State.Velocity | Normal)).GetSafeNormal();
	const FVector HandMove = GetHandCollisionTransform(State, Hand, false).GetTranslation() - Contact.LastFreeHandLocation; // pawn space
	if (State.PaddlingSettings[Hand].Byte0D && Contact.ContactTime > 0.38f)
	{
		return FrictionStrength;
	}
	// direction the hand pulled the body since touching down (world space)
	const FVector Pull = -State.Rotation.RotateVector(HandMove);
	const FVector PullPlanarDir = (Pull - Normal * (Pull | Normal)).GetSafeNormal();
	const float PullCos = (float)(PullPlanarDir | VelocityDir);
	const float PullAngle = FMath::Acos(PullCos >= -1.0f ? FMath::Min(PullCos, 1.0f) : -1.0f); // acosf
	const FVector HandMoveDir = (-Pull).GetSafeNormal();
	const float IntoCos = (float)-(Normal | HandMoveDir);
	const float IntoAngle = FMath::Acos(IntoCos >= -1.0f ? FMath::Min(IntoCos, 1.0f) : -1.0f);
	float IntoScale = 1.0f;
	if (IntoAngle >= 0.34906584f) // 20 deg
	{
		if (IntoAngle < 0.69813168f) // 40 deg
		{
			IntoScale = (IntoAngle - 0.34906584f) * 2.864789f;
		}
	}
	else
	{
		IntoScale = 0.f;
	}
	float AlongScale = 1.0f;
	float BackScale = 0.f;
	if (PullAngle >= 0.34906584f)
	{
		if (PullAngle <= 1.0471976f) // 60 deg
		{
			AlongScale = (PullAngle - 0.34906584f) * 1.4323944f;
		}
		else
		{
			BackScale = 1.0f;
			if (PullAngle < 1.7453293f) // 100 deg
			{
				BackScale = (PullAngle - 1.0471976f) * 1.4323945f;
			}
		}
	}
	else
	{
		AlongScale = 0.f;
	}
	return ((IntoScale * IntoScale) * (IntoScale * IntoScale) * BackScale + AlongScale * IntoScale) * FrictionStrength;
}

// 0x145544880
void FA2RollbackPaddleMovement::UpdateHandContactHaptics(const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config, int32 Hand,
	float CorrectionSpeed, float HandSpeed)
{
	const FRollbackPlayerGrabberState& Grabber = Hand == 1 ? State.RightGrabber : State.LeftGrabber;
	USphereComponent* HandCollision = Hand != 0 ? Player->RightHandCollision : Player->LeftHandCollision;
	float Amplitude = 0.f;
	FHandContactPoint& Contact = State.HandContacts[Hand];
	if (Grabber.CurrentGrabbable == nullptr && Contact.bColliding)
	{
		const bool bFrictionHaptics = *Config->CfgGrabIncreasesFriction && !*Config->CfgEnableMagnetHands; // +0xE8, +0xF0
		if (bFrictionHaptics && Contact.bSliding && Contact.SlidingFrictionStrength > 2000.f)
		{
			CorrectionSpeed = FMath::Max(CorrectionSpeed, 65.f);
		}
		const float RawCorrectionSpeed = CorrectionSpeed;
		if (Contact.HapticCorrectionSpeed > 1e-8f) // +0x274
		{
			CorrectionSpeed = (Contact.HapticCorrectionSpeed + CorrectionSpeed) * 0.5f;
		}
		Contact.HapticCorrectionSpeed = RawCorrectionSpeed;
		float Impact = FMath::Max(FMath::Min(CorrectionSpeed * 0.0080000004f, 1.f), 0.f);
		Impact = Impact * (Impact * Impact);

		// surface texture: 4-octave Perlin noise of the hand location in the contact plane
		const FVector SurfaceNormal = Contact.Hit.Normal;
		const FVector HandLocation = HandCollision->GetComponentLocation();
		FVector TangentA = FVector::UpVector - SurfaceNormal * (SurfaceNormal | FVector::UpVector); // 0x1495cc310
		if (!(TangentA.Size() > (double)0.1f))
		{
			TangentA = FVector::ForwardVector - SurfaceNormal * (SurfaceNormal | FVector::ForwardVector); // 0x1495cc340
		}
		TangentA.Normalize();
		FVector TangentB = TangentA ^ SurfaceNormal;
		TangentB.Normalize();
		const FVector2D NoiseLocation(TangentB | HandLocation, TangentA | HandLocation);
		const float Noise0 = FMath::PerlinNoise2D(NoiseLocation); // 0x1410a5ba0
		const FVector2D NoiseOffset = NoiseLocation + 3000.0;
		const float Noise1 = FMath::PerlinNoise2D(NoiseOffset + NoiseOffset);
		const float Noise2 = FMath::PerlinNoise2D(NoiseOffset * 4.0);
		const float Noise3 = FMath::PerlinNoise2D(NoiseOffset * 8.0);
		const float Noise = (Noise3 * 0.125f + Noise2 * 0.25f) + (Noise1 * 0.5f + Noise0);

		const float SpeedRef = A2RollbackPaddle::MomentumTransferRange; // 0x1496f9458
		float SpeedAlpha = FMath::Max(FMath::Min((HandSpeed - SpeedRef * 0.40000001f) / (SpeedRef * 4.f - SpeedRef * 0.40000001f), 1.f), 0.f);
		SpeedAlpha *= SpeedAlpha;
		float GripScale = 0.62f;
		if (*Config->CfgGrabIncreasesFriction && ((Input.LeftHand.bGrab && Hand == 0) || (Input.RightHand.bGrab && Hand == 1)))
		{
			GripScale = 0.f;
		}
		if (bFrictionHaptics && Contact.bSliding && Contact.SlidingFrictionStrength > 2000.f)
		{
			Amplitude = FMath::Max(Noise * 0.60000002f * SpeedAlpha, Impact);
		}
		else
		{
			Amplitude = FMath::Max(((1.f - GripScale) * Noise * 0.60000002f + GripScale * 0.1f) * SpeedAlpha, Impact);
		}
		if (Contact.bSliding && Contact.bCarving && Contact.CarvingTurnForce >= 0.89999998f)
		{
			Amplitude = 1.f;
		}
	}
	// the side assist overrides the contact haptics
	State.ControllerHapticsOutput[Hand] = Contact.SideAssistScale <= 0.f ? Amplitude : Contact.SideAssistScale * 0.34999999f; // +0xE28
}

// ---------------------------------------------------------------------------------------------------------------------------------
// Grabbing

// 0x145554e00
bool FA2RollbackGrabbingMovement::ReleaseGrab(FRollbackPlayerState& State, int32 Hand, FRollbackPlayerGrabberState& Grabber, const URollbackPlayerConfig* Config, bool bForced)
{
	UGrabbableComponent* Grabbable = Grabber.CurrentGrabbable;
	if (Grabbable == nullptr)
	{
		return false;
	}
	if (Grabbable->bIsClimbable) // +0x271
	{
		Player->ClimbingMovement.EndClimb(State, Hand, Config, bForced); // +0x10E8
		Grabber.CurrentGrabbable->BroadcastEndClimb(Hand != 0 ? Player->Pawn->RightGrabber : Player->Pawn->LeftGrabber); // +0x19F0 / +0x19E8
	}
	else
	{
		ReleaseProp(State, Hand, Grabber, Grabbable, bForced);
	}
	Grabber.CurrentGrabbable->ClearGrabber(Hand != 0 ? Player->Pawn->RightGrabber : Player->Pawn->LeftGrabber);
	Grabber.CurrentGrabbable->GrabberRef = nullptr; // +0x280
	Grabber.bQueuedToBecomeValidToGrabAgain = true;
	if (Grabber.CurrentGrabbable != nullptr && Grabber.CurrentGrabbable->bIsPooledGrabbable) // +0x270
	{
		Player->GetWorld()->GetSubsystem<UGrabbableComponentCache>()->ReturnToPool(Grabber.CurrentGrabbable); // 0x14551e120
	}
	Grabber.CurrentGrabbable = nullptr;
	return true;
}

// vtable slot 2, 0x14554ff20
void FA2RollbackGrabbingMovement::Simulate(double DT, double WorldTime, const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config)
{
	if (State.DisableGrabTimer > 0.f) // +0xD30
	{
		if (State.LeftGrabber.CurrentGrabbable != nullptr)
		{
			ReleaseGrab(State, 0, State.LeftGrabber, Config, false);
		}
		if (State.RightGrabber.CurrentGrabbable != nullptr)
		{
			ReleaseGrab(State, 1, State.RightGrabber, Config, false);
		}
		State.DisableGrabTimer -= (float)DT;
		if (State.DisableGrabTimer < 0.f)
		{
			State.DisableGrabTimer = 0.f;
		}
		return;
	}

	UpdateGrabber(State, 0, State.LeftGrabber, *Config->CfgEnableStaticGrabbing);  // +0x1B8
	UpdateGrabber(State, 1, State.RightGrabber, *Config->CfgEnableStaticGrabbing);
	if (Input.LeftHand.bGrab) // +0xD4
	{
		if (!State.LeftGrabber.bQueuedToBecomeValidToGrabAgain && State.LeftGrabber.CurrentGrabbable == nullptr)
		{
			UGrabbableComponent* Grabbable = FindGrabbable(State, 0, State.LeftGrabber);
			if (Grabbable != nullptr && !Grabbable->IsGrabDisabled())
			{
				BeginGrab(State, 0, State.LeftGrabber, Config, Grabbable);
			}
		}
	}
	else
	{
		State.LeftGrabber.bQueuedToBecomeValidToGrabAgain = false;
	}
	if (Input.RightHand.bGrab) // +0x144
	{
		if (!State.RightGrabber.bQueuedToBecomeValidToGrabAgain && State.RightGrabber.CurrentGrabbable == nullptr)
		{
			UGrabbableComponent* Grabbable = FindGrabbable(State, 1, State.RightGrabber);
			if (Grabbable != nullptr && !Grabbable->IsGrabDisabled())
			{
				BeginGrab(State, 1, State.RightGrabber, Config, Grabbable);
			}
		}
	}
	else
	{
		State.RightGrabber.bQueuedToBecomeValidToGrabAgain = false;
	}
	UpdateHeld(State, 0, Config);
	UpdateHeld(State, 1, Config);
	if (State.LeftGrabber.IsHoldingProp() && State.LeftGrabber.CurrentGrabbable != nullptr && !Input.LeftHand.bGrab)
	{
		ReleaseGrab(State, 0, State.LeftGrabber, Config, false);
	}
	if (State.RightGrabber.IsHoldingProp() && State.RightGrabber.CurrentGrabbable != nullptr && !Input.RightHand.bGrab)
	{
		ReleaseGrab(State, 1, State.RightGrabber, Config, false); // inlined in shipping
	}
}

// 0x145545c80. The rollback form of the 22284 UGrabComponent::UpdatePotentialGrabs: a sphere overlap at the hand's grab point.
void FA2RollbackGrabbingMovement::UpdateGrabber(FRollbackPlayerState& State, int32 Hand, FRollbackPlayerGrabberState& Grabber, bool bEnableStaticGrabbing)
{
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldDynamic)); // 0x1438c3a90(1)
	if (bEnableStaticGrabbing)
	{
		ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic));
	}
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_GameTraceChannel2)); // 15 = "PropObject"
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(Player->Pawn); // +0x1050
	Grabber.PotentialGrabs.Reset(); // +0x70
	const FVector GrabPoint = State.GetHandTransform(Hand, true).TransformPosition(FVector(1.5, 0.0, -3.0)); // 0x14552e0e0; 0x14867dbb0
	UKismetSystemLibrary::SphereOverlapComponents(Player->GetWorld(), GrabPoint, Float24, ObjectTypes, nullptr, ActorsToIgnore,
		reinterpret_cast<TArray<UPrimitiveComponent*>&>(Grabber.PotentialGrabs)); // radius +0x24
}

// 0x14552dc70. The 22284 UGrabComponent::GetGrabbableForPrimitive (0x1454ad800[22284]); pooled grabbables flag at +0x270.
UGrabbableComponent* FA2RollbackGrabbingMovement::GetGrabbableForPrimitive(UPrimitiveComponent* Primitive) const
{
	TArray<USceneComponent*> Children;
	Primitive->GetChildrenComponents(false, Children); // 0x1437c9c50
	for (USceneComponent* Child : Children)
	{
		if (Child->IsA(UGrabbableComponent::StaticClass()))
		{
			UGrabbableComponent* Grabbable = Cast<UGrabbableComponent>(Child);
			if (!Grabbable->bIsPooledGrabbable) // +0x270
			{
				return Grabbable;
			}
		}
		else if (Child->IsA(UGrabbableReference::StaticClass()))
		{
			UGrabbableReference* Reference = Cast<UGrabbableReference>(Child);
			if (Reference->BaseGrabbable != nullptr && (Reference->bFollowRefEvenIfAlreadyGrabbed || !Reference->BaseGrabbable->bIsGrabbed)) // +0x240 / +0x248 / +0x272
			{
				return Reference->BaseGrabbable;
			}
		}
	}
	return nullptr;
}

// 0x14553c350. The 22284 UGrabComponent::FindOverrideGrabbable on the rollback grabber.
UGrabbableComponent* FA2RollbackGrabbingMovement::FindOverrideGrabbable(FRollbackPlayerGrabberState& Grabber, bool bForce)
{
	const bool bAllowDiscOverride = *A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(Player->GetOwner()), A2ConfigKeys::canHold) || bForce; // 0x149d717c8
	for (UPrimitiveComponent* Primitive : Grabber.PotentialGrabs)
	{
		if (Primitive == nullptr)
		{
			continue;
		}
		UGrabbableComponent* Grabbable = GetGrabbableForPrimitive(Primitive);
		if (Grabbable == nullptr || !IsValid(Grabbable)
			|| (Grabbable->bRequireTeamToGrab && Player->Pawn->TeamComponent->GetPawnTeamIndex() == -1) // +0x264; 0x1453c74d0 on +0x1A28
			|| !Grabbable->bAllowOverrideGrab || Grabbable->bIsFrozen) // +0x265 / +0x273
		{
			continue;
		}
		const bool bGrabbableNow = !Grabbable->bDisableLocalGrabbing && !Grabbable->bDisableGrabbing && Grabbable->GrabDisabledUntilTime <= Grabbable->GetWorld()->TimeSeconds;
		if (!bGrabbableNow && !Grabbable->bAllowPaddling) // +0x266
		{
			continue;
		}
		if (!bAllowDiscOverride)
		{
			continue;
		}
		if (ADiscEntity* Disc = Cast<ADiscEntity>(Grabbable->GetOwner()))
		{
			if (!Disc->bIsPersonalBall) // +0x302
			{
				return Grabbable;
			}
			if (Disc->PlayerWhoSpawnedThisBall != nullptr && Disc->PlayerWhoSpawnedThisBall->PlayerIndex == Player->Pawn->PlayerIndex) // +0x490, +0x16FB
			{
				return Grabbable;
			}
		}
	}
	return nullptr;
}

// 0x14553be30. The 22284 UGrabComponent::FindBestGrabbable on the rollback grabber (no line-of-sight test; pooled grabbables become climbable).
UGrabbableComponent* FA2RollbackGrabbingMovement::FindGrabbable(FRollbackPlayerState& State, int32 Hand, FRollbackPlayerGrabberState& Grabber)
{
	if (UGrabbableComponent* OverrideGrabbable = FindOverrideGrabbable(Grabber, false)) // 0x14553c350
	{
		return OverrideGrabbable;
	}
	AVRPawn* Pawn = Player->Pawn;
	for (UPrimitiveComponent* Primitive : Grabber.PotentialGrabs)
	{
		if (Primitive == nullptr)
		{
			continue;
		}

		// "TeamOnly" actors / components are only grabbable by the team whose index is also a tag on them
		bool bBlockedByTeamTag = false;
		if (Primitive->GetOwner()->ActorHasTag(FName("TeamOnly"))
			&& !Primitive->GetOwner()->ActorHasTag(FName(FStringView(FString::FromInt(Pawn->TeamComponent->GetPawnTeamIndex())))))
		{
			bBlockedByTeamTag = true;
		}
		if (!bBlockedByTeamTag && Primitive->ComponentHasTag(FName("TeamOnly"))
			&& !Primitive->ComponentHasTag(FName(FStringView(FString::FromInt(Pawn->TeamComponent->GetPawnTeamIndex())))))
		{
			bBlockedByTeamTag = true;
		}
		if (bBlockedByTeamTag)
		{
			continue;
		}

		if (AVRPawn* OtherPawn = Cast<AVRPawn>(Primitive->GetOwner()))
		{
			if (!Pawn->bCanGrabOtherPawns) // +0xF38
			{
				continue;
			}
			// both teamless or both on a team (sign of the team index)
			if ((uint8)Pawn->TeamComponent->GetPawnTeamIndex() >> 7 != (uint8)OtherPawn->TeamComponent->GetPawnTeamIndex() >> 7)
			{
				continue;
			}
			if (!*A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(Player->GetOwner()), A2ConfigKeys::enableEnemyPlayerGrab) // 0x149d714c8
				&& OtherPawn->TeamComponent->GetPawnTeamIndex() != Pawn->TeamComponent->GetPawnTeamIndex())
			{
				continue;
			}
			if (OtherPawn->IsOverlappingAnyPersonalBubble()) // 0x1455b61c0
			{
				continue;
			}
		}
		if (Cast<ADiscEntity>(Primitive->GetOwner()) != nullptr && !*A2ConfigValuePtr<const bool>(UA2Config::GetConfigValues(Player->GetOwner()), A2ConfigKeys::canHold))
		{
			continue;
		}

		UGrabbableComponent* Grabbable = GetGrabbableForPrimitive(Primitive); // 0x14552dc70
		if (Grabbable == nullptr)
		{
			// plain meshes get a pooled AGrabbableActor snapped onto them (shipping also tests UBodySetup, which a primitive never is)
			if (!Primitive->IsA(UMeshComponent::StaticClass()) && !Primitive->IsA(UBodySetup::StaticClass()))
			{
				continue;
			}
			UGrabbableComponentCache* Cache = Player->GetWorld()->GetSubsystem<UGrabbableComponentCache>(); // 0x14551e120
			Grabbable = Cache->PopFromPool(); // 0x14557cee0 (shipping does not handle an empty pool)
			Grabbable->bIsClimbable = true; // +0x271
			Grabbable->GetOwner()->AttachToComponent(Primitive, FAttachmentTransformRules::SnapToTargetIncludingScale); // 0x1434e83e0, rules 0x149653b08 = {2,2,2,0}
			Grabbable->GetOwner()->SetActorLocation(State.GetHandTransform(Hand, true).GetTranslation(), false, nullptr, ETeleportType::None); // 0x14350cb10
		}
		if (!Grabbable->bIsFrozen && !Grabbable->bDisableLocalGrabbing && !Grabbable->bDisableGrabbing
			&& Grabbable->GrabDisabledUntilTime <= Grabbable->GetWorld()->TimeSeconds
			&& (!Grabbable->bRequireTeamToGrab || Pawn->TeamComponent->GetPawnTeamIndex() != -1))
		{
			return Grabbable;
		}
	}
	return nullptr;
}

// 0x145528440. Hand transform relative to the grabbable (unit scale); identity without a grabbable.
FTransform FA2RollbackGrabbingMovement::ComputeGrabOffset(FRollbackPlayerState& State, int32 Hand, FRollbackPlayerGrabberState& Grabber, UGrabbableComponent* Grabbable) const
{
	if (Grabbable == nullptr)
	{
		return FTransform::Identity;
	}
	const FTransform& GrabbableTransform = Grabbable->GetComponentTransform(); // +0x1E0
	const FQuat InverseRotation = GrabbableTransform.GetRotation().Inverse();
	const FVector Translation = InverseRotation.RotateVector(State.GetHandTransform(Hand, true).GetTranslation() - GrabbableTransform.GetTranslation())
		* FTransform::GetSafeScaleReciprocal(GrabbableTransform.GetScale3D());
	const FQuat Rotation = InverseRotation * State.GetHandTransform(Hand, true).GetRotation();
	return FTransform(Rotation, Translation, FVector::OneVector);
}

// 0x14553c510. The rollback form of the 22284 UGrabComponent::AttachGrabbable: the prop offset is kept in the grabber state.
void FA2RollbackGrabbingMovement::BeginHoldProp(FRollbackPlayerState& State, int32 Hand, FRollbackPlayerGrabberState& Grabber, UGrabbableComponent* Grabbable)
{
	if (Grabbable->bFixedGrabPoint) // +0x268
	{
		Grabber.GrabToHandTransform = Grabbable->GetRelativeTransform(); // 0x1437cd1e0
		Grabber.GrabToHandTransform.SetScale3D(Grabbable->GetOwner()->GetActorScale3D() * Grabber.GrabToHandTransform.GetScale3D()); // 0x1434f65c0
	}
	else
	{
		const USceneComponent* Root = Grabbable->GetOwner()->GetRootComponent(); // +0x1B0
		const FTransform& RootTransform = Root != nullptr ? Root->GetComponentTransform() : FTransform::Identity;
		Grabber.GrabToHandTransform = State.GetHandTransform(Hand, true).GetRelativeTransform(RootTransform);
	}
	if (UPrimitiveComponent* Primitive = Grabbable->GetOwner()->FindComponentByClass<UPrimitiveComponent>())
	{
		Primitive->SetPhysicsLinearVelocity(FVector::ZeroVector, false, NAME_None); // vtable +0x708
		if (UPropMovementComponent* PropMovement = Grabbable->GetOwner()->FindComponentByClass<UPropMovementComponent>()) // 0x14551dcf0
		{
			PropMovement->Velocity = FVector::ZeroVector;            // +0xC0
			PropMovement->bSimulationEnabled = false;                // +0x25C bit 2
			PropMovement->AngularVelocity = FVector::ZeroVector;     // +0x4E8
		}
	}
}

// 0x145554510. The rollback form of the 22284 UGrabComponent::TryGrab.
bool FA2RollbackGrabbingMovement::BeginGrab(FRollbackPlayerState& State, int32 Hand, FRollbackPlayerGrabberState& Grabber, const URollbackPlayerConfig* Config, UGrabbableComponent* Grabbable)
{
	AActor* GrabbableOwner = Grabbable->GetOwner();
	UA2PhysicsSync* Sync = GrabbableOwner->FindComponentByClass<UA2PhysicsSync>(); // vtable +0x6F0
	const bool bQueueGrab = Sync != nullptr && Sync->bRecentlyHeld; // +0x158
	if (Sync != nullptr)
	{
		if (Grabber.queuedToGrabPhysics != nullptr && Sync == Grabber.queuedToGrabPhysics && !Sync->IsOwningActor()) // +0x88, 0x14547ce20
		{
			return false;
		}
		if (!Sync->IsOwningActor())
		{
			if (!Grabbable->bAllowStealing && Sync->IsHeldByOtherActor()) // +0x267
			{
				return false;
			}
			Player->Pawn->AttemptTakeOwnershipProp(Grabbable->GetOwner(), Sync->PhysicsSyncRepData.owningActor, Sync->PhysicsSyncRepData.timestamp, true, Hand == 0);
			if (bQueueGrab)
			{
				Grabber.queuedToGrabPhysics = Sync;
				Grabber.timeQueuedToGrabPhysics = (float)Player->GetWorld()->TimeSeconds; // +0x80
				return false;
			}
			Sync->ClaimLocalOwnership(); // 0x1454925d0 (shipping passes Player->GetOwner(); the callee never reads it)
		}
		if (Sync == Grabber.queuedToGrabPhysics)
		{
			Grabber.queuedToGrabPhysics = nullptr;
		}
	}

	UGrabComponent* HandGrabComponent = Hand != 0 ? Player->Pawn->RightGrabber : Player->Pawn->LeftGrabber; // +0x19F0 / +0x19E8
	if (Grabbable->bIsGrabbed && Grabbable->Grabber != nullptr && Grabbable->Grabber != HandGrabComponent) // +0x272 / +0x278
	{
		// held by our other hand: release it there first
		if (Grabbable->Grabber->isLeftHand) // +0xEC
		{
			ReleaseGrab(State, 0, State.LeftGrabber, Config, false);
		}
		else
		{
			ReleaseGrab(State, 1, State.RightGrabber, Config, false);
		}
	}
	Grabber.GrabToHandTransform = ComputeGrabOffset(State, Hand, Grabber, Grabbable); // 0x145528440
	if (!Grabbable->bIsClimbable) // +0x271
	{
		BeginHoldProp(State, Hand, Grabber, Grabbable); // 0x14553c510
	}
	else
	{
		if (!Player->ClimbingMovement.BeginClimb(State, Hand, Config, Grabbable)) // +0x10E8, 0x145524e00
		{
			return false;
		}
		Grabbable->OnBeginClimb.Broadcast(HandGrabComponent); // 0x1455633e0 (+0x298)
		URollbackGrabberRef* GrabberRef = Hand == 0 ? Player->LeftGrabberRef.Get() : (Hand == 1 ? Player->RightGrabberRef.Get() : nullptr); // +0xFF0 / +0xFF8
		Grabbable->NewOnBeginClimb.Broadcast(GrabberRef, Grabbable); // 0x145572940 (+0x2A8)
	}
	if (Grabber.CurrentGrabbable == nullptr)
	{
		Grabber.CurrentGrabbable = Grabbable;
		if (Hand != 0)
		{
			Player->Pawn->ReleaseMagnetHands(false, true, false); // 0x1455c1770
		}
		else
		{
			Player->Pawn->ReleaseMagnetHands(true, false, false);
		}
	}
	State.ControllerHapticsOutput[Hand] = 0.5f; // +0xE28
	// 0x145570ba0: Grabber = HandGrabComponent, bIsGrabbed = true, OnGrabbed.Broadcast
	Grabbable->Grabber = HandGrabComponent;
	Grabbable->bIsGrabbed = true;
	Grabbable->OnGrabbed.Broadcast(HandGrabComponent); // +0x2C8
	Grabbable->GrabberRef = Hand == 0 ? Player->LeftGrabberRef.Get() : (Hand == 1 ? Player->RightGrabberRef.Get() : nullptr); // +0x280
	return Grabber.CurrentGrabbable != nullptr;
}

// 0x14554f200 (name INFERRED): releases Hand when the prop's grab point has been pushed further than DistanceFromGrabberBeforeBreakingGrip from the hand.
bool FA2RollbackGrabbingMovement::CheckHeldGripBreak(FRollbackPlayerState& State, int32 Hand, const URollbackPlayerConfig* Config, AActor* HeldActor, const FTransform& HandTransform)
{
	FRollbackPlayerGrabberState& Grabber = Hand == 1 ? State.RightGrabber : State.LeftGrabber; // +0xCA0 / +0xC10
	const USceneComponent* Root = HeldActor->GetRootComponent(); // +0x1B0
	const FTransform& RootTransform = Root != nullptr ? Root->GetComponentTransform() : FTransform::Identity;
	const FVector GripLocation = (Grabber.GrabToHandTransform * RootTransform).GetTranslation();
	const float BreakDistance = Grabber.CurrentGrabbable->DistanceFromGrabberBeforeBreakingGrip; // +0x538
	if (FVector::DistSquared(GripLocation, HandTransform.GetTranslation()) <= (double)(BreakDistance * BreakDistance))
	{
		return false;
	}
	ReleaseGrab(State, Hand, Grabber, Config, false); // 0x145554e00
	return true;
}

// 0x145545000. The rollback form of the 22284 UGrabComponent::UpdateHeldObject (0x1454BCC10[22284]), plus constrained movement.
void FA2RollbackGrabbingMovement::UpdateHeld(FRollbackPlayerState& State, int32 Hand, const URollbackPlayerConfig* Config)
{
	FRollbackPlayerGrabberState& Grabber = Hand == 1 ? State.RightGrabber : State.LeftGrabber;
	UGrabbableComponent* Grabbable = Grabber.CurrentGrabbable;
	if (Grabbable == nullptr)
	{
		return;
	}
	AActor* HeldActor = Grabbable->GetOwner(); // +0x98
	if (HeldActor == nullptr)
	{
		return;
	}
	UPrimitiveComponent* Primitive;
	if (UPropMovementComponent* PropMovement = HeldActor->FindComponentByClass<UPropMovementComponent>()) // 0x14551dcf0
	{
		Primitive = PropMovement->UpdatedPrimitive; // +0xB0
	}
	else
	{
		Primitive = Cast<UPrimitiveComponent>(HeldActor->GetRootComponent()); // +0x1B0
	}
	if (Primitive == nullptr || Primitive->GetCollisionObjectType() != ECC_GameTraceChannel2) // vtable +0x5A0, 15
	{
		return;
	}
	UPrimitiveComponent* PhysicsPrimitive = HeldActor->FindComponentByClass<UPrimitiveComponent>(); // 0x145461050
	if (PhysicsPrimitive == nullptr)
	{
		return;
	}
	PhysicsPrimitive->SetPhysicsLinearVelocity(FVector::ZeroVector, false, NAME_None);         // vtable +0x708
	PhysicsPrimitive->SetPhysicsAngularVelocityInRadians(FVector::ZeroVector, false, NAME_None); // vtable +0x718

	const FTransform HandTransform = State.GetHandTransform(Hand, true); // 0x14552e0e0
	const FTransform Target = Grabbable->ComputeHeldTransform(HeldActor, PhysicsPrimitive, HandTransform, Grabber.GrabToHandTransform); // 0x145586440
	FScopedMovementUpdate ScopedMovement(HeldActor->GetRootComponent(), EScopedUpdate::DeferredUpdates, true); // 0x1438bb0f0
	FHitResult Hit;
	HeldActor->SetActorLocation(Target.GetLocation(), true, &Hit, ETeleportType::None); // 0x14350cb10
	HeldActor->SetActorRotation(Target.GetRotation(), ETeleportType::None);            // 0x14350d9f0
	if (Hit.bBlockingHit)
	{
		const USceneComponent* Root = HeldActor->GetRootComponent();
		const FVector Current = Root != nullptr ? Root->GetComponentLocation() : FVector::ZeroVector;
		const FVector Delta = Target.GetLocation() - Current;
		const FVector Slide = Delta - Hit.Normal * (Delta | Hit.Normal);
		HeldActor->SetActorLocation(Current + Slide + Hit.Normal * (double)0.001f, true, nullptr, ETeleportType::None);
		if (Grabbable->ConstrainedMovement == EGrabbableConstrainedMovement::Free && CheckHeldGripBreak(State, Hand, Config, HeldActor, HandTransform)) // 0x14556c880
		{
			return;
		}
	}
	Grabbable->OnProcessHeld.Broadcast(Grabbable->Grabber); // 0x145579be0: +0x328 with +0x278
	if (Grabbable->ConstrainedMovement != EGrabbableConstrainedMovement::Free)
	{
		CheckHeldGripBreak(State, Hand, Config, HeldActor, HandTransform);
	}
}

// 0x14552a710. The rollback form of the 22284 UGrabComponent::DetachGrabbable (0x1454a8f10[22284], the throw): hand and pawn velocity from
// the rollback state, the prop movement's arm multiplier / cap, no velocity for constrained grabbables.
void FA2RollbackGrabbingMovement::ReleaseProp(FRollbackPlayerState& State, int32 Hand, FRollbackPlayerGrabberState& Grabber, UGrabbableComponent* Grabbable, bool bForced)
{
	AActor* GrabbableOwner = Grabbable->GetOwner(); // +0x98, unchecked
	UPrimitiveComponent* Primitive = GrabbableOwner->FindComponentByClass<UPrimitiveComponent>();
	UPropMovementComponent* PropMovement = GrabbableOwner->FindComponentByClass<UPropMovementComponent>();
	FVector ThrowVelocity = FVector::ZeroVector;
	FVector AngularVelocity = FVector::ZeroVector;
	const USceneComponent* Root = GrabbableOwner->GetRootComponent(); // +0x1B0
	const FVector OwnerLocation = Root != nullptr ? Root->GetComponentLocation() : FVector::ZeroVector;
	const FVector HandLocation = State.GetHandTransform(Hand, true).GetTranslation(); // 0x14552e0e0

	if (AVRPlayerController* Controller = Player->Pawn->vrController) // +0x1050, +0x1708
	{
		if (UGrabConfig* GrabConfig = Controller->activeGrabConfig) // +0x9B0
		{
			const double TimeFromPast = GrabConfig->useHistory ? (double)GrabConfig->historyMaxTime : (double)0.002f;
			const bool bApplyDampening = GrabConfig->useHistory && GrabConfig->allowReleaseDampening;
			FVector ControllerVelocity = FVector::ZeroVector;
			Controller->GetThrowVelocity(TimeFromPast, Hand == 0, bApplyDampening, ControllerVelocity, AngularVelocity); // 0x1455d3e10
			ControllerVelocity *= (double)100.0f; // 0x1496f9458
			const FVector WorldControllerVelocity = State.Rotation.RotateVector(ControllerVelocity); // +0x1F0
			FVector Throw = WorldControllerVelocity * (double)GrabConfig->linVelThrowMulti
				+ (AngularVelocity ^ (HandLocation - OwnerLocation)) * (double)GrabConfig->angVelIntoLinVelThrowMulti;
			const double ThrowSpeed = Throw.Size();
			if (ThrowSpeed > Float1C) // boost start
			{
				const float Boost = (((float)ThrowSpeed - Float1C) / (Float20 - Float1C)) * (GrabConfig->throwSpeedMultiplier - 1.0f) + 1.0f;
				Throw *= (double)(Boost >= 1.0f ? FMath::Min(Boost, GrabConfig->throwSpeedMultiplier) : 1.0f);
			}
			Throw = Throw.GetClampedToMaxSize(Float14); // max hand contribution
			if (PropMovement != nullptr)
			{
				Throw *= (double)PropMovement->ArmThrowSpeedMultiplier; // +0x154
				if (PropMovement->ArmMaxThrowSpeed > 0.0f)              // +0x158
				{
					Throw = Throw.GetClampedToMaxSize(PropMovement->ArmMaxThrowSpeed);
				}
			}
			ThrowVelocity = Throw + FVector(State.Velocity).GetClampedToMaxSize(Float18); // +0x450, max pawn contribution
			ThrowVelocity = ThrowVelocity.GetClampedToMaxSize(Float10); // max throw speed
		}
	}
	if (Grabbable->ConstrainedMovement != EGrabbableConstrainedMovement::Free) // 0x14556c880
	{
		ThrowVelocity = FVector::ZeroVector;
		AngularVelocity = FVector::ZeroVector;
	}
	if (Primitive != nullptr && !bForced && PropMovement != nullptr)
	{
		PropMovement->bSimulationEnabled = true;          // +0x25C |= 0x04
		PropMovement->bShouldUpdate = true;               // +0x122
		PropMovement->Velocity = ThrowVelocity;           // +0xC0
		PropMovement->AngularVelocity = -AngularVelocity; // +0x4E8
	}
	UGrabComponent* HandGrabComponent = Hand != 0 ? Player->Pawn->RightGrabber : Player->Pawn->LeftGrabber; // +0x19F0 / +0x19E8
	Grabber.CurrentGrabbable->OnThrown.Broadcast(HandGrabComponent, ThrowVelocity, -AngularVelocity); // 0x145590300 (+0x318)
}

// 0x14552a550. Drops both grabs, blocks grabbing for DisableGrabTime and the magnet hands for 1.5 s.
void FA2RollbackGrabbingMovement::ReleaseAllGrabs(FRollbackPlayerState& State, const URollbackPlayerConfig* Config, float DisableGrabTime)
{
	State.DisableGrabTimer = FMath::Max(DisableGrabTime, State.DisableGrabTimer); // +0xD30
	if (State.LeftGrabber.CurrentGrabbable != nullptr)
	{
		ReleaseGrab(State, 0, State.LeftGrabber, Config, false);
	}
	if (State.RightGrabber.CurrentGrabbable != nullptr)
	{
		ReleaseGrab(State, 1, State.RightGrabber, Config, false);
	}
	State.DisableMagnetHandsTimer = 1.5f; // +0xB98
	State.HandContacts[0].bGrabResetPending = true;
	State.HandContacts[0].GrabResetVector = FVector::ZeroVector;
	State.HandContacts[1].bGrabResetPending = true;
	State.HandContacts[1].GrabResetVector = FVector::ZeroVector;
}

// ---------------------------------------------------------------------------------------------------------------------------------
// Climbing

// vtable slot 2, 0x14554fce0
void FA2RollbackClimbingMovement::Simulate(double DT, double WorldTime, const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config)
{
	if (!State.LeftGrabber.IsHoldingProp() && State.LeftGrabber.CurrentGrabbable != nullptr && !Input.LeftHand.bGrab)
	{
		Player->GrabbingMovement.ReleaseGrab(State, 0, State.LeftGrabber, Config, false); // +0x10C0
	}
	if (!State.RightGrabber.IsHoldingProp() && State.RightGrabber.CurrentGrabbable != nullptr && !Input.RightHand.bGrab)
	{
		Player->GrabbingMovement.ReleaseGrab(State, 1, State.RightGrabber, Config, false); // inlined in shipping
	}
	if (State.bIsClimbing)
	{
		UpdateClimbing(Input, State, Config, (float)DT);
	}
}

// 0x1455281b0
float FA2RollbackClimbingMovement::GetHandDistanceInGrabbable(int32 Hand, const UGrabbableComponent* Grabbable) const
{
	if (Grabbable == nullptr || Grabbable->GetAttachParent() == nullptr) // +0xB8
	{
		return 100.0f;
	}
	const USphereComponent* Sphere = Hand != 0 ? Player->RightHandCollision : Player->LeftHandCollision; // +0x1008 / +0x1010
	return Grabbable->GetComponentTransform().InverseTransformPosition(Sphere->GetComponentLocation()).Size();
}

// 0x145524e00. The rollback form of the 22284 AVRPawn::BeginClimb (0x1454dd820[22284]).
bool FA2RollbackClimbingMovement::BeginClimb(FRollbackPlayerState& State, int32 Hand, const URollbackPlayerConfig* Config, UGrabbableComponent* Grabbable)
{
	if (State.CurrentClimber >= 0) // +0xD34
	{
		const int32 Climber = State.CurrentClimber;
		Player->GrabbingMovement.ReleaseGrab(State, Climber, Climber == 1 ? State.RightGrabber : State.LeftGrabber, Config, true); // +0x10C0
	}
	State.velocityOnStartedClimbing = State.Velocity;          // +0xD38
	State.ClimbableReferenceVel = FVector::ZeroVector;          // +0xD68
	const FVector HandLocation = State.GetHandTransform(Hand, true).GetTranslation();
	State.ClimbableToHandOffset = Player->GrabbingMovement.ComputeGrabOffset(State, Hand, Hand == 1 ? State.RightGrabber : State.LeftGrabber, Grabbable)
		.GetTranslation(); // +0xD50, 0x145528440
	State.InitialHandCollisionToHandSceneOffsetLength = GetHandDistanceInGrabbable(Hand, Grabbable); // +0xDD0, 0x1455281b0
	State.ClimbablePrevGrabLocation = HandLocation;             // +0xDB0
	State.InitialClimbableToHandOffsetLength = (float)State.ClimbableToHandOffset.Size(); // +0xDCC

	bool bPredictedSeparation = false;
	bool bPredictedTackle = false;
	bool bTackleInitiator = false;
	bool bForceRelease = false;
	bool bLeeching = false;
	FVector SeparationDirection = FVector::ZeroVector;
	FVector TackleMomentum = FVector::ZeroVector;
	bool bSameTeam = false;
	AVRPawn* Pawn = Player->Pawn; // +0x1050
	if (AVRPawn* OtherPawn = Cast<AVRPawn>(Grabbable->GetOwner()))
	{
		const FHandContactPoint& Contact = State.HandContacts[Hand];
		if (!Contact.GrabResetVector.IsNearlyZero(0.0001) && !Contact.bGrabResetPending) // +0x888 / +0x8A0 (stride 0x278)
		{
			return false;
		}
		if (OtherPawn->TeamComponent->GetPawnTeamIndex() == Pawn->TeamComponent->GetPawnTeamIndex()) // +0x1A28, 0x1453c74d0
		{
			bSameTeam = true;
		}
		UA2PlayerEntity* OtherEntity = OtherPawn->FindComponentByClass<UA2PlayerEntity>(); // vtable +0x6F0
		Pawn->ResolveClimbOnPlayer(State.velocityOnStartedClimbing, OtherPawn, bPredictedSeparation, SeparationDirection, bPredictedTackle, bTackleInitiator,
			TackleMomentum, bForceRelease, bLeeching); // 0x1455ca3d0
		if (bPredictedSeparation)
		{
			Player->GrabbingMovement.ReleaseGrab(State, Hand, Hand == 1 ? State.RightGrabber : State.LeftGrabber, Config, false);
			Player->GrabbingMovement.ReleaseAllGrabs(State, Config, 0.25f); // 0x14552a550, 0x147412f10
			State.SlipperyHandsTimer = FMath::Max(State.SlipperyHandsTimer, 0.25f); // +0xB9C
			State.Velocity += SeparationDirection * 50.0;
			State.currentPushOffMomentum = State.Velocity; // +0xB68
			Pawn->Server_OnClimbActor(State.velocityOnStartedClimbing, OtherPawn, false, true, false, false, false, TackleMomentum); // 0x1453a5ce0
			return false;
		}
		if (bPredictedTackle)
		{
			if (!bLeeching && *Config->CfgStunOnTackle) // +0x250
			{
				Player->GrabbingMovement.ReleaseAllGrabs(State, Config, *Config->CfgTackleDisableGrabTime); // +0x290
			}
			State.lastMomentumTransferPlayer = OtherPawn; // +0xDE0
			OtherEntity->SetLocalVelocityOverride(TackleMomentum); // 0x1454ac610
			const FTransform HandTransform = State.GetHandTransform(Hand, true);
			if (bTackleInitiator)
			{
				const FVector Recoil = -TackleMomentum;
				if (*Config->CfgStunOnTackle && Recoil.Size() > 0.0)
				{
					Player->GrabbingMovement.ReleaseAllGrabs(State, Config, *Config->CfgTackleDisableGrabTime);
				}
				State.SlipperyHandsTimer = FMath::Max(*Config->CfgTackleDisableGrabTime * 0.5f, State.SlipperyHandsTimer);
				State.Velocity += Recoil;
				State.currentPushOffMomentum = State.Velocity;
				State.bOnPlayerTackled = true; // +0xEB0
				FA2TackleEvent& Tackle = State.OnPlayerTackled; // +0xEB8
				Tackle.Tackler = Pawn;
				Tackle.Tacklee = OtherPawn;
				Tackle.TacklersSpeed = 0.f;
				Tackle.TackleesSpeed = 0.f;
				Tackle.MomentumTransferImpulse = Recoil;
				Tackle.PointOfContact = HandTransform.GetTranslation();
				Tackle.bForceRelease = true; // 0x101 word store
				Tackle.bFailedTackle = true;
				Tackle.bLeeching = false;
				if (bForceRelease)
				{
					Pawn->Server_OnClimbActor(State.velocityOnStartedClimbing, OtherPawn, false, false, true, true, true, TackleMomentum);
					return false;
				}
			}
		}
		else if (OtherEntity->GetCurrentReplicatedVelocity().Size() > (double)*Config->CfgClampSpeedOnGrabbed) // 0x1454bf830, +0x248
		{
			OtherEntity->SetLocalVelocityClamp(*Config->CfgClampSpeedOnGrabbed, 0.5f); // 0x1454ac520
		}
	}

	FHandContactPoint& Contact = State.HandContacts[Hand];
	Contact.bGrabResetPending = true;
	Contact.GrabResetVector = FVector::ZeroVector;
	Pawn->Server_OnClimbActor(State.velocityOnStartedClimbing, Grabbable->GetOwner(), true, bPredictedSeparation, bPredictedTackle, bTackleInitiator, bForceRelease, TackleMomentum);
	State.bIsClimbing = true;           // +0xDC8
	State.CurrentClimber = (int8)Hand;
	if (!bSameTeam)
	{
		State.timeBeganClimbing = State.WorldTime; // +0xDD8
	}
	State.ProjectionBoostLastPushOffVector = FVector::ZeroVector; // +0xBA0
	if (Grabbable->GetIsGrabConveyor()) // 0x14556e580
	{
		State.bOutputConveyorStateChanged = true; // +0xF08
		State.bOutputIsOnConveyor = true;         // +0xF0A
		State.bOutputConveyorIsGrindRail = Grabbable->GetIsConveyorGrindRail(); // +0xF09, 0x14556e530
		(State.CurrentClimber == 0 ? Player->LeftHandCollision : Player->RightHandCollision)->SetCollisionEnabled(ECollisionEnabled::NoCollision); // vtable +0x730
	}
	return true;
}

// 0x14552b2a0. The rollback form of the 22284 AVRPawn::EndClimb (0x1454E7470[22284]); the release-damping step is gone in 31419.
void FA2RollbackClimbingMovement::EndClimb(FRollbackPlayerState& State, int32 Hand, const URollbackPlayerConfig* Config, bool bForced)
{
	if (Hand != State.CurrentClimber) // +0xD34
	{
		return;
	}
	FRollbackPlayerGrabberState& Grabber = Hand == 1 ? State.RightGrabber : State.LeftGrabber;
	if (UGrabbableComponent* Grabbable = Grabber.CurrentGrabbable)
	{
		if (!bForced)
		{
			// the hand's relative velocity over the last 0.05 s, negated and rotated into world space
			const FVector Velocity = State.Velocity; // +0x450
			AVRPawn* Pawn = Player->Pawn; // +0x1050
			const FVector Release = State.Rotation.RotateVector(-Pawn->HandRelativeVelocitySamplers[Hand].GetAverage(0.05f)); // +0x838 + Hand * 0x40, 0x14556c490; +0x1F0
			FRollbackPlayerGrabberState& Climber = State.CurrentClimber == 1 ? State.RightGrabber : State.LeftGrabber;
			if (Climber.CurrentGrabbable != nullptr && Cast<APawn>(Climber.CurrentGrabbable->GetOwner()) != nullptr) // 0x14552f170
			{
				// climbing a player: keep the fling, capped by regrabPushoffSpeedCurve at |Velocity| / 100, scaled by 100
				float MaxSpeed = 400.0f; // 0x147f21e9c
				if (Pawn->regrabPushoffSpeedCurve != nullptr) // +0xF20
				{
					MaxSpeed = Pawn->regrabPushoffSpeedCurve->GetFloatValue((float)(Velocity.Size() * (1.0 / (double)100.0f))) * 100.0f; // 0x143854820, 0x1496f9458
				}
				State.SetVelocity(Velocity + Release.GetClampedToMaxSize(MaxSpeed), false); // 0x14554eb90
			}
			else
			{
				State.currentPushOffMomentum = State.ClimbableReferenceVel; // +0xB68 <- +0xD68
				const FVector PushOff = Player->PaddleMovement.ComputePushOffVelocity(State, Config, Release + Velocity); // +0x1070, 0x145527c40
				State.climbablePreviousVel = PushOff;      // +0xD80
				State.climbablePreviousTotalVel = PushOff; // +0xD98
				State.Velocity = PushOff;                  // +0x450
				State.currentPushOffMomentum = PushOff;    // +0xB68
			}
		}
		if (Grabbable->GetIsGrabConveyor()) // 0x14556e580
		{
			State.bOutputConveyorStateChanged = true; // +0xF08
			State.bOutputIsOnConveyor = false;        // +0xF0A
			State.bOutputConveyorIsGrindRail = Grabbable->GetIsConveyorGrindRail(); // +0xF09, 0x14556e530
			(State.CurrentClimber == 0 ? Player->LeftHandCollision : Player->RightHandCollision)->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics); // +0x1010 / +0x1008, vtable +0x730
		}
	}
	State.bIsClimbing = false;     // +0xDC8
	State.CurrentClimber = -1;
	State.ClimbableReferenceVel = FVector::ZeroVector;     // +0xD68
	State.ClimbablePrevGrabLocation = FVector::ZeroVector; // +0xDB0
}

// 0x14553ed90. The rollback form of the 22284 AVRPawn climbing tick: follow the climbed point (plus conveyor drift), move the root, refresh the
// grab offset and take the climbable's (or the climbed player's) velocity.
void FA2RollbackClimbingMovement::UpdateClimbing(const FRollbackPlayerInputs& Input, FRollbackPlayerState& State, const URollbackPlayerConfig* Config, float DT)
{
	const int8 Climber = State.CurrentClimber; // +0xD34
	UGrabbableComponent* Grabbable = Climber >= 0 ? (Climber == 1 ? State.RightGrabber : State.LeftGrabber).CurrentGrabbable : nullptr;
	if (!State.bIsClimbing || Grabbable == nullptr) // +0xDC8
	{
		return;
	}
	int32 Hand;
	if (Climber != 0)
	{
		State.LastRightClimbingTime = State.WorldTime; // +0xDF0
		Hand = 1;
	}
	else
	{
		State.LastLeftClimbingTime = State.WorldTime; // +0xDE8
		Hand = 0;
	}
	const FVector HandLocation = State.GetHandTransform(Hand, true).GetTranslation(); // 0x14552e0e0
	const FVector RootLocation = State.Position; // +0x1D8
	const FVector ClimbPoint = Grabbable->GetComponentTransform().TransformPosition(State.ClimbableToHandOffset); // +0x1E0, +0xD50
	const FVector ConveyorVelocity = Grabbable->GetConveyorVelocity(HandLocation, State.Velocity); // +0x450
	const double DTd = (double)DT;
	FVector ConveyorDelta;
	if (Grabbable->GetIsConveyorGrindRail()) // 0x14556e530
	{
		// grind rails pick up speed along gravity
		UA2GravityComponent* Gravity = Player->Pawn->GravityComponent; // +0x1050, +0x1A20
		const double Downhill = ConveyorVelocity.GetSafeNormal() | Gravity->GetGravityDir().GetSafeNormal(); // 0x1453c6ed0
		const double Accel = (double)Gravity->GetGravityScale() * Downhill; // 0x1453b13b0
		ConveyorDelta = DTd * ConveyorVelocity + ConveyorVelocity.GetSafeNormal() * Accel * DTd * DTd;
	}
	else
	{
		ConveyorDelta = ConveyorVelocity * DTd;
	}
	const FVector NewClimbPoint = ClimbPoint + ConveyorDelta;
	State.ClimbableReferenceVel = (NewClimbPoint - State.ClimbablePrevGrabLocation) * (1.0 / DTd); // +0xD68, +0xDB0
	const FVector MoveDelta = (RootLocation - HandLocation + NewClimbPoint) - RootLocation;
	Player->PaddleMovement.DecayPushOffMomentum(Input, State, Config, DT, MoveDelta); // +0x1070, 0x145546280
	FHitResult Hit;
	Player->MoveRoot(Hit, MoveDelta); // inline 0x14552a650

	if (State.CurrentClimber < 0)
	{
		return;
	}
	FRollbackPlayerGrabberState& Grabber = Hand != 0 ? State.RightGrabber : State.LeftGrabber;
	const FVector NewHandLocation = State.GetHandTransform(Hand, true).GetTranslation();
	State.ClimbableToHandOffset = Player->GrabbingMovement.ComputeGrabOffset(State, Hand, Grabber, Grabbable).GetTranslation(); // +0x10C0, 0x145528440
	State.ClimbablePrevGrabLocation = NewHandLocation;
	if (Grabber.CurrentGrabbable != nullptr && Cast<APawn>(Grabber.CurrentGrabbable->GetOwner()) != nullptr) // 0x14552f170
	{
		AVRPawn* OtherPawn = Cast<AVRPawn>(Grabbable->GetOwner());
		if (UA2PlayerEntity* OtherEntity = OtherPawn->FindComponentByClass<UA2PlayerEntity>()) // 0x14551dca0 (shipping does not null-check the cast)
		{
			State.SetVelocity(OtherEntity->GetCurrentReplicatedVelocity(), false); // 0x1454bf830, 0x14554eb90
		}
	}
	else
	{
		State.Velocity = State.ClimbableReferenceVel;               // +0x450
		State.currentPushOffMomentum = State.ClimbableReferenceVel; // +0xB68
	}
	if (Grabbable->ShouldEndClimb(DTd * ConveyorDelta + NewHandLocation)) // 0x14537bb70 impl
	{
		Player->GrabbingMovement.ReleaseGrab(State, Hand, Grabber, Config, false); // 0x145554e00
	}
}
