// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x14530a6c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x14530a750); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453ed100); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f0420); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f0f80); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145561630): cited-game function CHANGED since CL 22284 (0x14549d2b0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: first pass. done: ctor (0x145464700, the component setup), IsGrabbed, OnGrabbed (0x1453f0420[22284]), OnReleased (0x1453f0f80[22284]),
// NOTE: Server_SetGrabbed_Implementation (slot 227 -> 0x1453f4d80[22284]), OnRep_ReplicatedMovement (0x14547f8c0).
// NOTE: done (IDA queue): BeginPlay (0x14546c3a0), Tick dispatch + RTPC (0x145486850, sub_145285b50 = UAkGameObject::SetRTPCValue),
// NOTE: SetGrabbed (0x1453f4d80[22284]; +0x730 = SetCollisionEnabled, +0x298/+0x2A8 = grab/release event delegates).
// NOTE: done (pass 2): ctor defaults, TickScaling 0x14537e4f0, TickMatchPlayer 0x145402920[22284], TickFollowPath 0x145403670[22284], StartScaleOut
// NOTE: 0x1453f49f0[22284], mesh effects (0x1453d7930 / 0x145561630), out-of-bounds binding 0x1453ed100[22284], SetPathToFollow 0x145473500.
#include "AA2TowBot.h"
#include "A2Log.h"
#include "ABallSimManager.h"
#include "Net/Core/PushModel/PushModel.h"
#include "Net/UnrealNetwork.h"
#include "AVRPawn.h"
#include "UA2SoundComponent.h"
#include "UGrabbableComponent.h"
#include "UGrabComponent.h"
#include "Components/SphereComponent.h"
#include "Components/SplineComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Engine/World.h"
#include "Engine/CollisionProfile.h"
#include "TimerManager.h"
#include "Algo/Reverse.h"
#include "UA2VisualEffectsSubsystem.h"
#include "UA2PlayerEntity.h"
#include "APlayerRenderer.h"
#include "AkGameplayStatics.h"
#include "UA2OutOfBoundsComponent.h"

