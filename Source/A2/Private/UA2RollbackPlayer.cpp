// @reconstructed CL 31419
#include "UA2RollbackPlayer.h"

#include "ABallSimManager.h"
#include "AVRPawn.h"
#include "UA2PawnNetInputComponent.h"
#include "UGrabbableComponent.h"
#include "UPropMovementComponent.h"
#include "URollbackGrabberRef.h"
#include "URollbackPlayerConfig.h"
#include "UA2Config.h"
#include "A2ConfigSchema.h"
#include "Components/SphereComponent.h"
#include "Components/SceneComponent.h"
#include "Curves/CurveFloat.h"
#include "Engine/CollisionProfile.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "UObject/Package.h"

namespace
{
	// USceneComponent::bWantsOnUpdateTransform is protected in UE 5.4; shipping clears it inline (as in UA2GameObjectSceneManagerComponent).
	struct FRollbackSceneComponentAccess : public USceneComponent
	{
		static void ClearWantsOnUpdateTransform(USceneComponent* Component)
		{
			static_cast<FRollbackSceneComponentAccess*>(Component)->bWantsOnUpdateTransform = false;
		}
	};

	// Inline sequence shared by the three spheres of CreateCollisions (0x145529f00), after the profile and the radius.
	void SetupRollbackSphere(USphereComponent* Sphere)
	{
		Sphere->bNeverNeedsRenderUpdate = true;          // +0x91 |= 0x80
		Sphere->SetGenerateOverlapEvents(false);         // 0x143796f90
		Sphere->CanCharacterStepUpOn = ECB_No;           // +0x293
		Sphere->SetShouldUpdatePhysicsVolume(true);      // 0x1437dfdb0
		Sphere->SetCanEverAffectNavigation(false);       // 0x143717ce0
		// +0x195 |= 0x80, +0x196 = (+0x196 & 0xF6) | 1
		Sphere->bComputeBoundsOnceForGame = true;
		Sphere->bComputedBoundsOnceForGame = true;
		FRollbackSceneComponentAccess::ClearWantsOnUpdateTransform(Sphere);
	}
}

// ---------------------------------------------------------------------------------------------------------------------------------
// FA2RollbackVelocityTracker / FRollbackPlayerGrabberState / FRollbackPlayerState helpers

// 0x1454f99a0
void FA2RollbackVelocityTracker::Reset()
{
	CurrentIndex = 0;
	for (FVector& Delta : Deltas)
	{
		Delta = FVector::ZeroVector;
	}
}

// 0x145519010
void FA2RollbackVelocityTracker::AddDelta(const FVector& Delta)
{
	if (++CurrentIndex >= 8)
	{
		CurrentIndex = 0;
	}
	Deltas[CurrentIndex] = Delta;
}

// 0x1454f6310
FVector FA2RollbackVelocityTracker::GetAverageVelocity(int32 Count) const
{
	FVector Sum = FVector::ZeroVector;
	int32 Index = CurrentIndex;
	for (int32 i = 0; i < Count; ++i)
	{
		Sum += Deltas[Index];
		if (--Index <= 0)
		{
			Index = 7;
		}
	}
	return Sum * (89.99280057595392 / (double)Count);
}

// 0x1454f8900
FVector FA2RollbackVelocityTracker::GetLatestVelocity() const
{
	return Deltas[CurrentIndex] * 89.99280057595392;
}

// 0x14552f150
bool FRollbackPlayerGrabberState::IsHoldingClimbable() const
{
	return CurrentGrabbable != nullptr && CurrentGrabbable->bIsClimbable; // +0x271
}

// 0x145533520
bool FRollbackPlayerGrabberState::IsHoldingProp() const
{
	if (CurrentGrabbable == nullptr)
	{
		return false;
	}
	AActor* Owner = CurrentGrabbable->GetOwner(); // +0x98 (no slow path)
	if (Owner == nullptr)
	{
		return false;
	}
	USceneComponent* Moved;
	if (UPropMovementComponent* PropMovement = Owner->FindComponentByClass<UPropMovementComponent>()) // 0x14551dcf0
	{
		Moved = PropMovement->UpdatedComponent; // +0xB0
	}
	else
	{
		Moved = Cast<UPrimitiveComponent>(Owner->GetRootComponent());
	}
	return Moved != nullptr && Moved->GetCollisionObjectType() == ECC_GameTraceChannel2; // vtable +0x5A0, 15 = "PropObject"
}

