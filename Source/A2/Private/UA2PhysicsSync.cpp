// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145329aa0): owned function CHANGED since CL 22284 (0x1452f0060); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145329ac0): owned function CHANGED since CL 22284 (0x1452f0080); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145316460); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14536f150); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453f9240): cited-game function CHANGED since CL 22284 (0x14536f310); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145493320): cited-game function CHANGED since CL 22284 (0x145405000); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454067e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145406830); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145466160): owned function CHANGED since CL 22284 (0x14540dd00); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454137f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145415b30); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14546d890): owned function CHANGED since CL 22284 (0x1454188d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145425040); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145430a70); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145430ab9); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145430ada); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14547ee60): cited-game function CHANGED since CL 22284 (0x145436e20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145483b50): cited-game function CHANGED since CL 22284 (0x14543c900); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14556b920): cited-game function CHANGED since CL 22284 (0x14543e2b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145484170): owned function CHANGED since CL 22284 (0x14543fed0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454410f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454415e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454418b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14548aa80): owned function CHANGED since CL 22284 (0x145445890); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x145445dbf); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x145445de7); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145448600); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1455b0c50): cited-game function CHANGED since CL 22284 (0x1454abeb0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145503050); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: ctor, GetLifetimeReplicatedProps, BeginPlay, EndPlay, TickComponent, SetComponentTickEnabled, all 4 UFUNCTIONs, SetOwnershipData (0x1454410f0[22284]).
// NOTE: also done since: BuildLatestData 0x145425040[22284], ApplyServerData 0x145415b30[22284], OnGoToSleepNative (+0x178), the LOD checks,
// NOTE:   BeginPlay's helper-collision setup, and qword_149C5CA08 = the a2.SpectatorForceCodeLODsOff cvar (static init 0x140f09630[22284]).
// NOTE: finding: the component registers itself into FA2PhysicsSyncFragment of its owner's UA2Entity Mass entity and turns off its own
// NOTE:   component tick; SetComponentTickEnabled toggles FA2PhysicsSyncTickDisabledTag instead (ticked by UA2PhysicsSyncProcessor).
// NOTE: finding: PhysicsSyncRepData is marked dirty via push model (sub_141e33770, rep index 2).
#include "UA2PhysicsSync.h"
#include "UGrabComponent.h"
#include "ADiscEntity.h"
#include "UA2PlayerEntity.h"
#include "Net/UnrealNetwork.h"

#include "Net/Core/PushModel/PushModel.h"
#include "AVRPawn.h"
#include "GameFramework/PlayerController.h"
#include "APlayerRenderer.h"
#include "AA2PhysicsSyncHelper.h"
#include "UA2Entity.h"
#include "UA2LODComponent.h"
#include "UGrabbableComponent.h"
#include "UPropMovementComponent.h"
#include "URollbackGrabberRef.h"
#include "ABallSimManager.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SphereComponent.h"
#include "MassEntitySubsystem.h"
#include "MassEntityView.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"
// *qword_149C5CA08 (bool) = value pointer of a per-TU TAutoConsoleVariable<bool> "a2.SpectatorForceCodeLODsOff" (static init
// 0x140f09630[22284], same name/help as the one in UA2LODSubsystem.cpp); vetoes the LOD sim-off in OnRep_Data. Looked up by name so the
// variable is registered once.
static bool IsSpectatorForceCodeLODsOff()
{
	static IConsoleVariable* const CVar = IConsoleManager::Get().FindConsoleVariable(TEXT("a2.SpectatorForceCodeLODsOff"));
	return CVar != nullptr && CVar->GetBool();
}
// shipping AA2PhysicsSyncHelper 0x1454d62c0 (inlined here as a file helper; disassembled)
static void SetHelperSimulationEnabled(AA2PhysicsSyncHelper* Helper, bool bEnabled)
{
	Helper->PropMovement->bSimulationEnabled = bEnabled;
	Helper->PropMovement->bShouldUpdate = bEnabled;
	Helper->SphereComp->SetActive(bEnabled, false);
	Helper->PropMovement->SetComponentTickEnabled(bEnabled);
}
// CL 31419 AA2PhysicsSyncHelper 0x1454d6460 (inlined here as a file helper): the helper takes the replicated pose and velocities and
// mirrors the prop's movement settings; its sphere gets the prop's effective radius. (The scale argument is unused in shipping.)
static void InitHelperFromRepData(AA2PhysicsSyncHelper* Helper, const FVector& Location, const FRotator& Rotation, const FVector& Velocity,
	const FVector& AngularVelocity, const UPropMovementComponent* Src)
{
	UPropMovementComponent* Dst = Helper->PropMovement; // +0x2A8
	Dst->bShouldUpdate = Src->bShouldUpdate;
	Helper->SetActorLocationAndRotation(Location, Rotation); // 0x14350ce60
	Helper->SphereComp->SetSphereRadius(Src->EffectiveRadius, true); // +0x2A0, 0x143828fe0
	Dst->Velocity = Velocity;
	Dst->AngularVelocity = AngularVelocity;
	Dst->GravityScale = Src->GravityScale;
	Dst->Restitution = Src->Restitution;
	Dst->Friction = Src->Friction;
	Dst->bBounceAngleAffectsFriction = Src->bBounceAngleAffectsFriction;
	Dst->bFrictionAffectsBounceDirection = Src->bFrictionAffectsBounceDirection;
	Dst->RestitutionFactorSpeedCurve = Src->RestitutionFactorSpeedCurve;
	Dst->RollingBounceSpeedThreshold = Src->RollingBounceSpeedThreshold;
	Dst->PreviousRollingNormal = Src->PreviousRollingNormal;
	Dst->PreviousHitNormal = Src->PreviousHitNormal;
	Dst->PreviousHitTime = Src->PreviousHitTime;
	Dst->bUseSlidingFriction = Src->bUseSlidingFriction;
	Dst->gravityComponent = Src->gravityComponent;
	Dst->MaxSpeed = Src->MaxSpeed;
	Dst->MaxAngularSpeed = Src->MaxAngularSpeed;
	Dst->EffectiveDrag = Src->EffectiveDrag;
	Dst->MaxDragAcceleration = Src->MaxDragAcceleration;
	Dst->AngularDamping = Src->AngularDamping;
	Dst->AngularDampingWhenStopped = Src->AngularDampingWhenStopped;
	Dst->CrossSpinAngularDecayFactor = Src->CrossSpinAngularDecayFactor;
	Dst->bApplyMagnusEffect = Src->bApplyMagnusEffect;
	Dst->MagnusEffectFactor = Src->MagnusEffectFactor;
	Dst->BounceMode = Src->BounceMode;
	Dst->MassDistribution = Src->MassDistribution;
	Dst->MomentOfInertia = Src->MomentOfInertia;
	Dst->EffectiveMass = Src->EffectiveMass;
	Dst->EffectiveRadius = Src->EffectiveRadius;
	Dst->RollingFriction = Src->RollingFriction;
	Dst->KineticFriction = Src->KineticFriction;
	Dst->StaticFriction = Src->StaticFriction;
	Dst->FrictionBounceScale = Src->FrictionBounceScale;
	Dst->SpinBounceFrictionScale = Src->SpinBounceFrictionScale;
	Dst->CrossSpinCurveStrength = Src->CrossSpinCurveStrength;
}
// CL 31419 AA2PhysicsSyncHelper 0x1454c7fd0 (inlined here as a file helper): steps the helper's movement by DeltaTime.
static void SimulateHelper(AA2PhysicsSyncHelper* Helper, float DeltaTime)
{
	Helper->PropMovement->TickComponent(DeltaTime, LEVELTICK_ViewportsOnly, nullptr); // vtable +0x3C8
}
UA2PhysicsSync::UA2PhysicsSync()
{
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.bStartWithTickEnabled = false;

	ForceLODSimOffAboveDistance = 3000.f;
	SleepBelowSpeed = 10.f;
	FullyThrownAboveDistance = 250.f;
	PossessionChangeAboveSpeed = 400.f;
	maxOverrideLocalOwnerPingSeconds = 0.5f;
	LerpCorrectionMinDistanceThreshold = 20.f;
	LerpCorrectionMaxDistanceThreshold = 400.f;
	catchupRate = 2.5f;
	maxExtrapolationTime = 0.5f;

	SetIsReplicatedByDefault(true); // sub_143728090(this, true)
}
void UA2PhysicsSync::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	// 0x145479310: the params byte +8 = FDoRepLifetimeParams::bIsPushBased (UE 5.4 layout).
	FDoRepLifetimeParams Params;
	Params.bIsPushBased = true;
	DOREPLIFETIME_WITH_PARAMS_FAST(UA2PhysicsSync, PhysicsSyncRepData, Params);
}