AA2TowBot::AA2TowBot()
{
	// 0x145464700 (CL 31419) tuning defaults
	MatchPlayerAcceleration = 2000.f;                       // +0x3A0
	MatchPlayerCloseAcceleration = 100.f;                   // +0x3A4
	MatchPlayerDistanceFromOwner = 50.f;                    // +0x3A8
	MatchPlayerFacePlayerDistance = 10.f;                   // +0x3AC
	MatchPlayerRotationInterpolationSpeedInRadians = 1.5707964f; // +0x3B0
	MaxTangentLength = 200.f;                               // +0x3D0
	PathDistanceAcceptanceRadius = 20.f;                    // +0x3D4 (0x41A00000)
	SplineMovementAcceleration = 350.f;                     // +0x3D8
	SplineMovementDeceleration = 350.f;                     // +0x3DC
	SplineMovementMaximumVelocity = 8000.f;                 // +0x3E0
	SplineMovementRotationInterpolationSpeed = PI;          // +0x3E4
	ScalingOutThenDestroyDuration = 8.f;                    // +0x3E8
	ScalingDuration = 0.25f;                                // +0x3FC
	ScalingInEffect.InitialScale = 50.f;                    // +0x400
	ScalingInEffect.LifeSpan = 0.2f;                        // +0x404
	ScalingInEffect.MaximumRenderDistanceSquared = 1000000.f; // +0x408
	ScalingOutEffect.InitialScale = 50.f;                   // +0x490
	ScalingOutEffect.LifeSpan = 0.2f;                       // +0x494
	ScalingOutEffect.MaximumRenderDistanceSquared = 1000000.f; // +0x498
	ScalingRange = FVector2D(0.0, 0.6000000238418579);      // +0x520
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true; // CL 31419 0x145464700: +0x3A |= 6
	bReplicates = true;
	SetReplicatingMovement(true);

	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));
	SphereComponent->SetHiddenInGame(true, true); // 0x1437dd010 = USceneComponent::SetHiddenInGame
	SetRootComponent(SphereComponent);

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComponent->SetupAttachment(RootComponent);
	StaticMeshComponent->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true); // +0x738, FName global 0x149b1ac70 (pedis-verified)
	StaticMeshComponent->SetGenerateOverlapEvents(false);

	SplineComponent = CreateDefaultSubobject<USplineComponent>(TEXT("Path"));
	SplineComponent->bHiddenInGame = false; // USceneComponent +0x191 bit 3

	GrabbableComponent = CreateDefaultSubobject<UGrabbableComponent>(TEXT("GrabbableComponent"));
	GrabbableComponent->SetupAttachment(RootComponent);
	GrabbableComponent->bIsClimbable = true;
	// CL 31419: the grab / release bindings moved to BeginPlay (OnGrabbedLocally / OnReleasedLocally, locally controlled owner only).

	TowBotSoundComponent = CreateDefaultSubobject<UA2SoundComponent>(TEXT("TowBotSoundComponent"));
	TowBotSoundComponent->SetupAttachment(RootComponent);

	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComponent"));
	ProjectileMovementComponent->SetUpdatedComponent(SphereComponent);
	ProjectileMovementComponent->ProjectileGravityScale = 0.f;
	ProjectileMovementComponent->bRotationFollowsVelocity = false;
}
// slot 114, 0x14546c3a0 (CL 31419): caches the owning pawn, the locally controlled owner binds the out-of-bounds component and the
// grab callbacks, and every non-simulated bot drives its own movement (+0x2C0).
void AA2TowBot::BeginPlay()
{
	Super::BeginPlay(); // 0x1434e8890
	OwningVRPawn = Cast<AVRPawn>(GetOwner()); // +0x150 -> +0x2F0
	if (!IsValid(OwningVRPawn))
	{
		UE_LOG(LogA2, Error, TEXT("AA2TowBot::BeginPlay: Invalid owning pawn, cannot function.")); // A2TowBot.cpp:72
		return;
	}
	AddScalingMeshEffect(ScalingInEffect); // +0x400, inlined (0x1453d7930 / 0x145561630)
	if (OwningVRPawn->GetLocalRole() == ROLE_SimulatedProxy) // +0x160
	{
		ProjectileMovementComponent->DestroyComponent(false); // +0x358, vtable +0x458
		return;
	}
	if (OwningVRPawn->IsLocallyControlled()) // vtable +0x7D8
	{
		TowBotSoundComponent->PostAkEvent(ApproachesPlayerAkEvent, 0, FOnAkPostEventCallback()); // +0x378, vtable +0x600
		TowBotSoundComponent->PostAkEvent(StartMovementSFXAkEvent, 0, FOnAkPostEventCallback());
		TowBotSoundComponent->PostAkEvent(SpawnSFXAkEvent, 0, FOnAkPostEventCallback());
		if (UA2OutOfBoundsComponent* OutOfBounds = OwningVRPawn->OutOfBoundsComponent) // +0x1A38
		{
			OutOfBounds->BindTowBot(this); // 0x14547bce0
		}
		GrabbableComponent->OnGrabbed.AddDynamic(this, &AA2TowBot::OnGrabbedLocally);   // +0x350 -> +0x2C8
		GrabbableComponent->OnReleased.AddDynamic(this, &AA2TowBot::OnReleasedLocally); // +0x2D8
	}
	bDrivesMovement = true; // +0x2C0
}
// slot 158, 0x145486850 (CL 31419): the driving bot runs its movement state; the server publishes the transform in RepTransform and
// simulated bots ease toward it.
void AA2TowBot::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds); // 0x143511db0
	if (bDrivesMovement) // +0x2C0
	{
		switch (MovementState) // +0x2F8
		{
		case 0: TickScaling(DeltaSeconds); TickMatchPlayer(DeltaSeconds); break; // 0x145491850, 0x145490ff0
		case 1: TickMatchPlayer(DeltaSeconds); break;
		case 2: TickFollowPath(DeltaSeconds); break; // 0x145491bd0
		case 3: TickScaling(DeltaSeconds); break;
		default: break;
		}
		TowBotSoundComponent->SetRTPCValue(TowBotSpeedRTPC, SphereComponent->GetComponentVelocity().Size(), 0, FString()); // vtable +0x508, 0x1452af420
	}
	if (GetLocalRole() == ROLE_Authority) // +0x160
	{
		const FVector Location = GetActorLocation();
		if (RepTransform.position.Equals(Location, 0.1) && GetActorQuat().Equals(RepTransform.rotation.ToQuat(), 0.1)) // 0x145370bd0
		{
			return;
		}
		RepTransform.position = Location; // +0x2C8
		RepTransform.rotation.CompressedValue = ABallSimManager::CompressQuat(GetActorRotation().Quaternion()); // +0x2E0, 0x1410a9780, 0x145327f80
		MARK_PROPERTY_DIRTY_FROM_NAME(AA2TowBot, RepTransform, this); // 0x141e31d10
	}
	else if (!bDrivesMovement)
	{
		const FVector NewLocation = FMath::VInterpTo(GetActorLocation(), RepTransform.position, DeltaSeconds, 50.f); // 0x1410b4700
		const FQuat NewRotation = FQuat::Slerp(GetActorQuat(), RepTransform.rotation.ToQuat(), (double)(DeltaSeconds * 10.f)); // 0x1410b1870
		SetActorLocationAndRotation(NewLocation, NewRotation, false, nullptr, ETeleportType::None); // 0x14350ccc0
	}
}
void AA2TowBot::OnRep_ReplicatedMovement() // 0x14547f8c0 (CL 31419)
{
	// The locally controlled owner drives its own tow bot, so replicated movement is ignored for it.
	if (OwningVRPawn != nullptr && OwningVRPawn->IsLocallyControlled()) // +0x2F0, APawn slot 251 (+0x7D8)
	{
		return;
	}
	Super::OnRep_ReplicatedMovement(); // 0x143500180
}
void AA2TowBot::SetGrabbed(bool bNewGrabbed) // 0x145484280 (CL 31419)
{
	if (GetLocalRole() != ROLE_Authority)
	{
		Server_SetGrabbed(bNewGrabbed); // 0x145352a00
	}
	bGrabbed = bNewGrabbed; // +0x2E8
	if (bNewGrabbed)
	{
		MovementState = 2;
		GetWorld()->GetTimerManager().ClearTimer(ScaleOutTimerHandle); // +0x3F0
		OnTowBotGrabbed.Broadcast(this); // +0x2A0
		if (OwningVRPawn != nullptr) // +0x2F0
		{
			SetPathToFollow(OwningVRPawn->OutOfBoundsComponent->RecoveryPath); // 0x145473500 (pawn +0x1A38, component +0x190)
		}
		return;
	}

	MovementState = 1;
	GetWorld()->GetTimerManager().SetTimer(ScaleOutTimerHandle, this, &AA2TowBot::StartScaleOut, ScalingOutThenDestroyDuration, false, -1.f); // +0x3F0, +0x3E8
	if (OwningVRPawn != nullptr && OwningVRPawn->IsLocallyControlled() && !OwningVRPawn->OutOfBoundsComponent->bIsOutOfBounds) // +0x1A38 +0x1A0
	{
		SphereComponent->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true); // +0x360, vtable +0x738
		if (bPlayedGrabSound) // +0x320
		{
			TowBotSoundComponent->PostAkEvent(StopGrabTransitVOAkEvent, 0, FOnAkPostEventCallback()); // +0x318
			bPlayedGrabSound = false;
		}
		TowBotSoundComponent->PostAkEvent(DeliversPlayerAkEvent, 0, FOnAkPostEventCallback()); // +0x308
	}
	OnTowBotReleased.Broadcast(this); // +0x2B0
}
void AA2TowBot::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AA2TowBot, RepTransform);
}