// 0x14552e0e0
FTransform FRollbackPlayerState::GetHandTransform(int32 Hand, bool bWorldSpace) const
{
	const FRollbackPlayerHandState& HandState = Hand != 0 ? RightHandState : LeftHandState; // +0x270 / +0x230
	if (!bWorldSpace)
	{
		return FTransform(HandState.Rotation, HandState.Position, FVector::OneVector);
	}
	return FTransform(Rotation * HandState.Rotation, Rotation.RotateVector(HandState.Position) + Position, FVector::OneVector);
}

// 0x14554eb90
void FRollbackPlayerState::SetVelocity(const FVector& NewVelocity, bool bIgnoreLimit)
{
	if (SpeedLimit < 0.f || bIgnoreLimit) // +0x480
	{
		Velocity = NewVelocity;
		if (bIgnoreLimit)
		{
			currentPushOffMomentum = NewVelocity; // +0xB68
		}
		return;
	}
	float Speed = (float)NewVelocity.Size();
	if (Speed > SpeedLimit)
	{
		Speed = FMath::Min(SpeedLimit, Speed);
	}
	Velocity = NewVelocity.GetSafeNormal() * (double)Speed;
}

// 0x145522e90
void FRollbackPlayerState::AddImpulse(const FVector& Impulse, bool bAddToMomentum)
{
	QueuedImpulse += Impulse; // +0x10
	if (bAddToMomentum)
	{
		currentPushOffMomentum += Impulse; // +0xB68
	}
}

// ---------------------------------------------------------------------------------------------------------------------------------
// UA2RollbackPlayer

// ctor 0x145338790
UA2RollbackPlayer::UA2RollbackPlayer()
{
	// Byte0A8, the zeroed + default-constructed State (0x145339bd0), the PastStates / OfflineState / pointers and the module vptrs
	// are member initialisers; the Grabbing tuning (+0x10D0..+0x10E4) lives in FA2RollbackGrabbingMovement.
}

// vtable slot 119, 0x14552b8b0
void UA2RollbackPlayer::OnComponentDestroyed(bool bDestroyingHierarchy)
{
	Super::OnComponentDestroyed(bDestroyingHierarchy); // 0x143705b30
	if (RootCollision != nullptr)
	{
		RootCollision->DestroyComponent(false); // vtable +0x458
	}
	if (LeftHandCollision != nullptr)
	{
		LeftHandCollision->DestroyComponent(false);
	}
	if (RightHandCollision != nullptr)
	{
		RightHandCollision->DestroyComponent(false);
	}
}