// vtable slot 118, shipping 0x14546d890
void UA2PhysicsSync::BeginPlay()
{
	Super::BeginPlay();

	AActor* Owner = GetOwner();
	LODComponent = Cast<UA2LODComponent>(Owner->FindComponentByClass(UA2LODComponent::StaticClass()));
	grabbableComp = Cast<UGrabbableComponent>(Owner->FindComponentByClass(UGrabbableComponent::StaticClass()));
	propMovement = Cast<UPropMovementComponent>(Owner->FindComponentByClass(UPropMovementComponent::StaticClass()));
	primitiveComp = Cast<UPrimitiveComponent>(Owner->GetRootComponent());

	bool bRegisteredWithEntity = false;
	UA2Entity* Entity = Cast<UA2Entity>(Owner->FindComponentByClass(UA2Entity::StaticClass()));
	if (Entity && Entity->MassHandle.IsSet())
	{
		UMassEntitySubsystem* EntitySubsystem = Entity->GetWorld()->GetSubsystem<UMassEntitySubsystem>();
		if (EntitySubsystem && Entity->MassHandle.IsSet())
		{
			FMassEntityView View(EntitySubsystem->GetMutableEntityManager(), Entity->MassHandle);
			if (FA2PhysicsSyncFragment* Fragment = View.GetFragmentDataPtr<FA2PhysicsSyncFragment>())
			{
				Fragment->Component = this;
				UActorComponent::SetComponentTickEnabled(false);
				bRegisteredWithEntity = true;
			}
		}
	}
	if (!bRegisteredWithEntity)
	{
		UE_LOG(LogTemp, Error, TEXT("Init of physics sync failed on %s, no mass entity -- tick will not be enabled"), *Owner->GetName());
	}

	if (propMovement)
	{
		AddTickPrerequisiteComponent(propMovement);
	}

	if (primitiveComp)
	{
		bSavedSimulatePhysics = primitiveComp->BodyInstance.bSimulatePhysics;
		bSavedNotifyRigidBodyCollision = primitiveComp->BodyInstance.bNotifyRigidBodyCollision;
	}

	if (physicsSyncHelperClass && physicsSyncHelperClass->IsChildOf(AA2PhysicsSyncHelper::StaticClass()))
	{
		UWorld* World = GetWorld();
		if (World && World->GetNetMode() == NM_Client)
		{
			FActorSpawnParameters SpawnParams;
			SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			const FVector SpawnLocation = Owner->GetActorLocation();
			physicsSyncHelper = World->SpawnActor<AA2PhysicsSyncHelper>(physicsSyncHelperClass.Get(), SpawnLocation, FRotator::ZeroRotator, SpawnParams);
			if (physicsSyncHelper)
			{
				// 0x145406830[22284] = FindComponentByClass<UPrimitiveComponent> on each actor. The owner's and the helper's primitives ignore each
				// other when moving (0x14378c1c0); the helper's generates no overlaps and no rigid-body hit notifies (0x143c9df30); between
				// two spheres the helper copies the owner's unscaled radius (+0x540, SetSphereRadius 0x143839BC0[22284], bUpdateOverlaps = true).
				UPrimitiveComponent* OwnerPrimitive = Cast<UPrimitiveComponent>(Owner->FindComponentByClass(UPrimitiveComponent::StaticClass()));
				if (OwnerPrimitive != nullptr)
				{
					OwnerPrimitive->IgnoreActorWhenMoving(physicsSyncHelper, true);
				}
				UPrimitiveComponent* HelperPrimitive = Cast<UPrimitiveComponent>(physicsSyncHelper->FindComponentByClass(UPrimitiveComponent::StaticClass()));
				if (HelperPrimitive != nullptr)
				{
					HelperPrimitive->IgnoreActorWhenMoving(Owner, true);
					HelperPrimitive->SetGenerateOverlapEvents(false);
					HelperPrimitive->BodyInstance.SetInstanceNotifyRBCollision(false);
				}
				if (USphereComponent* OwnerSphere = Cast<USphereComponent>(OwnerPrimitive))
				{
					if (USphereComponent* HelperSphere = Cast<USphereComponent>(HelperPrimitive))
					{
						HelperSphere->SetSphereRadius(OwnerSphere->GetUnscaledSphereRadius(), true);
					}
				}
				SetHelperSimulationEnabled(physicsSyncHelper, false);
				AddTickPrerequisiteActor(physicsSyncHelper);
			}
			else
			{
				physicsSyncHelper = nullptr;
			}
		}
	}

	if (PhysicsSyncRepData.position.IsNearlyZero(0.0001f))
	{
		PhysicsSyncRepData.position = Owner->GetActorLocation();
	}

	if (Owner->GetLocalRole() != ROLE_Authority)
	{
		OnRep_Data();
	}
}
// vtable slot 119, shipping 0x145477380
void UA2PhysicsSync::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (physicsSyncHelper)
	{
		GetWorld()->DestroyActor(physicsSyncHelper);
	}
}
// vtable slot 121, shipping 0x14548aa80
void UA2PhysicsSync::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); // 0x14371c670

	if (bFullyThrown && PhysicsSyncRepData.isHolding) // +0x164, +0x14E
	{
		RecordOwnershipTimestamp(); // (inlined)
	}

	double ReleasedTime;
	if (PhysicsSyncRepData.isHolding)
	{
		TimeSinceReleased = 0.0;
		bFullyThrown = false;
		TimeSinceHeld += GetWorld()->DeltaTimeSeconds; // world +0x6E4
		ReleasedTime = 0.0;
	}
	else
	{
		if (TimeSinceReleased <= 0.0)
		{
			ReleaseTimestamp = PhysicsSyncRepData.timestamp;
		}
		TimeSinceHeld = 0.0;
		TimeSinceReleased += GetWorld()->DeltaTimeSeconds;
		ReleasedTime = TimeSinceReleased;
	}
	bRecentlyHeld = ReleasedTime <= 0.2000000029802322; // +0x158

	UWorld* World = GetWorld();
	if ((World == nullptr || World->GetNetMode() != NM_Client) && !IsOwner()) // 0x14547cd30
	{
		if (!IsValid(PhysicsSyncRepData.owningActor))
		{
			ReclaimServerOwnership(); // 0x145483f30
		}
	}

	if (!bFullyThrown && !PhysicsSyncRepData.isHolding && PhysicsSyncRepData.owningActor != nullptr)
	{
		if (FVector::Dist(GetOwner()->GetActorLocation(), PhysicsSyncRepData.owningActor->GetActorLocation()) >= FullyThrownAboveDistance) // +0x168
		{
			bFullyThrown = true;
		}
	}

	World = GetWorld();
	if ((World == nullptr || World->GetNetMode() != NM_Client) && OnSleepTimeoutNative.IsBound()) // +0x1B0
	{
		if (propMovement != nullptr && !propMovement->bSimulationEnabled)
		{
			SleepDestroyTimer += DeltaTime; // +0xC0
			if (SleepDestroyTimer >= SleepTimeoutSeconds) // +0x1EC
			{
				OnSleepTimeoutNative.Execute();
				SleepDestroyTimer = 0.f;
			}
		}
		else
		{
			SleepDestroyTimer = 0.f;
		}
	}

	if (IsOwner()) // 0x14547cd30
	{
		UPropMovementComponent* Movement = propMovement;
		const float Threshold = SleepBelowSpeed; // +0x160
		if (bAllowSleep && Movement != nullptr && Movement->bSimulationEnabled
			&& FMath::Abs(Movement->Velocity.X) <= Threshold && FMath::Abs(Movement->Velocity.Y) <= Threshold && FMath::Abs(Movement->Velocity.Z) <= Threshold
			&& FMath::Abs(Movement->EffectiveRadius * Movement->AngularVelocity.X) <= Threshold
			&& FMath::Abs(Movement->EffectiveRadius * Movement->AngularVelocity.Y) <= Threshold
			&& FMath::Abs(Movement->EffectiveRadius * Movement->AngularVelocity.Z) <= Threshold)
		{
			if (++SleepFrameCounter > SleepFramesThreshold) // +0x1E8, +0x1E4
			{
				Movement->bSimulationEnabled = false;
				OnGoToSleepNative.Broadcast(); // +0x198 (0x140feb5b0)
			}
		}
		else
		{
			SleepFrameCounter = 0;
		}
		SendDataIfChanged(); // 0x145483c30
		return;
	}

	// a still-held grabbable is force-released (URollbackGrabberRef 0x14552c920)
	if (grabbableComp != nullptr && grabbableComp->bIsGrabbed && grabbableComp->GrabberRef != nullptr) // +0x218, +0x272, +0x280
	{
		grabbableComp->GrabberRef->ForceRelease(true);
	}

	switch (SyncMode) // +0x1F0
	{
	case 1:
		if (currentHand != nullptr && CurrentPawn != nullptr && CurrentPawn->entity != nullptr) // +0x238, +0x2A0, pawn +0x1A30
		{
			FTransform HandTransform = FTransform::Identity;
			if (IsValid(CurrentPawn) && IsValid(CurrentPawn->entity))
			{
				FMassEntityView View;
				if (CurrentPawn->entity->TryGetEntityView(View)) // 0x145479450
				{
					if (const FA2PlayerTransformsFragment* Transforms = View.GetFragmentDataPtr<FA2PlayerTransformsFragment>())
					{
						HandTransform = PhysicsSyncRepData.isLeftHandHeld ? Transforms->CurrentLeftHandTransWorld : Transforms->CurrentRightHandTransWorld;
					}
				}
			}
			if (grabbableComp != nullptr)
			{
				AActor* HeldActor = grabbableComp->GetOwner();
				if (UPrimitiveComponent* Primitive = HeldActor->FindComponentByClass<UPrimitiveComponent>()) // 0x145461050
				{
					const FTransform Held = grabbableComp->ComputeHeldTransform(HeldActor, Primitive, HandTransform, CurrentOffset); // 0x145586440
					GetOwner()->SetActorLocationAndRotation(Held.GetLocation(), Held.GetRotation()); // 0x14350ccc0
				}
			}
		}
		break;

	case 2:
	{
		AActor* Owner = GetOwner();
		const FVector CurrentLocation = Owner->GetActorLocation();
		const FVector TargetLocation = PhysicsSyncRepData.position;
		if (FVector::DistSquared(TargetLocation, CurrentLocation) <= 62500.0)
		{
			const float Alpha = FMath::Min(DeltaTime * LerpToRepDataRate, 1.0f); // +0x1E0
			const FVector NewLocation = CurrentLocation + (TargetLocation - CurrentLocation) * Alpha;
			const FQuat TargetQuat = A2BallSim::DecompressQuat(PhysicsSyncRepData.rotation.CompressedValue); // 0x145370bd0
			const FQuat NewQuat = FQuat::Slerp(Owner->GetActorQuat(), TargetQuat, Alpha); // 0x1410b1870 + normalize
			Owner->SetActorLocationAndRotation(NewLocation, NewQuat.Rotator()); // 0x14350ce60
		}
		else
		{
			Owner->SetActorLocationAndRotation(TargetLocation, A2BallSim::DecompressQuat(PhysicsSyncRepData.rotation.CompressedValue), false, nullptr,
				ETeleportType::TeleportPhysics); // 0x14350ccc0
		}
		break;
	}

	case 0:
		if (physicsSyncHelper != nullptr && bLerpToHelper) // +0x1D8, +0x2B4
		{
			const FVector HelperLocation = physicsSyncHelper->GetActorLocation();
			const FVector NewLocation = FMath::VInterpTo(GetOwner()->GetActorLocation(), HelperLocation, DeltaTime, catchupRate); // 0x1410b4700
			GetOwner()->SetActorLocation(NewLocation); // 0x14350cb10
			if (FVector::Dist(NewLocation, HelperLocation) <= SnapToHelperDistance) // +0x2C4
			{
				GetOwner()->SetActorLocation(HelperLocation);
				bLerpToHelper = false;
			}
		}
		break;

	default:
		break;
	}
}
void UA2PhysicsSync::SetComponentTickEnabled(bool bEnabled)
{
	UA2Entity* Entity = Cast<UA2Entity>(GetOwner()->FindComponentByClass(UA2Entity::StaticClass()));
	UMassEntitySubsystem* EntitySubsystem = GetWorld()->GetSubsystem<UMassEntitySubsystem>();
	if (!Entity || !Entity->MassHandle.IsSet() || !EntitySubsystem)
	{
		Super::SetComponentTickEnabled(bEnabled);
		return;
	}

	FMassEntityHandle Handle;
	if (UMassEntitySubsystem* EntityOwnerSubsystem = Entity->GetWorld()->GetSubsystem<UMassEntitySubsystem>())
	{
		FMassEntityView View(EntityOwnerSubsystem->GetMutableEntityManager(), Entity->MassHandle);
		Handle = View.GetEntity();
	}

	FMassEntityManager& EntityManager = EntitySubsystem->GetMutableEntityManager();
	// 0x145484170: bEnabled ? 0x14475d370[22284] : 0x144af79c0. 0x144af79c0 = FMassEntityManager::AddTagToEntity (also used by
	// UA2PlayerEntity::SetPawn 0x1454418b0[22284] to add FA2MassLocalPlayerTag), so 0x14475d370[22284] = RemoveTagFromEntity; tag = 0x145324fd0 StaticStruct.
	if (bEnabled)
	{
		EntityManager.RemoveTagFromEntity(Handle, FA2PhysicsSyncTickDisabledTag::StaticStruct());
	}
	else
	{
		EntityManager.AddTagToEntity(Handle, FA2PhysicsSyncTickDisabledTag::StaticStruct());
	}
}
void UA2PhysicsSync::SetOwnershipData(AActor* NewOwner, bool bIsHolding, bool bIsLeftHandHeld, double Timestamp)
{
	PhysicsSyncRepData.timestamp = Timestamp;
	PhysicsSyncRepData.owningActor = NewOwner;
	PhysicsSyncRepData.isHolding = bIsHolding;
	PhysicsSyncRepData.isLeftHandHeld = bIsLeftHandHeld;
	OwnershipChangeWorldTime = GetWorld()->TimeSeconds;
	LastOwnershipTimestamp = PhysicsSyncRepData.timestamp;
	AActor* Owner = GetOwner();
	if (Owner->GetLocalRole() == ROLE_Authority)
	{
		Owner->ForceNetUpdate();
	}
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PhysicsSync, PhysicsSyncRepData, this);
}
// shipping 0x145430a70[22284] (from disassembly)
bool UA2PhysicsSync::HasLocalAuthority() const
{
	bool bResult = false;
	// Shipping calls UWorld::GetFirstPlayerController twice (0x145430ab9[22284] null test, 0x145430ada[22284] ->Pawn compare).
	if (PhysicsSyncRepData.owningActor && GetWorld()->GetFirstPlayerController()
		&& PhysicsSyncRepData.owningActor == GetWorld()->GetFirstPlayerController()->GetPawn())
	{
		bResult = true;
	}
	else
	{
		// A local ownership claim (world time stored in LocalOwnerPingOverride) counts for maxOverrideLocalOwnerPingSeconds.
		bResult = LocalOwnerPingOverride > GetWorld()->TimeSeconds - maxOverrideLocalOwnerPingSeconds;
	}
	if (PhysicsSyncRepData.owningActor == nullptr && GetOwner()->GetLocalRole() == ROLE_Authority)
	{
		bResult = true;
	}
	return bResult;
}
// 0x145425040[22284]: the current physics state. Timestamp: the local pawn's server world time on a client, else the world time (minus 0.05
// with bAllowAuthorityOverride). Transform / velocities / flags / counters come from the prop movement component (owner transform
// without one); isHolding / isLeftHandHeld from the grabbable (+0x262 held flag, grabber +0xEC). owningActor stays null.
FReplicatedPhysicsObjectData UA2PhysicsSync::BuildLatestData() const
{
	// CL 31419 0x145478b90: rotations are sent compressed (0x145327f80); the held prop also sends its grab offset.
	FReplicatedPhysicsObjectData Data; // zeroed, ctor 0x145367bd0
	UWorld* World = GetWorld();
	if (World != nullptr && World->GetNetMode() == NM_Client)
	{
		Data.timestamp = AVRPawn::GetLocalInstanceWithWorld(GetWorld())->GetServerWorldTime(); // 0x1455b2040 (unchecked)
	}
	else
	{
		Data.timestamp = GetWorld()->TimeSeconds; // world +0x6C0
		if (bAllowAuthorityOverride) // +0xC4
		{
			Data.timestamp -= 0.05000000074505806;
		}
	}
	if (propMovement != nullptr) // +0xB0
	{
		USceneComponent* Updated = propMovement->UpdatedComponent; // +0xA8
		Data.position = Updated->GetComponentLocation();
		Data.rotation.CompressedValue = ABallSimManager::CompressQuat(Updated->GetComponentRotation().Quaternion()); // 0x1410a9780
		Data.scale = (float)Updated->GetRelativeScale3D().X; // +0x160
		Data.velocity = propMovement->Velocity;                     // +0xC0
		Data.angVelocity = propMovement->AngularVelocity;           // +0x4E8
		Data.simulationEnabled = propMovement->bSimulationEnabled;  // +0x25C bit 2
		Data.bShouldUpdate = propMovement->bShouldUpdate;           // +0x122
		Data.bounces = propMovement->bounces;                       // +0x134
		Data.hitsCount = propMovement->hits;                        // +0x138
		Data.EffectiveRadius = propMovement->EffectiveRadius;       // +0x5B0
	}
	else
	{
		const USceneComponent* Root = GetOwner()->GetRootComponent();
		Data.position = Root != nullptr ? Root->GetComponentLocation() : FVector::ZeroVector;
		const FRotator Rotation = Root != nullptr ? Root->GetComponentRotation() : FRotator::ZeroRotator;
		Data.rotation.CompressedValue = ABallSimManager::CompressQuat(Rotation.Quaternion());
		Data.scale = (float)GetOwner()->GetActorRelativeScale3D().X; // 0x1434f6580
	}
	FQuat OffsetQuat = FQuat::Identity;
	if (grabbableComp != nullptr && grabbableComp->bIsGrabbed && grabbableComp->GrabberRef != nullptr) // +0x218, +0x272, +0x280
	{
		Data.isHolding = true;
		Data.isLeftHandHeld = grabbableComp->GrabberRef->Hand == PlayerLeftHand; // +0x28
		const FTransform& GrabToHand = grabbableComp->GrabberRef->GrabberState->GrabToHandTransform; // +0x38 -> +0x10
		Data.OffsetPosition = GrabToHand.GetTranslation();
		OffsetQuat = GrabToHand.GetRotation();
	}
	else
	{
		Data.isHolding = false;
		Data.isLeftHandHeld = false;
		Data.OffsetPosition = FVector::ZeroVector;
	}
	Data.OffsetRotation.CompressedValue = ABallSimManager::CompressQuat(OffsetQuat);
	Data.owningActor = nullptr;
	return Data;
}
// 0x1454137F0[22284] (also called by AVRPawn on a strong hit of a prop it owns): the replicated timestamp becomes LastOwnershipTimestamp and an
// authoritative owner forces a net update.
void UA2PhysicsSync::RecordOwnershipTimestamp()
{
	LastOwnershipTimestamp = PhysicsSyncRepData.timestamp; // +0x160 <- +0xC0
	if (GetOwner()->GetLocalRole() == ROLE_Authority)       // actor +0x158 == 3
	{
		GetOwner()->ForceNetUpdate();                       // vtable +0x6C8
	}
}
// 0x145415b30[22284] (server / standalone): stores Data (keeping the current owningActor, which is written back into Data) as the replicated
// state. A release thrown faster than PossessionChangeAboveSpeed relative to the thrower's replicated base velocity records the
// ownership time; hits newer than the last are reported to the disc (PlayerHitOnServerLuau, at most every 0.5 s unless the disc's
// rollback hit counters differ) with an unreliable hit multicast of |dv| / dt; any change of holding, hits, simulation, motion or
// update flag forces a net update.
void UA2PhysicsSync::ApplyServerData(const FReplicatedPhysicsObjectData& InData)
{
	// CL 31419 0x14546b430: the state is copied (and marked dirty) only when some field other than the timestamp differs; the
	// compressed rotations are compared packed (rotation) and unpacked (OffsetRotation), as in shipping.
	FReplicatedPhysicsObjectData& Data = const_cast<FReplicatedPhysicsObjectData&>(InData); // shipping writes owningActor into it
	const double OldTimestamp = PhysicsSyncRepData.timestamp;
	const bool bWasUpdating = PhysicsSyncRepData.bShouldUpdate;
	const int32 OldHits = PhysicsSyncRepData.hitsCount;
	const bool bWasSimulating = PhysicsSyncRepData.simulationEnabled;
	const bool bWasHolding = PhysicsSyncRepData.isHolding;
	const bool bWasLeftHand = PhysicsSyncRepData.isLeftHandHeld;
	const FVector OldVelocity = PhysicsSyncRepData.velocity;
	Data.owningActor = PhysicsSyncRepData.owningActor;

	const FReplicatedPhysicsObjectData& Rep = PhysicsSyncRepData;
	const bool bChanged = FVector(Rep.OffsetPosition) != FVector(Data.OffsetPosition)
		|| FVector(Rep.position) != FVector(Data.position)
		|| Data.rotation.CompressedValue != Rep.rotation.CompressedValue
		|| Rep.scale != Data.scale
		|| FVector(Rep.velocity) != FVector(Data.velocity)
		|| FVector(Rep.angVelocity) != FVector(Data.angVelocity)
		|| A2BallSim::DecompressQuat(Data.OffsetRotation.CompressedValue) != A2BallSim::DecompressQuat(Rep.OffsetRotation.CompressedValue)
		|| Data.bounces != Rep.bounces
		|| Data.hitsCount != Rep.hitsCount
		|| Data.simulationEnabled != Rep.simulationEnabled
		|| Data.bShouldUpdate != Rep.bShouldUpdate
		|| Data.isHolding != Rep.isHolding
		|| Data.isLeftHandHeld != Rep.isLeftHandHeld
		|| Rep.EffectiveRadius != Data.EffectiveRadius;
	if (bChanged)
	{
		PhysicsSyncRepData = Data;
		MARK_PROPERTY_DIRTY_FROM_NAME(UA2PhysicsSync, PhysicsSyncRepData, this); // rep index 2
	}

	if (bWasHolding && !PhysicsSyncRepData.isHolding)
	{
		if (AVRPawn* Thrower = Cast<AVRPawn>(PhysicsSyncRepData.owningActor))
		{
			const FVector ThrowerVelocity = Thrower->FindComponentByClass<UA2PlayerEntity>()->GetBaseVelocity(); // vtable +0x6F0
			if ((FVector(PhysicsSyncRepData.velocity) - ThrowerVelocity).Size() > PossessionChangeAboveSpeed) // +0x180
			{
				RecordOwnershipTimestamp(); // 0x14546ad10
			}
		}
	}
	AActor* Owner = GetOwner();
	if (bWasHolding != Data.isHolding || bWasLeftHand != Data.isLeftHandHeld)
	{
		Owner->ForceNetUpdate(); // vtable +0x6C8
	}
	if (OldHits < Data.hitsCount)
	{
		const double WorldTime = GetWorld()->TimeSeconds;
		ADiscEntity* Disc = Cast<ADiscEntity>(Owner);
		if (Disc != nullptr && (WorldTime > LastPlayerHitTime || Disc->RollbackPreviousPlayerHit != Disc->RollbackRecentPlayerHit)) // +0x1C0, +0x358 / +0x34C
		{
			Disc->PlayerHitOnServerLuau(Disc, Data, bWasLeftHand);
			const float DeltaTime = (float)(Data.timestamp - OldTimestamp);
			if (DeltaTime > 0.f)
			{
				const double Acceleration = (FVector(Data.velocity) - OldVelocity).Size() * (1.0 / DeltaTime);
				Disc->Multicast_UnreliablePlayerHit((float)Acceleration); // 0x145368f40
			}
			LastPlayerHitTime = (float)(WorldTime + 0.5);
		}
		Owner->ForceNetUpdate();
	}
	if (bWasSimulating != Data.simulationEnabled)
	{
		Owner->ForceNetUpdate();
	}
	if (OldVelocity.IsNearlyZero(1e-4) != FVector(Data.velocity).IsNearlyZero(1e-4))
	{
		Owner->ForceNetUpdate();
	}
	if (bWasUpdating != PhysicsSyncRepData.bShouldUpdate)
	{
		Owner->ForceNetUpdate();
	}
}
// CL 31419 0x145483c30
void UA2PhysicsSync::SendDataIfChanged()
{
	const double Tolerance = 0.01099999994039536;
	const auto Near = [Tolerance](const FVector& A, const FVector& B)
	{
		return FMath::Abs(A.X - B.X) <= Tolerance && FMath::Abs(A.Y - B.Y) <= Tolerance && FMath::Abs(A.Z - B.Z) <= Tolerance;
	};
	UPropMovementComponent* Movement = propMovement; // +0xB0
	if (Movement == nullptr
		|| (!Movement->bSimulationEnabled && !PhysicsSyncRepData.simulationEnabled
			&& Near(Movement->UpdatedComponent->GetComponentLocation(), PhysicsSyncRepData.position)))
	{
		if (Near(GetOwner()->GetRootComponent()->GetComponentLocation(), PhysicsSyncRepData.position)) // root unchecked in shipping
		{
			if (Movement != nullptr)
			{
				if (FMath::Abs(Movement->UpdatedComponent->GetRelativeScale3D().X - (double)PhysicsSyncRepData.scale) <= Tolerance
					&& FMath::Abs(Movement->EffectiveRadius - PhysicsSyncRepData.EffectiveRadius) <= 0.011f)
				{
					return;
				}
			}
			else if (grabbableComp == nullptr || (!grabbableComp->bIsGrabbed && !PhysicsSyncRepData.isHolding))
			{
				return;
			}
		}
	}

	UWorld* World = GetWorld();
	if (World != nullptr && World->GetNetMode() == NM_Client)
	{
		if (AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld())) // 0x1455b2040
		{
			LocalPawn->Server_SendPhysicsPropData(GetOwner(), BuildLatestData()); // 0x1453a6020
		}
	}
	else
	{
		ApplyServerData(BuildLatestData()); // 0x14546b430
	}
}
// CL 31419 0x145483f30: the holder is gone; the server clears the ownership (keeping the timestamp) and tells listeners.
void UA2PhysicsSync::ReclaimServerOwnership()
{
	PhysicsSyncRepData.owningActor = nullptr;
	PhysicsSyncRepData.isHolding = false;
	PhysicsSyncRepData.isLeftHandHeld = false;
	OwnershipChangeWorldTime = GetWorld()->TimeSeconds; // +0x178
	LastOwnershipTimestamp = PhysicsSyncRepData.timestamp; // +0x170
	AActor* Owner = GetOwner();
	if (Owner->GetLocalRole() == ROLE_Authority)
	{
		Owner->ForceNetUpdate();
	}
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PhysicsSync, PhysicsSyncRepData, this);
	OnServerReclaimOwnership.Broadcast(); // +0x188, 0x14322ca20
}
// native thunk 0x145329990
bool UA2PhysicsSync::IsHeldByOtherActor()
{

	// impl 0x14547cce0
	if (PhysicsSyncRepData.owningActor == nullptr)
	{
		return false;
	}
	return PhysicsSyncRepData.owningActor != AVRPawn::GetLocalInstanceWithWorld(GetWorld()) && PhysicsSyncRepData.isHolding; // 0x1455b2040
}