// native thunk 0x1453532a0
bool AA2TowBot::IsGrabbed() const
{
	return bGrabbed;
}

// native thunk 0x145353420
void AA2TowBot::OnGrabbedLocally(UGrabComponent* GrabComponent)
{

	// impl 0x14547dee0: only the instigating pawn's grab counts (GrabComponent is not null-checked)
	if (GrabComponent->GetOwner() != GetInstigator()) // +0x98 vs AActor +0x198 (0x1434fa0e0)
	{
		return;
	}
	if (!bPlayedGrabSound) // 31419 +0x320
	{
		TowBotSoundComponent->PostAkEvent(PlayerGrabsOnAkEvent, 0, nullptr, nullptr); // vtable +0x600
		bPlayedGrabSound = true;
	}
	SetGrabbed(true); // 0x145484280
}

// native thunk 0x145353cd0
void AA2TowBot::OnReleasedLocally(UGrabComponent* GrabComponent)
{

	// impl 0x14547ee00
	if (IsValid(GrabComponent) && IsValid(GrabComponent->GetOwner()) && GrabComponent->GetOwner() == GetInstigator())
	{
		SetGrabbed(false); // 0x145484280
	}
}

// native thunk 0x142f40b10 (virtual slot 227 -> 0x145484020)
void AA2TowBot::Server_SetGrabbed_Implementation(const bool bNewGrabbed)
{
	SetGrabbed(bNewGrabbed);
}