// 0x145529f00
void UA2RollbackPlayer::CreateCollisions()
{
	RootCollision = NewObject<USphereComponent>(this); // 0x1411c32a0
	RootCollision->InitSphereRadius(10.0f);            // +0x550
	RootCollision->SetCollisionProfileName(FName(TEXT("FastPawn")), true); // vtable +0x738
	SetupRollbackSphere(RootCollision);
	USceneComponent* PawnRoot = Pawn->GetRootComponent(); // +0x1050 -> +0x1B0
	RootCollision->SetWorldLocation(PawnRoot != nullptr ? PawnRoot->GetComponentLocation() : FVector::ZeroVector);   // 0x1437e1670
	RootCollision->SetWorldRotation(PawnRoot != nullptr ? PawnRoot->GetComponentRotation() : FRotator::ZeroRotator); // 0x1437e2000
	RootCollision->RegisterComponent();                // 0x143713e90
	RootCollision->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform); // vtable +0x4C8, 0x149653b10

	LeftHandCollision = NewObject<USphereComponent>(this);
	LeftHandCollision->InitSphereRadius(Config->HandCollisionRadius); // Config +0x98
	LeftHandCollision->SetCollisionProfileName(UCollisionProfile::Pawn_ProfileName, true); // 0x149b1ac90
	LeftHandCollision->bReturnMaterialOnMove = true;   // +0x26A |= 0x40
	SetupRollbackSphere(LeftHandCollision);
	LeftHandCollision->RegisterComponent();
	LeftHandCollision->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);

	RightHandCollision = NewObject<USphereComponent>(this);
	RightHandCollision->InitSphereRadius(Config->HandCollisionRadius);
	RightHandCollision->SetCollisionProfileName(UCollisionProfile::Pawn_ProfileName, true);
	RightHandCollision->bReturnMaterialOnMove = true;
	SetupRollbackSphere(RightHandCollision);
	RightHandCollision->RegisterComponent();
	RightHandCollision->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);

	LeftGrabberRef = NewObject<URollbackGrabberRef>(this); // 0x14551e720
	LeftGrabberRef->Hand = PlayerLeftHand;
	LeftGrabberRef->GrabberState = &State.LeftGrabber;   // +0xCC0
	LeftGrabberRef->Player = this;
	RightGrabberRef = NewObject<URollbackGrabberRef>(this);
	RightGrabberRef->Hand = PlayerRightHand;
	RightGrabberRef->GrabberState = &State.RightGrabber; // +0xD50
	RightGrabberRef->Player = this;
}