// native thunk 0x1453299c0
bool UA2PhysicsSync::IsOwner()
{

	// impl 0x14547cd30: owned when the first player controller's pawn holds the object, or (no holder) on the authority, or
	// within the local ownership claim window
	bool bIsOwner = false;
	APlayerController* PlayerController = PhysicsSyncRepData.owningActor != nullptr ? GetWorld()->GetFirstPlayerController() : nullptr; // +0xD0, 0x144027dc0
	if (PlayerController != nullptr && PhysicsSyncRepData.owningActor == PlayerController->GetPawn()) // AController +0x2E0
	{
		bIsOwner = true;
	}
	else
	{
		bIsOwner = (double)LocalOwnerPingOverride > GetWorld()->TimeSeconds - (double)maxOverrideLocalOwnerPingSeconds; // +0x224, +0x220
	}
	if (PhysicsSyncRepData.owningActor == nullptr && GetOwner()->GetLocalRole() == ROLE_Authority)
	{
		return true;
	}
	return bIsOwner;
}

// native thunk 0x1453299f0, impl 0x14547ce20
bool UA2PhysicsSync::IsOwningActor()
{
	AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld());
	if (!LocalPawn)
	{
		return false;
	}
	AVRPawn* OwningPawn = Cast<AVRPawn>(PhysicsSyncRepData.owningActor);
	return OwningPawn == AVRPawn::GetLocalInstanceWithWorld(GetWorld());
}