// 0x145473500
void AA2TowBot::SetPathToFollow(const TArray<FVector>& Path)
{
	PathToFollow.Empty();                         // +0x388
	if (Path.Num() > 0)
	{
		PathToFollow = Path;
		Algo::Reverse(PathToFollow);              // the newest history point (nearest the player) comes last
	}
	SplineComponent->ClearSplinePoints(true);     // +0x338
	DistanceAlongPath = 0.f;                      // +0x380 (8 bytes zeroed: distance + point index)
	PathPointIndex = 0;                           // +0x384
	if (PathToFollow.Num() <= 0)
	{
		return;
	}
	SplineComponent->AddSplinePointAtIndex(GetActorLocation(), 0, ESplineCoordinateSpace::World, true);
	for (const FVector& Point : PathToFollow)
	{
		SplineComponent->AddSplinePoint(Point, ESplineCoordinateSpace::World, true);
	}
	for (int32 Index = 0; Index < SplineComponent->GetNumberOfSplinePoints() - 1; ++Index)
	{
		const FVector Tangent = SplineComponent->GetTangentAtSplinePoint(Index, ESplineCoordinateSpace::World);
		const FVector Clamped = MaxTangentLength >= 1e-4f ? Tangent.GetClampedToMaxSize(MaxTangentLength) : FVector::ZeroVector; // +0x398
		SplineComponent->SetTangentAtSplinePoint(Index, Clamped, ESplineCoordinateSpace::World, true);
	}
	SplineComponent->SetClosedLoop(false, true);
	SplineComponent->UpdateSpline(); // vtable +0xA48
}
void AA2TowBot::AddScalingMeshEffect(const FA2VisualEffectsMeshProperties& EffectProperties)
{
	if (UA2VisualEffectsSubsystem* VFX = UWorld::GetSubsystem<UA2VisualEffectsSubsystem>(GetWorld())) // 0x1453d7930
	{
		FA2VisualEffectsMeshProperties Properties = EffectProperties;
		Properties.Transform = RootComponent != nullptr ? RootComponent->GetComponentTransform() : FTransform::Identity; // +0x1D0
		Properties.Transform.SetScale3D(FVector(EffectProperties.InitialScale));
		VFX->AddMeshEffect(Properties); // 0x145561630
	}
}
// 0x14537e4f0
void AA2TowBot::TickScaling(float DeltaSeconds)
{
	const bool bScalingIn = MovementState == 0;
	ScaleTimer = FMath::Min(DeltaSeconds + ScaleTimer, ScalingDuration); // +0x3C0, +0x3C4
	const double Alpha = ScaleTimer / ScalingDuration;
	const double Scale = bScalingIn
		? Alpha * (ScalingRange.Y - ScalingRange.X) + ScalingRange.X   // +0x4F0 / +0x4F8
		: Alpha * (ScalingRange.X - ScalingRange.Y) + ScalingRange.Y;
	StaticMeshComponent->SetRelativeScale3D(FVector((float)Scale));
	if (ScalingDuration != ScaleTimer)
	{
		return;
	}
	if (MovementState != 3)
	{
		// CL 31419 (0x145491850): scaling in done; grabbing is enabled, the sphere overlaps, and the bot scales out unless grabbed in time.
		MovementState = 1;
		GrabbableComponent->SetLocalGrabbingDisabled(false); // +0x350, 0x1455830e0
		SphereComponent->SetCollisionProfileName(TEXT("OverlapAllDynamic"), true); // +0x360, vtable +0x738
		GetWorld()->GetTimerManager().SetTimer(ScaleOutTimerHandle, this, &AA2TowBot::StartScaleOut, ScalingOutThenDestroyDuration, false, -1.f); // +0x3F0, 0x143fb9430
		return;
	}
	MovementState = 4;
	TowBotSoundComponent->PostAkEvent(StopMovementSFXAkEvent, 0, FOnAkPostEventCallback()); // +0x308
	AddScalingMeshEffect(ScalingOutEffect); // +0x460
	if (GetLocalRole() == ROLE_Authority)
	{
		Destroy(false, true); // 0x1434eda20
	}
}
// 0x145490ff0 (CL 31419; 0x145402920[22284]). Unlike CL 22284 the target comes from the head fragment transform, and the bot only turns
// to face the player inside MatchPlayerFacePlayerDistance; further out it faces along its velocity.
void AA2TowBot::TickMatchPlayer(float DeltaSeconds)
{
	if (!IsValid(OwningVRPawn)) // +0x2F0
	{
		return;
	}
	const FTransform& Head = OwningVRPawn->GetFragmentHeadTransWorld(); // 0x1455b1790
	const FVector OwnerUp = OwningVRPawn->GetActorUpVector(); // 0x1437cfec0, else FVector::UpVector
	// face the player: X = -head forward, Z = the owner's up
	const FQuat FacePlayerRotation = FRotationMatrix::MakeFromXZ(-Head.GetRotation().RotateVector(FVector::ForwardVector), OwnerUp).ToQuat(); // 0x1430c42d0, 0x1410b26e0
	const FVector TargetLocation = Head.GetTranslation() + Head.GetRotation().RotateVector(FVector::ForwardVector) * MatchPlayerDistanceFromOwner; // +0x3A8
	const FVector OwnerVelocity = OwningVRPawn->PawnVelocity; // 0x1455b3bd0
	if (!SmoothedOwnerVelocity.Equals(OwnerVelocity, 1e-4f))
	{
		SmoothedOwnerVelocity = FMath::VInterpConstantTo(SmoothedOwnerVelocity, OwnerVelocity, DeltaSeconds, MatchPlayerAcceleration); // +0x3A0, 0x1410b4600
	}
	// approach speed: accelerate until the braking distance covers the remaining distance
	const FVector ToTarget = TargetLocation - GetActorLocation();
	const float Distance = (float)ToTarget.Size();
	if (Distance > MatchPlayerSpeed * MatchPlayerSpeed * (0.5f / MatchPlayerCloseAcceleration)) // +0x3A4
	{
		MatchPlayerSpeed += MatchPlayerCloseAcceleration * DeltaSeconds;
	}
	else
	{
		MatchPlayerSpeed = FMath::Max(MatchPlayerSpeed - MatchPlayerCloseAcceleration * DeltaSeconds, 0.f);
	}
	const FVector Velocity = ToTarget.GetSafeNormal() * MatchPlayerSpeed + SmoothedOwnerVelocity;
	ProjectileMovementComponent->SetVelocityInLocalSpace(GetActorTransform().InverseTransformVector(Velocity)); // +0x358, vtable +0x5A8
	const FQuat TargetRotation = Distance < MatchPlayerFacePlayerDistance // +0x3AC
		? FacePlayerRotation
		: FRotationMatrix::MakeFromXZ(Velocity, OwnerUp).ToQuat();
	SetActorRotation(FMath::QInterpTo(GetActorQuat(), TargetRotation, DeltaSeconds, MatchPlayerRotationInterpolationSpeedInRadians), ETeleportType::None); // +0x3B0, 0x141088300, 0x14350d9f0
}
// 0x145403670[22284]
void AA2TowBot::TickFollowPath(float DeltaSeconds)
{
	if (SplineComponent->GetNumberOfSplinePoints() <= 0)
	{
		return;
	}
	const FVector PathLocation = SplineComponent->GetLocationAtDistanceAlongSpline(DistanceAlongPath, ESplineCoordinateSpace::World); // +0x380
	if (PathPointIndex < SplineComponent->GetNumberOfSplinePoints() - 1) // +0x384
	{
		const FVector NextPoint = SplineComponent->GetWorldLocationAtSplinePoint(PathPointIndex + 1);
		if ((float)FVector::Dist(NextPoint, PathLocation) < PathDistanceAcceptanceRadius) // +0x39C
		{
			++PathPointIndex;
		}
	}
	const FVector AimPoint = SplineComponent->GetWorldLocationAtSplinePoint(PathPointIndex + 1);
	const double CurrentSpeed = SphereComponent->GetComponentVelocity().Size(); // +0x330
	const FVector SphereLocation = SphereComponent->GetComponentLocation();
	const FVector EndLocation = SplineComponent->GetLocationAtTime(1.0f, ESplineCoordinateSpace::World, false);
	const double RemainingDistance = FVector::Dist(EndLocation, SphereLocation);
	float Speed;
	if (RemainingDistance > (float)(CurrentSpeed * CurrentSpeed) * (0.5f / SplineMovementDeceleration) || CurrentSpeed <= 0.0) // +0x3A4
	{
		Speed = (float)(DeltaSeconds * SplineMovementAcceleration + CurrentSpeed); // +0x3A0
	}
	else
	{
		Speed = (float)(CurrentSpeed - DeltaSeconds * SplineMovementDeceleration);
	}
	Speed = FMath::Max(FMath::Min(SplineMovementMaximumVelocity, Speed), 0.f); // +0x3A8
	DistanceAlongPath = DeltaSeconds * Speed + DistanceAlongPath;
	const FVector Direction = (PathLocation - SphereLocation).GetSafeNormal(1e-8);
	// CL 31419 (0x145491bd0): faces the aim point, kept upright to the owner's up vector (0x1437cfec0, 0x1430c42d0, 0x1410b26e0)
	const FQuat TargetRotation = FRotationMatrix::MakeFromXZ(AimPoint - SphereLocation, OwningVRPawn->GetActorUpVector()).ToQuat();
	const FQuat CurrentRotation = RootComponent != nullptr ? RootComponent->GetComponentQuat() : FQuat::Identity;
	SetActorRotation(FMath::QInterpTo(CurrentRotation, TargetRotation, DeltaSeconds, SplineMovementRotationInterpolationSpeed), ETeleportType::None); // +0x3AC
	ProjectileMovementComponent->SetVelocityInLocalSpace(GetActorTransform().InverseTransformVector(Direction) * Speed);

	if (SplineComponent->GetSplineLength() > DistanceAlongPath)
	{
		return;
	}
	// arrived (CL 31419): grabbing is disabled locally and the path is dropped; no broadcast and no scale-out timer here any more
	GrabbableComponent->SetLocalGrabbingDisabled(true); // +0x350, 0x1455830e0
	SplineComponent->ClearSplinePoints(true); // +0x368, 0x1438058b0
	PathToFollow.Empty(); // +0x3C0
}
// 0x1453f49f0[22284]
void AA2TowBot::StartScaleOut()
{
	ScaleTimer = 0.f;  // +0x3C0
	MovementState = 3; // +0x2CC
	UAkGameplayStatics::PostEventAtLocation(DeSpawnSFXAkEvent, GetActorLocation(), FRotator::ZeroRotator, this); // +0x328, 0x1452a8360
	GrabbableComponent->SetLocalGrabbingDisabled(true); // CL 31419 (0x145483b90): +0x350, 0x1455830e0
}