// 0x145531820
void UA2RollbackPlayer::Init(AVRPawn* InPawn, UA2PawnNetInputComponent* InNetInputComponent)
{
	Pawn = InPawn;                                // +0x1050
	NetInputComponent = InNetInputComponent;      // +0x1048
	Config = NewObject<URollbackPlayerConfig>(GetOwner()); // +0xFE8
	CreateCollisions();
	SafeMoveUtil.Init(MOVECOMP_NoFlags, RootCollision);           // 0x145585ba0
	LeftHandMoveUtil.Init(MOVECOMP_NoFlags, LeftHandCollision);
	RightHandMoveUtil.Init(MOVECOMP_NoFlags, RightHandCollision);

	// Push-off speed curve from the four pushOffSpeedKey/Value pairs, linear keys.
	Config->PushOffSpeedCurve = NewObject<UCurveFloat>(GetTransientPackage()); // 0x1412e75f0, Config +0x118
	FRichCurve& Curve = Config->PushOffSpeedCurve->FloatCurve; // +0x30
	Curve.Reset(); // 0x143869170
	const FKeyHandle Key1 = Curve.AddKey(*reinterpret_cast<const float*>(UA2Config::GetConfigValuePtr(this, A2ConfigKeys::pushOffSpeedKey1)), *reinterpret_cast<const float*>(UA2Config::GetConfigValuePtr(this, A2ConfigKeys::pushOffSpeedValue1))); // 0x14384cb70
	const FKeyHandle Key2 = Curve.AddKey(*reinterpret_cast<const float*>(UA2Config::GetConfigValuePtr(this, A2ConfigKeys::pushOffSpeedKey2)), *reinterpret_cast<const float*>(UA2Config::GetConfigValuePtr(this, A2ConfigKeys::pushOffSpeedValue2)));
	const FKeyHandle Key3 = Curve.AddKey(*reinterpret_cast<const float*>(UA2Config::GetConfigValuePtr(this, A2ConfigKeys::pushOffSpeedKey3)), *reinterpret_cast<const float*>(UA2Config::GetConfigValuePtr(this, A2ConfigKeys::pushOffSpeedValue3)));
	const FKeyHandle Key4 = Curve.AddKey(*reinterpret_cast<const float*>(UA2Config::GetConfigValuePtr(this, A2ConfigKeys::pushOffSpeedKey4)), *reinterpret_cast<const float*>(UA2Config::GetConfigValuePtr(this, A2ConfigKeys::pushOffSpeedValue4)));
	Curve.SetKeyInterpMode(Key1, RCIM_Linear); // 0x14386d070
	Curve.SetKeyInterpMode(Key2, RCIM_Linear);
	Curve.SetKeyInterpMode(Key3, RCIM_Linear);
	Curve.SetKeyInterpMode(Key4, RCIM_Linear);

	USceneComponent* PawnRoot = InPawn->GetRootComponent(); // +0x1B0
	State.Position = PawnRoot != nullptr ? PawnRoot->GetComponentLocation() : FVector::ZeroVector;   // +0x288
	State.Rotation = PawnRoot != nullptr ? PawnRoot->GetComponentQuat() : FQuat::Identity;          // +0x2A0

	// Index of the local player's pawn on a client (first player controller's pawn), compared with this pawn's index below.
	uint8 LocalPlayerIndex = 0;
	if (GetOwner() != nullptr && GetOwner()->GetWorld() != nullptr && GetOwner()->GetWorld()->GetNetMode() == NM_Client) // 0x14402cf90 == 3
	{
		APawn* LocalPawn = GetOwner()->GetWorld()->GetFirstPlayerController()->GetPawn(); // 0x144027dc0 (unchecked), +0x2E0
		if (LocalPawn != nullptr && LocalPawn->IsA<AVRPawn>())
		{
			LocalPlayerIndex = static_cast<AVRPawn*>(LocalPawn)->PlayerIndex; // +0x16FB
		}
	}

	// Contacts and offline contacts: head, left hand, right hand, body.
	FBallSimContactState Contact;
	Contact.Index = 0;
	Contact.Position = FVector::ZeroVector;
	Contact.Rotation.CompressedValue = ABallSimManager::CompressQuat(FQuat::Identity); // 0x145326660 (cached identity)
	Contact.Velocity = FVector::ZeroVector;
	Contact.InstantVelocity = FVector::ZeroVector;
	Contact.ParentHMDVelocity = FVector::ZeroVector;
	Contact.PawnVelocity = FVector::ZeroVector;
	Contact.Colliding = false;
	Contact.bPushingPlayerBack = false;
	Contact.ContactDisabledTimer = 0.f;

	FBallSimOfflineContactState Offline;
	Offline.PlayerIndex = Pawn->PlayerIndex;
	Offline.IsLocalPlayer = LocalPlayerIndex == Pawn->PlayerIndex;
	Offline.RestingContactHapticMaxSize = 7;
	for (int32 i = 0; i < 7; ++i)
	{
		Offline.RestingContactHapticHistory.Add(0.f);
	}
	Offline.CurrentRestingHapticIndex = 0;
	Offline.PositionOffset = FVector::ZeroVector;

	static const struct { int8 Index; EBallSimContactType Type; EControllerHand Hand; } ContactSlots[4] =
	{
		{ 0, HEAD, EControllerHand::HMD },
		{ 1, HAND, EControllerHand::Left },
		{ 2, HAND, EControllerHand::Right },
		{ 3, BODY, EControllerHand::Special },
	};
	for (const auto& Slot : ContactSlots)
	{
		Contact.Index = Slot.Index;
		State.Contacts.Add(Contact);           // +0x360
		Offline.ContactType = Slot.Type;
		Offline.Hand = Slot.Hand;
		OfflineState.Contacts.Add(Offline);    // +0xFD0
	}

	State.HeadVelTracker.Reset();              // +0xD8
	State.HMDVelTracker.Reset();               // +0x1A0
	State.LeftHandContactVelTracker.Reset();   // +0x370
	State.RightHandContactVelTracker.Reset();  // +0x438

	ThrusterMovement.Init(this, State);        // +0x1080
	GravityMovement.Init(this, State);         // +0x1090
	BigChinMovement.Init(this, State);         // +0x10A0
	TurnMovement.Init(this, State);            // +0x10B0
	PaddleMovement.Init(this, State);          // +0x1070
	GrabbingMovement.Init(this, State);        // +0x10C0
	ClimbingMovement.Init(this, State);        // +0x10E8
}