// native thunk 0x145329a40, impl 0x14547ee60
void UA2PhysicsSync::OnRep_Data()
{
	// `test rcx, rcx` then bHasBegunPlay (+0x93 & 0x10); no RF_MirroredGarbage test, so this is not IsValid(this).
	if (this == nullptr || !HasBegunPlay())
	{
		return;
	}

	if (LocalOwnerPingOverride > 0.0f && AVRPawn::GetLocalInstanceWithWorld(GetWorld())) // +0x224
	{
		if (Cast<AVRPawn>(PhysicsSyncRepData.owningActor) == AVRPawn::GetLocalInstanceWithWorld(GetWorld()))
		{
			LocalOwnerPingOverride = -1.0f;
		}
	}

	if (IsOwner() || bAllowAuthorityOverride) // 0x14547cd30, +0xC4
	{
		if (GetOwner()->GetLocalRole() != ROLE_Authority && primitiveComp)
		{
			primitiveComp->SetSimulatePhysics(bSavedSimulatePhysics); // 0x143796f90, +0x210
			if (primitiveComp->BodyInstance.bNotifyRigidBodyCollision != bSavedNotifyRigidBodyCollision) // +0x211
			{
				primitiveComp->SetNotifyRigidBodyCollision(bSavedNotifyRigidBodyCollision); // vtable +0x728
			}
		}
		return;
	}

	if (GetOwner()->GetLocalRole() != ROLE_Authority && primitiveComp)
	{
		primitiveComp->SetSimulatePhysics(false);
		if (primitiveComp->BodyInstance.bNotifyRigidBodyCollision)
		{
			primitiveComp->SetNotifyRigidBodyCollision(false);
		}
	}

	CurrentPawn = Cast<AVRPawn>(PhysicsSyncRepData.owningActor); // +0x2A0
	bool bOwnerChanged = false;
	if (PhysicsSyncRepData.owningActor != currentOwner)
	{
		LastHitsCount = 0;
		bOwnerChanged = true;
		currentOwner = PhysicsSyncRepData.owningActor;
	}

	bool bLODSimOff = bForceLODSimOff;
	if (!bLODSimOff && LODComponent)
	{
		bLODSimOff = ForceLODSimOffAboveDistance < LODComponent->GetLODDistance() || !LODComponent->IsInView();
	}
	// *qword_149D7BD90 (a2.SpectatorForceCodeLODsOff) vetoes the LOD sim-off
	const bool bSimOff = IsSpectatorForceCodeLODsOff() ? false : bLODSimOff;

	if (propMovement != nullptr)
	{
		if (ADiscEntity* Disc = Cast<ADiscEntity>(GetOwner()))
		{
			Disc->SetRadius(PhysicsSyncRepData.EffectiveRadius); // 0x145420610
		}
	}

	if (CurrentPawn != nullptr && PhysicsSyncRepData.isHolding && CurrentPawn->GetRenderer() != nullptr) // 0x1455b3510
	{
		if (propMovement)
		{
			propMovement->bSimulationEnabled = false;
		}
		if (physicsSyncHelper)
		{
			SetHelperSimulationEnabled(physicsSyncHelper, false); // 0x1454d62c0
		}
		if (primitiveComp)
		{
			primitiveComp->Deactivate(); // vtable +0x2C8
		}
		currentHand = PhysicsSyncRepData.isLeftHandHeld ? CurrentPawn->GetRenderer()->lHand : CurrentPawn->GetRenderer()->rHand; // +0x390 / +0x398
		CurrentOffset = FTransform(A2BallSim::DecompressQuat(PhysicsSyncRepData.OffsetRotation.CompressedValue), PhysicsSyncRepData.OffsetPosition); // +0x240
		bLerpToHelper = false;
		SyncMode = 1;
		return;
	}

	if (!PhysicsSyncRepData.simulationEnabled || bSimOff)
	{
		if (propMovement)
		{
			propMovement->bSimulationEnabled = false;
		}
		if (physicsSyncHelper)
		{
			SetHelperSimulationEnabled(physicsSyncHelper, false);
		}
		if (primitiveComp)
		{
			primitiveComp->Deactivate();
		}
		SyncMode = 2;
		return;
	}

	if (!propMovement)
	{
		return;
	}

	propMovement->bSimulationEnabled = true;
	propMovement->bShouldUpdate = true;
	if (primitiveComp)
	{
		primitiveComp->Activate(false); // vtable +0x2C0
	}

	float ExtrapolationTime = 0.f;
	UWorld* World = GetWorld();
	if (World && World->GetNetMode() == NM_Client && AVRPawn::GetLocalInstanceWithWorld(GetWorld()))
	{
		const float Diff = (float)AVRPawn::GetLocalInstanceWithWorld(GetWorld())->GetDiffFromServerTime(PhysicsSyncRepData.timestamp); // 0x1455b13d0
		ExtrapolationTime = FMath::Max(FMath::Min(maxExtrapolationTime, Diff), 0.f); // +0x2C8
	}

	FVector SimulatedLocation = PhysicsSyncRepData.position;
	if (physicsSyncHelper)
	{
		if (propMovement->bSimulationEnabled && bMassTickEnabled) // +0xA8
		{
			SetHelperSimulationEnabled(physicsSyncHelper, true);
		}
		const FRotator RepRotation = A2BallSim::DecompressQuat(PhysicsSyncRepData.rotation.CompressedValue).Rotator(); // 0x1410896e0
		InitHelperFromRepData(physicsSyncHelper, PhysicsSyncRepData.position, RepRotation, PhysicsSyncRepData.velocity,
			PhysicsSyncRepData.angVelocity, propMovement); // 0x1454d6460
		SimulateHelper(physicsSyncHelper, ExtrapolationTime); // 0x1454c7fd0
		SimulatedLocation = physicsSyncHelper->GetActorLocation();
	}

	AActor* Owner = GetOwner();
	const float Distance = (SimulatedLocation - Owner->GetActorLocation()).Size();
	bool bNeedsCorrection = Distance > LerpCorrectionMinDistanceThreshold;
	if (Distance > LerpCorrectionMaxDistanceThreshold)
	{
		bNeedsCorrection = true;
	}
	const bool bWithinLerpRange = Distance <= LerpCorrectionMaxDistanceThreshold;
	if (currentHand)
	{
		currentHand = nullptr;
		bNeedsCorrection = true;
	}

	if (LastHitsCount < PhysicsSyncRepData.hitsCount)
	{
		if (ADiscEntity* Disc = Cast<ADiscEntity>(Owner))
		{
			if ((double)Disc->LastHitWorldTime < GetWorld()->TimeSeconds) // +0x344
			{
				Disc->LastHitWorldTime = (float)GetWorld()->TimeSeconds;
			}
		}
		bNeedsCorrection = true;
		LastHitsCount = PhysicsSyncRepData.hitsCount;
	}

	const bool bForceUpdate = bNeedsCorrection || bOwnerChanged;
	const bool bWasStopped = propMovement->Velocity.IsNearlyZero(0.0001f);
	const bool bIsStopped = FVector(PhysicsSyncRepData.velocity).IsNearlyZero(0.0001f);
	const bool bChanged = bForceUpdate || (bIsStopped != bWasStopped);

	if ((SyncMode != 0 || bChanged) && !currentHand)
	{
		if (!bWithinLerpRange || !physicsSyncHelper)
		{
			Owner->SetActorLocationAndRotation(PhysicsSyncRepData.position, A2BallSim::DecompressQuat(PhysicsSyncRepData.rotation.CompressedValue).Rotator()); // 0x14350ce60
		}
		if (propMovement)
		{
			propMovement->Velocity = PhysicsSyncRepData.velocity;
			propMovement->AngularVelocity = PhysicsSyncRepData.angVelocity;
		}
		if (bWithinLerpRange && physicsSyncHelper)
		{
			bLerpToHelper = true;
			SyncMode = 0;
			return;
		}
		if (propMovement)
		{
			propMovement->TickComponent(ExtrapolationTime, LEVELTICK_ViewportsOnly, nullptr); // vtable +0x3C8
		}
	}
	SyncMode = 0;
}