#if 0 // CL 31419: the CL 22284 reconstruction below has no 31419 counterpart under the same name
       // (UFUNCTION/type renamed or removed). Kept as reference for the 31419 equivalent; not compiled.
// native thunk 0x14530a6c0[22284]
void AA2TowBot::OnGrabbed(UGrabComponent* GrabComponent)
{
	if (!bPlayedGrabSound)
	{
		TowBotSoundComponent->PostAkEvent(PlayerGrabsOnAkEvent, 0, FOnAkPostEventCallback());
		bPlayedGrabSound = true;
	}
	SetGrabbed(true);
}
// native thunk 0x14530a750[22284]
void AA2TowBot::OnReleased(UGrabComponent* GrabComponent)
{
	SetGrabbed(false);
}
#endif // CL 22284 reference


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// 0x145402920[22284]
void AA2TowBot::TickMatchPlayer(float DeltaSeconds)
{
	AVRPawn* OwnerPawn = Cast<AVRPawn>(GetOwner());
	if (!IsValid(OwnerPawn))
	{
		return;
	}
	const USceneComponent* RendererRoot = OwnerPawn->GetRenderer()->GetRootComponent();
	const FVector OwnerLocation = RendererRoot != nullptr ? RendererRoot->GetComponentLocation() : FVector::ZeroVector;
	// head orientation = replicated root rotation * replicated HMD rotation (entity +0x928, frequent data +0x28 / +0x40)
	const FReplicatedFrequentData Latest = OwnerPawn->entity->GetLatestData();
	const FQuat HeadRotation = Latest.root.rotation.Quaternion() * Latest.hmdRotation.Quaternion();
	const FVector Forward = HeadRotation.RotateVector(FVector::ForwardVector);
	const FVector Right = HeadRotation.RotateVector(FVector::RightVector);
	const FVector Up = HeadRotation.RotateVector(FVector::UpVector);
	// face the player: axes (-forward, -right, up)
	const FQuat TargetRotation = FMatrix(-Forward, -Right, Up, FVector::ZeroVector).ToQuat();
	const FVector TargetLocation = OwnerLocation + Forward * MatchPlayerDistanceFromOwner; // +0x378
	const FQuat CurrentRotation = RootComponent != nullptr ? RootComponent->GetComponentQuat() : FQuat::Identity;
	SetActorRotation(FMath::QInterpTo(CurrentRotation, TargetRotation, DeltaSeconds, MatchPlayerRotationInterpolationSpeedInRadians), ETeleportType::None); // +0x37C
	// follow the owner's velocity (owner +0xDF0)
	const FVector OwnerVelocity = OwnerPawn->PawnVelocity;
	if (!SmoothedOwnerVelocity.Equals(OwnerVelocity, 1e-4))
	{
		SmoothedOwnerVelocity = FMath::VInterpConstantTo(SmoothedOwnerVelocity, OwnerVelocity, DeltaSeconds, MatchPlayerAcceleration); // +0x358, +0x370
	}
	// approach speed: accelerate until the braking distance covers the remaining distance
	const FVector ToTarget = TargetLocation - GetActorLocation();
	const double Distance = ToTarget.Size();
	if (Distance <= (MatchPlayerSpeed * MatchPlayerSpeed) * (0.5f / MatchPlayerCloseAcceleration)) // +0x350, +0x374
	{
		MatchPlayerSpeed = FMath::Max(MatchPlayerSpeed - MatchPlayerCloseAcceleration * DeltaSeconds, 0.f);
	}
	else
	{
		MatchPlayerSpeed = MatchPlayerCloseAcceleration * DeltaSeconds + MatchPlayerSpeed;
	}
	const FVector Velocity = ToTarget.GetSafeNormal(1e-8) * MatchPlayerSpeed + SmoothedOwnerVelocity;
	ProjectileMovementComponent->SetVelocityInLocalSpace(GetActorTransform().InverseTransformVector(Velocity)); // +0x328, vtable +0x5A8
}
#endif // CL 22284 reference (stubbed)