// 0x1455514f0
void UA2RollbackPlayer::ApplyInputHandStates(const FRollbackPlayerInputs& Input)
{
	State.HMDRotation = Input.HMDRotation;                                                        // +0x150
	State.LeftHandState.Position = Input.LeftHand.Position;                                       // +0x68
	State.LeftHandState.Rotation = A2BallSim::DecompressQuat(Input.LeftHand.Rotation.CompressedValue);   // +0x80
	State.RightHandState.Position = Input.RightHand.Position;                                     // +0xD8
	State.RightHandState.Rotation = A2BallSim::DecompressQuat(Input.RightHand.Rotation.CompressedValue); // +0xF0
}

// 0x145555720
void UA2RollbackPlayer::UpdateContact(FBallSimContactState& Contact, const FTransform& Transform, const FVector& LocalOffset, bool bAddDelta,
	FA2RollbackVelocityTracker& Tracker, const FVector& ParentHMDVelocity, const FVector& PawnVelocity)
{
	const FVector OldPosition = Contact.Position;
	Contact.Position = Transform.GetRotation().RotateVector(LocalOffset) + Transform.GetTranslation(); // scale not applied
	Contact.Rotation.CompressedValue = ABallSimManager::CompressQuat(Transform.GetRotation());
	if (bAddDelta)
	{
		Tracker.AddDelta(Contact.Position - OldPosition);
	}
	Contact.Velocity = Tracker.GetAverageVelocity(2);
	Contact.InstantVelocity = Tracker.GetLatestVelocity();
	Contact.ParentHMDVelocity = ParentHMDVelocity;
	Contact.PawnVelocity = PawnVelocity;
}

// 0x1455551f0
void UA2RollbackPlayer::UpdateContacts(const FRollbackPlayerInputs& Input)
{
	const FVector HMDVelocity = State.HMDVelTracker.GetAverageVelocity(2);
	const FVector Velocity = State.Velocity;

	const FTransform HeadTransform(State.Rotation * State.HMDRotation, State.Position, FVector::OneVector);
	UpdateContact(State.Contacts[0], HeadTransform, FVector::ZeroVector, false, State.HeadVelTracker, HMDVelocity, Velocity);
	UpdateContact(State.Contacts[1], State.GetHandTransform(0, true), FVector(-1.5, -2.0, -4.0), true, State.LeftHandContactVelTracker, HMDVelocity, Velocity);  // 0x14867deb0
	UpdateContact(State.Contacts[2], State.GetHandTransform(1, true), FVector(-1.5, 2.0, -4.0), true, State.RightHandContactVelTracker, HMDVelocity, Velocity); // 0x14867dea0

	const FTransform BodyTransform(State.Rotation, State.Position, FVector::OneVector);
	UpdateContact(State.Contacts[3], BodyTransform, Input.BodyPos, false, State.HeadVelTracker, HMDVelocity, Velocity);
	State.Contacts[3].Rotation.CompressedValue = ABallSimManager::CompressQuat(
		A2BallSim::DecompressQuat(State.Contacts[3].Rotation.CompressedValue) * A2BallSim::DecompressQuat(Input.BodyRot.CompressedValue));
}