// native thunk 0x145329aa0, impl 0x14556b920
void UA2PhysicsSync::SendLatestData()
{
	if (!propMovement->bSimulationEnabled && !PhysicsSyncRepData.simulationEnabled)
	{
		const FVector Location = propMovement->UpdatedComponent->GetComponentLocation();
		if (FMath::Abs(Location.X - PhysicsSyncRepData.position.X) <= 0.01099999994039536
			&& FMath::Abs(Location.Y - PhysicsSyncRepData.position.Y) <= 0.01099999994039536
			&& FMath::Abs(Location.Z - PhysicsSyncRepData.position.Z) <= 0.01099999994039536)
		{
			return;
		}
	}

	UWorld* World = GetWorld();
	if (World && World->GetNetMode() == NM_Client)
	{
		if (AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld()))
		{
			LocalPawn->Server_SendPhysicsPropData(GetOwner(), BuildLatestData());
		}
	}
	else
	{
		ApplyServerData(BuildLatestData());
	}
}

// native thunk 0x145329ac0
void UA2PhysicsSync::ServerReclaimOwnership()
{
	SetOwnershipData(nullptr, false, false, PhysicsSyncRepData.timestamp);
}


// shipping 0x1454415e0[22284]. Owner role read at AActor +0x158 (ROLE_Authority == 3); slot 123 = SetComponentTickEnabled (0x145484170).
void UA2PhysicsSync::SetInBallSim(bool bInSim)
{
	bAllowAuthorityOverride = bInSim;
	const bool bAuthority = GetOwner()->GetLocalRole() == ROLE_Authority;
	if (bInSim)
	{
		SetComponentTickEnabled(bAuthority);
		if (!bAuthority && primitiveComp != nullptr)
		{
			primitiveComp->SetGenerateOverlapEvents(bSavedSimulatePhysics); // +0x1D0
			if (primitiveComp->BodyInstance.bNotifyRigidBodyCollision != bSavedNotifyRigidBodyCollision) // byte +0x3A3 bit 3
			{
				primitiveComp->SetNotifyRigidBodyCollision(bSavedNotifyRigidBodyCollision); // slot 229
			}
		}
	}
	else
	{
		SetComponentTickEnabled(true);
		if (!bAuthority)
		{
			OnRep_Data(); // 0x14547ee60
		}
	}
}
// shipping 0x145448600[22284] (also mirrored by UGrabComponent::ClaimLocalPhysicsOwnership)
void UA2PhysicsSync::ClaimLocalOwnership()
{
	if (HasLocalAuthority()) // 0x145430a70[22284]
	{
		return;
	}
	if (GetOwner()->GetLocalRole() != ROLE_Authority && primitiveComp != nullptr)
	{
		primitiveComp->SetGenerateOverlapEvents(bSavedSimulatePhysics); // 0x143796f90 with +0x1D0
		if (primitiveComp->BodyInstance.bNotifyRigidBodyCollision != bSavedNotifyRigidBodyCollision) // +0x3A3 bit 3 vs +0x1D1
		{
			primitiveComp->SetNotifyRigidBodyCollision(bSavedNotifyRigidBodyCollision); // slot 229
		}
	}
	LocalOwnerPingOverride = GetWorld()->TimeSeconds; // +0x1E4
}