// vtable slot 149, 0x145550d10
void UA2RollbackPlayer::Simulate(FRollbackSimulation& Sim, double DT, double WorldTime, const FRollbackPlayerInputs& Input)
{
	State.PreviousHeadLocation = State.Position; // +0x518
	State.CommandFrame = Sim.CommandFrame;       // +0x280
	ApplyInputHandStates(Input);
	State.WorldTime = WorldTime;
	State.DT = DT;

	GravityMovement.Simulate(DT, WorldTime, Input, State, Config);  // +0x1090
	ThrusterMovement.Simulate(DT, WorldTime, Input, State, Config); // +0x1080
	TurnMovement.Simulate(DT, WorldTime, Input, State, Config);     // +0x10B0

	State.PendingHeadMoveDelta = FVector::ZeroVector; // +0x268
	if (!State.bIsClimbing) // +0xE78
	{
		State.Velocity += State.QueuedImpulse;
		State.PendingHeadMoveDelta = State.Rotation.RotateVector(Input.HMDDelta) + State.Velocity * DT;
	}
	else
	{
		ClimbingMovement.Simulate(DT, WorldTime, Input, State, Config); // +0x10E8
	}
	State.QueuedImpulse = FVector::ZeroVector; // +0xC0

	PaddleMovement.Simulate(DT, WorldTime, Input, State, Config);   // +0x1070
	BigChinMovement.Simulate(DT, WorldTime, Input, State, Config);  // +0x10A0

	if (State.bIsClimbing)
	{
		// Release the climb when the hand has drifted 20 units from where it grabbed (unless the grabbable is a conveyor).
		const int8 Climber = State.CurrentClimber; // +0xDE4
		if (Climber >= 0)
		{
			UGrabbableComponent* Grabbable = (Climber == 1 ? State.RightGrabber : State.LeftGrabber).CurrentGrabbable; // +0xD58 / +0xCC8
			if (Grabbable != nullptr && !Grabbable->GetIsGrabConveyor()) // 0x14556e580
			{
				const int32 Hand = Climber == -1 ? 2 : Climber;
				State.ProjectionBoostLastPushOffVector = FVector::ZeroVector; // +0xC50
				const float OffsetLength = State.ClimbableToHandOffset.Size(); // +0xE00
				const float HandDistance = ClimbingMovement.GetHandDistanceInGrabbable(Hand, Grabbable); // 0x1455281b0
				if (FMath::Abs(State.InitialClimbableToHandOffsetLength - OffsetLength) >= 20.0f ||
					FMath::Abs(State.InitialHandCollisionToHandSceneOffsetLength - HandDistance) >= 20.0f)
				{
					const int8 ReleaseHand = State.CurrentClimber;
					if (ReleaseHand >= 0)
					{
						FRollbackPlayerGrabberState& Grabber = (ReleaseHand != 0 && ReleaseHand == 1) ? State.RightGrabber : State.LeftGrabber;
						ClimbingMovement.Player->GrabbingMovement.ReleaseGrab(State, ReleaseHand == -1 ? 2 : ReleaseHand, Grabber, Config, false); // 0x145554e00
					}
				}
			}
		}
	}

	// Speed decay (always, or while holding a prop with doSpeedDecayWhileHolding).
	bool bDecay = *Config->CfgDoSpeedDecay; // +0x1A8
	if (*Config->CfgDoSpeedDecayWhileHolding && (State.LeftGrabber.IsHoldingProp() || State.RightGrabber.IsHoldingProp())) // +0x1B0
	{
		bDecay = true;
	}
	if (bDecay)
	{
		const float DecayStart = *Config->CfgSpeedDecayStart; // +0x188
		float Speed = State.Velocity.Size();
		if (Speed > DecayStart)
		{
			float Rate = *Config->CfgSpeedDecayStartRate; // +0x198
			const float Lerped = (Speed - DecayStart) / (*Config->CfgSpeedDecayEnd - DecayStart) * (*Config->CfgSpeedDecayEndRate - Rate) + Rate;
			if (Lerped >= Rate)
			{
				Rate = FMath::Min(Lerped, *Config->CfgSpeedDecayEndRate);
			}
			Speed -= (float)DT * Rate;
			State.Velocity = State.Velocity.GetSafeNormal() * (double)Speed;
		}
	}

	GrabbingMovement.Simulate(DT, WorldTime, Input, State, Config); // +0x10C0
	UpdateContacts(Input);

	if (Sim.SimIndex != -1)
	{
		const UWorld* World = GetOwner() != nullptr ? GetOwner()->GetWorld() : nullptr;
		if (World != nullptr && World->GetNetMode() == NM_Client && PastStates.Num() > 0 && PastStates.Last().CommandFrame == State.CommandFrame)
		{
			UE_LOG(LogTemp, Error, TEXT("Simulated %i twice player client"), State.CommandFrame); // record 0x14867afe0, line 495
		}
		PastStates.Add(State); // 0x145338ee0
	}
}

// vtable slot 150, 0x14554b700
void UA2RollbackPlayer::RollbackToState(int32 Frame, const FRollbackPlayerState& NewState, bool bSkipCollisionMove)
{
	bNeedsRollbackResim = true; // +0xFE0
	for (int32 Index = PastStates.Num() - 1; Index >= 0; --Index)
	{
		if (PastStates[Index].CommandFrame >= Frame)
		{
			PastStates.RemoveAt(Index); // dtor 0x14533a610, memmove, shrink 0x14554b660
		}
	}
	State = NewState; // 0x1453918b0
	PastStates.Add(State);
	if (!bSkipCollisionMove)
	{
		LeftHandCollision->SetWorldLocation(State.LeftHandCollisionPos);   // +0x1010, State +0xDF8
		RightHandCollision->SetWorldLocation(State.RightHandCollisionPos); // +0x1008, State +0xE10
		RootCollision->SetWorldLocation(State.Position);
	}
}

// 0x145524460
void UA2RollbackPlayer::ApplyStateToPawn(const FRollbackPlayerState& From, const FRollbackPlayerState& To, float Alpha)
{
	FScopedMovementUpdate RootUpdate(Pawn->GetRootComponent(), EScopedUpdate::DeferredUpdates); // 0x1438bb0f0
	FScopedMovementUpdate HeadUpdate(Pawn->headLocal, EScopedUpdate::DeferredUpdates);        // +0x1960
	FScopedMovementUpdate LeftUpdate(Pawn->LeftHandLocal, EScopedUpdate::DeferredUpdates);    // +0x1968
	FScopedMovementUpdate RightUpdate(Pawn->RightHandLocal, EScopedUpdate::DeferredUpdates);  // +0x1970

	const FVector Location = FMath::Lerp(From.Position, To.Position, (double)Alpha);
	if (!Pawn->SetActorLocation(Location, true, nullptr, ETeleportType::None)) // 0x14350cb10
	{
		Pawn->SetActorLocation(Location, false, nullptr, ETeleportType::None);
	}
	Pawn->SetActorRotation(FQuat::Slerp(From.Rotation, To.Rotation, Alpha), ETeleportType::None); // 0x1410b1870, 0x14350d9f0

	const FTransform HeadTransform(FQuat::Slerp(From.HMDRotation, To.HMDRotation, Alpha), FVector::ZeroVector, FVector::OneVector);

	// The hands interpolate from From to this player's live State (the only caller passes State for both).
	const FVector LeftLocation = FMath::Lerp(From.GetHandTransform(0, false).GetTranslation(), State.GetHandTransform(0, false).GetTranslation(), (double)Alpha);
	const FTransform LeftTransform(FQuat::Slerp(From.GetHandTransform(0, false).GetRotation(), State.GetHandTransform(0, false).GetRotation(), Alpha),
		LeftLocation, FVector::OneVector);
	const FVector RightLocation = FMath::Lerp(From.GetHandTransform(1, false).GetTranslation(), State.GetHandTransform(1, false).GetTranslation(), (double)Alpha);
	const FTransform RightTransform(FQuat::Slerp(From.GetHandTransform(1, false).GetRotation(), State.GetHandTransform(1, false).GetRotation(), Alpha),
		RightLocation, FVector::OneVector);

	Pawn->headLocal->SetRelativeTransform(HeadTransform, false, nullptr, ETeleportType::None);       // 0x1437dfb60
	Pawn->LeftHandLocal->SetRelativeTransform(LeftTransform, false, nullptr, ETeleportType::None);
	Pawn->RightHandLocal->SetRelativeTransform(RightTransform, false, nullptr, ETeleportType::None);
	if (Pawn->IsLocallyControlled()) // vtable +0x7D8
	{
		Pawn->SetHandHapticsByValue(0, 1.0f, State.ControllerHapticsOutput[0]); // 0x1455a4660, State +0xE28
		Pawn->SetHandHapticsByValue(1, 1.0f, State.ControllerHapticsOutput[1]);
	}
}