#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// vtable slot 121, shipping 0x14548aa80
void UA2PhysicsSync::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bFullyThrown && PhysicsSyncRepData.isHolding)
	{
		AActor* Owner = GetOwner();
		LastOwnershipTimestamp = PhysicsSyncRepData.timestamp;
		if (Owner->GetLocalRole() == ROLE_Authority)
		{
			Owner->ForceNetUpdate();
		}
	}

	bool bCheckThrowDistance = false;
	if (PhysicsSyncRepData.isHolding)
	{
		TimeSinceReleased = 0.0;
		bFullyThrown = false;
		bRecentlyHeld = true;
		TimeSinceHeld += GetWorld()->GetDeltaSeconds();
		bCheckThrowDistance = true;
	}
	else
	{
		if (TimeSinceReleased <= 0.0)
		{
			ReleaseTimestamp = PhysicsSyncRepData.timestamp;
		}
		TimeSinceHeld = 0.0;
		TimeSinceReleased += GetWorld()->GetDeltaSeconds();
		bRecentlyHeld = TimeSinceReleased <= 0.2000000029802322;
		bCheckThrowDistance = !bFullyThrown;
	}

	if (bCheckThrowDistance && !PhysicsSyncRepData.isHolding && PhysicsSyncRepData.owningActor)
	{
		const FVector Delta = GetOwner()->GetActorLocation() - PhysicsSyncRepData.owningActor->GetActorLocation();
		if (Delta.Size() >= FullyThrownAboveDistance)
		{
			bFullyThrown = true;
		}
	}

	if (propMovement->bSimulationEnabled)
	{
		SleepTimer = 0.f;
	}
	else
	{
		SleepTimer += DeltaTime;
	}

	if (HasLocalAuthority())
	{
		UPropMovementComponent* Movement = propMovement;
		if (bAllowSleep && Movement && Movement->bSimulationEnabled)
		{
			const float Threshold = SleepBelowSpeed;
			const FVector SurfaceSpin = Movement->AngularVelocity * Movement->EffectiveRadius;
			if (FMath::Abs(Movement->Velocity.X) <= Threshold && FMath::Abs(Movement->Velocity.Y) <= Threshold && FMath::Abs(Movement->Velocity.Z) <= Threshold
				&& FMath::Abs(SurfaceSpin.X) <= Threshold && FMath::Abs(SurfaceSpin.Y) <= Threshold && FMath::Abs(SurfaceSpin.Z) <= Threshold)
			{
				if (++SleepFrameCounter > SleepFramesThreshold)
				{
					Movement->bSimulationEnabled = false;
					OnGoToSleepNative.Broadcast(); // +0x178 (0x140feb5b0)
				}
			}
			else
			{
				SleepFrameCounter = 0;
			}
		}
		else
		{
			SleepFrameCounter = 0;
		}

		const FVector CurrentLocation = propMovement->UpdatedComponent->GetComponentLocation();
		if (propMovement->bSimulationEnabled
			|| PhysicsSyncRepData.simulationEnabled
			|| FMath::Abs(CurrentLocation.X - PhysicsSyncRepData.position.X) > 0.01099999994039536
			|| FMath::Abs(CurrentLocation.Y - PhysicsSyncRepData.position.Y) > 0.01099999994039536
			|| FMath::Abs(CurrentLocation.Z - PhysicsSyncRepData.position.Z) > 0.01099999994039536)
		{
			UWorld* World = GetWorld();
			if (World && World->GetNetMode() == NM_Client)
			{
				if (AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld()))
				{
					LocalPawn->Server_SendPhysicsPropData(GetOwner(), BuildLatestData());
				}
			}
			else
			{
				ApplyServerData(BuildLatestData());
			}
		}
		return;
	}

	// 0x145445dbf[22284]..0x145445de7[22284]: a still-held grabbable is force-released (UGrabComponent::ForceRelease_Implementation 0x1455b0c50)
	if (grabbableComp != nullptr && grabbableComp->bIsGrabbed && grabbableComp->Grabber != nullptr) // +0x1D8, +0x262, +0x268
	{
		grabbableComp->Grabber->ForceRelease(true, true);
	}

	switch (SyncMode)
	{
	case 1:
		if (currentHand)
		{
			GetOwner()->SetActorLocationAndRotation(currentHand->GetComponentLocation(), currentHand->GetComponentRotation());
		}
		break;

	case 2:
	{
		AActor* Owner = GetOwner();
		const FVector CurrentLocation = Owner->GetActorLocation();
		const FVector TargetLocation = PhysicsSyncRepData.position;
		if (FVector::DistSquared(TargetLocation, CurrentLocation) <= 62500.0)
		{
			const float Alpha = FMath::Min(DeltaTime * LerpToRepDataRate, 1.0f);
			const FVector NewLocation = CurrentLocation + (TargetLocation - CurrentLocation) * Alpha;
			const FQuat TargetQuat = PhysicsSyncRepData.rotation.Quaternion();
			const FQuat NewQuat = FQuat::Slerp(Owner->GetActorQuat(), TargetQuat, Alpha);
			Owner->SetActorLocationAndRotation(NewLocation, NewQuat.Rotator());
		}
		else
		{
			Owner->SetActorLocationAndRotation(TargetLocation, PhysicsSyncRepData.rotation.Quaternion(), false, nullptr, ETeleportType::TeleportPhysics);
		}
		break;
	}

	case 0:
		if (physicsSyncHelper && bLerpToHelper)
		{
			const FVector HelperLocation = physicsSyncHelper->GetActorLocation();
			const FVector NewLocation = FMath::VInterpTo(GetOwner()->GetActorLocation(), HelperLocation, DeltaTime, catchupRate);
			GetOwner()->SetActorLocation(NewLocation);
			if (FVector::Dist(NewLocation, HelperLocation) <= SnapToHelperDistance)
			{
				GetOwner()->SetActorLocation(HelperLocation);
				bLerpToHelper = false;
			}
		}
		break;

	default:
		break;
	}
}
// 0x145425040[22284]: the current physics state. Timestamp: the local pawn's server world time on a client, else the world time (minus 0.05
// with bAllowAuthorityOverride). Transform / velocities / flags / counters come from the prop movement component (owner transform
// without one); isHolding / isLeftHandHeld from the grabbable (+0x262 held flag, grabber +0xEC). owningActor stays null.
FReplicatedPhysicsObjectData UA2PhysicsSync::BuildLatestData() const
{
	FReplicatedPhysicsObjectData Data;
	Data.position = FVector::ZeroVector;
	Data.rotation = FRotator::ZeroRotator; // 0x14B51C3F8[22284]
	Data.velocity = FVector::ZeroVector;
	Data.angVelocity = FVector::ZeroVector;
	UWorld* World = GetWorld();
	if (World != nullptr && World->GetNetMode() == NM_Client)
	{
		Data.timestamp = AVRPawn::GetLocalInstanceWithWorld(World)->GetServerWorldTime();
	}
	else
	{
		Data.timestamp = World->TimeSeconds; // World +0x6C0
		if (bAllowAuthorityOverride) // +0xBC
		{
			Data.timestamp -= 0.05;
		}
	}
	if (propMovement != nullptr) // +0xA8
	{
		Data.position = propMovement->UpdatedComponent->GetComponentLocation();
		Data.rotation = propMovement->UpdatedComponent->GetComponentRotation(); // cached rotator (0x14412FA20[22284])
		Data.velocity = propMovement->Velocity;
		Data.angVelocity = propMovement->AngularVelocity;          // +0x4E0
		Data.simulationEnabled = propMovement->bSimulationEnabled; // +0x252 bit 2
		Data.bShouldUpdate = propMovement->bShouldUpdate;          // +0x122
		Data.bounces = propMovement->bounces;                      // +0x134
		Data.hitsCount = propMovement->hits;                       // +0x138
	}
	else
	{
		const USceneComponent* Root = GetOwner()->GetRootComponent();
		Data.position = Root != nullptr ? Root->GetComponentLocation() : FVector::ZeroVector;
		Data.rotation = Root != nullptr ? Root->GetComponentRotation() : FRotator::ZeroRotator;
	}
	if (grabbableComp != nullptr && grabbableComp->bIsGrabbed) // +0x1D8, +0x262
	{
		Data.isHolding = true;
		Data.isLeftHandHeld = grabbableComp->Grabber->isLeftHand; // +0x268 -> +0xEC
	}
	else
	{
		Data.isHolding = false;
		Data.isLeftHandHeld = false;
	}
	Data.owningActor = nullptr;
	return Data;
}
// 0x145415b30[22284] (server / standalone): stores Data (keeping the current owningActor, which is written back into Data) as the replicated
// state. A release thrown faster than PossessionChangeAboveSpeed relative to the thrower's replicated base velocity records the
// ownership time; hits newer than the last are reported to the disc (PlayerHitOnServerLuau, at most every 0.5 s unless the disc's
// rollback hit counters differ) with an unreliable hit multicast of |dv| / dt; any change of holding, hits, simulation, motion or
// update flag forces a net update.
void UA2PhysicsSync::ApplyServerData(const FReplicatedPhysicsObjectData& InData)
{
	FReplicatedPhysicsObjectData& Data = const_cast<FReplicatedPhysicsObjectData&>(InData); // shipping writes owningActor into it
	const bool bWasHolding = PhysicsSyncRepData.isHolding;
	const bool bWasSimulating = PhysicsSyncRepData.simulationEnabled;
	const bool bWasUpdating = PhysicsSyncRepData.bShouldUpdate;
	const bool bWasLeftHand = PhysicsSyncRepData.isLeftHandHeld;
	const int32 OldHits = PhysicsSyncRepData.hitsCount;
	const FVector OldVelocity = PhysicsSyncRepData.velocity;
	const double OldTimestamp = PhysicsSyncRepData.timestamp;
	Data.owningActor = PhysicsSyncRepData.owningActor;
	PhysicsSyncRepData = Data;
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PhysicsSync, PhysicsSyncRepData, this); // rep index 2

	if (bWasHolding && !PhysicsSyncRepData.isHolding)
	{
		if (AVRPawn* Thrower = Cast<AVRPawn>(PhysicsSyncRepData.owningActor))
		{
			const FVector ThrowerVelocity = Thrower->entity->GetLatestData().baseVelocity; // entity 0x1454067E0[22284], frequent data +0xB8
			if ((FVector(PhysicsSyncRepData.velocity) - ThrowerVelocity).Size() > PossessionChangeAboveSpeed) // +0x170
			{
				RecordOwnershipTimestamp(); // 0x1454137F0[22284]
			}
		}
	}
	AActor* Owner = GetOwner();
	if (bWasHolding != Data.isHolding || bWasLeftHand != Data.isLeftHandHeld)
	{
		Owner->ForceNetUpdate();
	}
	if (OldHits < Data.hitsCount)
	{
		const double WorldTime = GetWorld()->TimeSeconds;
		ADiscEntity* Disc = Cast<ADiscEntity>(Owner);
		if (Disc != nullptr && ((float)WorldTime > LastPlayerHitTime || Disc->RollbackPreviousPlayerHit != Disc->RollbackRecentPlayerHit)) // +0x190, +0x31C / +0x318
		{
			Disc->PlayerHitOnServerLuau(Disc, Data, bWasLeftHand);
			const float DeltaTime = (float)(Data.timestamp - (float)OldTimestamp);
			if (DeltaTime > 0.f)
			{
				const double Acceleration = (FVector(Data.velocity) - OldVelocity).Size() * (1.0 / DeltaTime);
				Disc->Multicast_UnreliablePlayerHit((float)Acceleration); // 0x145316460[22284]
			}
			LastPlayerHitTime = (float)(WorldTime + 0.5);
		}
		Owner->ForceNetUpdate();
	}
	if (bWasSimulating != Data.simulationEnabled)
	{
		Owner->ForceNetUpdate();
	}
	if (OldVelocity.IsNearlyZero(1e-4) != FVector(Data.velocity).IsNearlyZero(1e-4))
	{
		Owner->ForceNetUpdate();
	}
	if (bWasUpdating != PhysicsSyncRepData.bShouldUpdate)
	{
		Owner->ForceNetUpdate();
	}
}
// native thunk 0x145329a40, impl 0x14547ee60
void UA2PhysicsSync::OnRep_Data()
{
	// 0x14547ee60: `test rcx, rcx` then bHasBegunPlay (+0x93 & 0x10); no RF_MirroredGarbage test, so this is not IsValid(this).
	if (this == nullptr || !HasBegunPlay())
	{
		return;
	}

	if (LocalOwnerPingOverride > 0.0f && AVRPawn::GetLocalInstanceWithWorld(GetWorld()))
	{
		if (Cast<AVRPawn>(PhysicsSyncRepData.owningActor) == AVRPawn::GetLocalInstanceWithWorld(GetWorld()))
		{
			LocalOwnerPingOverride = -1.0f;
		}
	}

	if (HasLocalAuthority() || bAllowAuthorityOverride)
	{
		if (GetOwner()->GetLocalRole() != ROLE_Authority && primitiveComp)
		{
			primitiveComp->SetSimulatePhysics(bSavedSimulatePhysics);
			if (primitiveComp->BodyInstance.bNotifyRigidBodyCollision != bSavedNotifyRigidBodyCollision)
			{
				primitiveComp->SetNotifyRigidBodyCollision(bSavedNotifyRigidBodyCollision);
			}
		}
		return;
	}

	if (GetOwner()->GetLocalRole() != ROLE_Authority && primitiveComp)
	{
		primitiveComp->SetSimulatePhysics(false);
		if (primitiveComp->BodyInstance.bNotifyRigidBodyCollision)
		{
			primitiveComp->SetNotifyRigidBodyCollision(false);
		}
	}

	AVRPawn* OwningPawn = Cast<AVRPawn>(PhysicsSyncRepData.owningActor);
	bool bOwnerChanged = false;
	if (PhysicsSyncRepData.owningActor != currentOwner)
	{
		LastHitsCount = 0;
		bOwnerChanged = true;
		currentOwner = PhysicsSyncRepData.owningActor;
	}

	bool bLODSimOff = bForceLODSimOff;
	if (!bLODSimOff && LODComponent)
	{
		bLODSimOff = ForceLODSimOffAboveDistance < LODComponent->GetLODDistance() || !LODComponent->IsInView(); // +0x14C, +0xAC, +0xB0
	}
	bool bSimOff = false;
	// *qword_149C5CA08 (a2.SpectatorForceCodeLODsOff) vetoes the LOD sim-off
	bSimOff = IsSpectatorForceCodeLODsOff() ? false : bLODSimOff;

	if (OwningPawn && PhysicsSyncRepData.isHolding && OwningPawn->GetRenderer())
	{
		if (propMovement)
		{
			propMovement->bSimulationEnabled = false;
		}
		if (physicsSyncHelper)
		{
			SetHelperSimulationEnabled(physicsSyncHelper, false);
		}
		if (primitiveComp)
		{
			primitiveComp->Deactivate();
		}
		currentHand = PhysicsSyncRepData.isLeftHandHeld ? OwningPawn->GetRenderer()->lHand : OwningPawn->GetRenderer()->rHand;
		bLerpToHelper = false;
		SyncMode = 1;
		return;
	}

	if (!PhysicsSyncRepData.simulationEnabled || bSimOff)
	{
		if (propMovement)
		{
			propMovement->bSimulationEnabled = false;
		}
		if (physicsSyncHelper)
		{
			SetHelperSimulationEnabled(physicsSyncHelper, false);
		}
		if (primitiveComp)
		{
			primitiveComp->Deactivate();
		}
		SyncMode = 2;
		return;
	}

	if (!propMovement)
	{
		return;
	}

	propMovement->bSimulationEnabled = true;
	propMovement->bShouldUpdate = true;
	if (primitiveComp)
	{
		primitiveComp->Activate(false);
	}

	float ExtrapolationTime = 0.f;
	UWorld* World = GetWorld();
	if (World && World->GetNetMode() == NM_Client && AVRPawn::GetLocalInstanceWithWorld(GetWorld()))
	{
		const float Diff = (float)AVRPawn::GetLocalInstanceWithWorld(GetWorld())->GetDiffFromServerTime(PhysicsSyncRepData.timestamp);
		ExtrapolationTime = FMath::Max(FMath::Min(maxExtrapolationTime, Diff), 0.f);
	}

	FVector SimulatedLocation = PhysicsSyncRepData.position;
	if (physicsSyncHelper)
	{
		if (propMovement->bSimulationEnabled)
		{
			SetHelperSimulationEnabled(physicsSyncHelper, true);
		}
		AA2PhysicsSyncHelper* Helper = physicsSyncHelper;
		UPropMovementComponent* Src = propMovement;
		UPropMovementComponent* Dst = Helper->PropMovement;
		Dst->bShouldUpdate = Src->bShouldUpdate;
		Helper->SetActorLocationAndRotation(PhysicsSyncRepData.position, PhysicsSyncRepData.rotation);
		Dst->Velocity = PhysicsSyncRepData.velocity;
		Dst->AngularVelocity = PhysicsSyncRepData.angVelocity;
		Dst->GravityScale = Src->GravityScale;
		Dst->Restitution = Src->Restitution;
		Dst->Friction = Src->Friction;
		Dst->bBounceAngleAffectsFriction = Src->bBounceAngleAffectsFriction;
		Dst->bFrictionAffectsBounceDirection = Src->bFrictionAffectsBounceDirection;
		Dst->RestitutionFactorSpeedCurve = Src->RestitutionFactorSpeedCurve;
		Dst->RollingBounceSpeedThreshold = Src->RollingBounceSpeedThreshold;
		Dst->PreviousRollingNormal = Src->PreviousRollingNormal;
		Dst->PreviousHitNormal = Src->PreviousHitNormal;
		Dst->PreviousHitTime = Src->PreviousHitTime;
		Dst->bUseSlidingFriction = Src->bUseSlidingFriction;
		Dst->gravityComponent = Src->gravityComponent;
		Dst->MaxSpeed = Src->MaxSpeed;
		Dst->MaxAngularSpeed = Src->MaxAngularSpeed;
		Dst->EffectiveDrag = Src->EffectiveDrag;
		Dst->MaxDragAcceleration = Src->MaxDragAcceleration;
		Dst->AngularDamping = Src->AngularDamping;
		Dst->AngularDampingWhenStopped = Src->AngularDampingWhenStopped;
		Dst->CrossSpinAngularDecayFactor = Src->CrossSpinAngularDecayFactor;
		Dst->bApplyMagnusEffect = Src->bApplyMagnusEffect;
		Dst->MagnusEffectFactor = Src->MagnusEffectFactor;
		Dst->BounceMode = Src->BounceMode;
		Dst->MassDistribution = Src->MassDistribution;
		Dst->MomentOfInertia = Src->MomentOfInertia;
		Dst->EffectiveMass = Src->EffectiveMass;
		Dst->EffectiveRadius = Src->EffectiveRadius;
		Dst->RollingFriction = Src->RollingFriction;
		Dst->KineticFriction = Src->KineticFriction;
		Dst->StaticFriction = Src->StaticFriction;
		Dst->FrictionBounceScale = Src->FrictionBounceScale;
		Dst->SpinBounceFrictionScale = Src->SpinBounceFrictionScale;
		Dst->CrossSpinCurveStrength = Src->CrossSpinCurveStrength;
		// Extrapolate the helper forward by the server time difference.
		Dst->TickComponent(ExtrapolationTime, LEVELTICK_ViewportsOnly, nullptr);
		SimulatedLocation = Helper->GetActorLocation();
	}

	AActor* Owner = GetOwner();
	const float Distance = (SimulatedLocation - Owner->GetActorLocation()).Size();
	bool bNeedsCorrection = Distance > LerpCorrectionMinDistanceThreshold;
	if (Distance > LerpCorrectionMaxDistanceThreshold)
	{
		bNeedsCorrection = true;
	}
	const bool bWithinLerpRange = Distance <= LerpCorrectionMaxDistanceThreshold;
	if (currentHand)
	{
		currentHand = nullptr;
		bNeedsCorrection = true;
	}

	if (LastHitsCount < PhysicsSyncRepData.hitsCount)
	{
		if (ADiscEntity* Disc = Cast<ADiscEntity>(GetOwner()))
		{
			const double WorldTime = GetWorld()->TimeSeconds;
			if ((double)Disc->LastHitWorldTime < WorldTime) // +0x314
			{
				Disc->LastHitWorldTime = (float)WorldTime;
			}
		}
		bNeedsCorrection = true;
		LastHitsCount = PhysicsSyncRepData.hitsCount;
	}

	const bool bForceUpdate = bNeedsCorrection || bOwnerChanged;
	const bool bWasStopped = propMovement->Velocity.IsNearlyZero(0.0001f);
	const bool bIsStopped = PhysicsSyncRepData.velocity.IsNearlyZero(0.0001f);
	const bool bChanged = bForceUpdate || (bIsStopped != bWasStopped);

	if ((SyncMode != 0 || bChanged) && !currentHand)
	{
		if (!bWithinLerpRange || !physicsSyncHelper)
		{
			Owner->SetActorLocationAndRotation(PhysicsSyncRepData.position, PhysicsSyncRepData.rotation);
		}
		if (propMovement)
		{
			propMovement->Velocity = PhysicsSyncRepData.velocity;
			propMovement->AngularVelocity = PhysicsSyncRepData.angVelocity;
		}
		if (bWithinLerpRange && physicsSyncHelper)
		{
			bLerpToHelper = true;
			SyncMode = 0;
			return;
		}
		if (propMovement)
		{
			propMovement->TickComponent(ExtrapolationTime, LEVELTICK_ViewportsOnly, nullptr);
		}
	}
	SyncMode = 0;
}
#endif // CL 22284 reference (stubbed)