// shipping 0x14550ed10 (3 callers: AVRPlayerController 0x1455d2710, AVRPawn 0x1455cb550, net input)
void FRollbackPlayerInputs::Quantize()
{
	if (HMDRotation.Equals(FQuat::Identity)) // KINDA_SMALL_NUMBER, either sign
	{
		HMDRotation = A2BallSim::DecompressQuat(HMDRotationCompressed.CompressedValue); // 0x145370bd0
	}
	ABallSimManager::QuantizeBallSimVectorBits(BodyPos, 0); // 0x1455019f0
	ABallSimManager::QuantizeBallSimVectorBits(LeftHand.Position, 7);
	ABallSimManager::QuantizeBallSimVectorBits(LeftHand.RawUnpredictLinVel, 7);
	ABallSimManager::QuantizeBallSimVectorBits(LeftHand.RawUnpredictAngVel, 7);
	ABallSimManager::QuantizeBallSimVectorBits(LeftHand.RawUnpredictLinAccel, 7);
	ABallSimManager::QuantizeBallSimVectorBits(RightHand.Position, 7);
	ABallSimManager::QuantizeBallSimVectorBits(RightHand.RawUnpredictLinVel, 7);
	ABallSimManager::QuantizeBallSimVectorBits(RightHand.RawUnpredictAngVel, 7);
	ABallSimManager::QuantizeBallSimVectorBits(RightHand.RawUnpredictLinAccel, 7);
}

// 0x14552a650
FHitResult& UA2RollbackPlayer::MoveRoot(FHitResult& OutHit, const FVector& Delta)
{
	OutHit = FHitResult(); // 0x1436732a0
	SafeMoveUtil.SafeMoveUpdatedComponent(Delta, RootCollision->GetComponentQuat(), true, OutHit, ETeleportType::None); // +0x1058, 0x14557e1a0
	if (OutHit.Time < 1.0f)
	{
		HandleRootCollisionHit(OutHit); // 0x1455313d0
	}
	State.Position = RootCollision->GetComponentLocation(); // +0x288
	return OutHit;
}

// 0x1455313d0. The CL 31419 form of the 22284 AVRPawn::HandleRootCollisionHit (no head-impact events; flags them in State instead).
void UA2RollbackPlayer::HandleRootCollisionHit(const FHitResult& Hit)
{
	AActor* HitActor = Hit.GetActor();                      // 0x1438c9380 (+0xB8)
	UPrimitiveComponent* HitComponent = Hit.GetComponent(); // FWeakObjectPtr::Get 0x1413a2580 (+0xD8)
	if (HitActor == nullptr || HitComponent == nullptr)
	{
		return;
	}
	const FVector Normal = Hit.Normal; // +0x40
	const FVector HitVelocity = HitComponent->GetPhysicsLinearVelocity(); // 0x143d69650 (BoneName NAME_None)
	const double HitNormalSpeed = HitVelocity | Normal;
	const FVector RelativeVelocity = State.Velocity - Normal * HitNormalSpeed;
	State.ProjectionBoostLastPushOffVector = FVector::ZeroVector; // +0xC50
	const double RelativeNormalSpeed = RelativeVelocity | Normal;
	if (RelativeNormalSpeed <= 0.0)
	{
		State.bHeadImpact = true;                 // +0xF40
		State.HeadImpactVelocity = State.Velocity; // +0xF48
		const double Bounce = (float)-RelativeNormalSpeed;
		const double Restitution = *Config->CfgHeadBounceRestitution; // Config +0xA0
		const double FrictionScale = FMath::Max(FMath::Min(1.0f - *Config->CfgHeadBounceFriction, 1.0f), 0.0f); // Config +0xA8
		State.Velocity = FVector((Bounce * Normal.X + RelativeVelocity.X) * FrictionScale + Restitution * (Bounce * Normal.X),
			(Bounce * Normal.Y + RelativeVelocity.Y) * FrictionScale + Bounce * Normal.Y * Restitution,
			(Bounce * Normal.Z + RelativeVelocity.Z) * FrictionScale + Bounce * Normal.Z * Restitution);
	}
}
