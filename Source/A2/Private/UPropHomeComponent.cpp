// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145334000); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145334750); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145466b00): owned function CHANGED since CL 22284 (0x1453d83c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453df510); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453eab00); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454834c0): cited-game function CHANGED since CL 22284 (0x1453f4440); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453fd440); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1455b0c50): cited-game function CHANGED since CL 22284 (0x1454abeb0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done (mc helper #30): ctor 0x145466b00 (default ctor: FObjectInitializer::Get, ictor 0x14538cb70), GetLifetimeReplicatedProps
// NOTE:   (slot 62, 0x1453eab00[22284]), BeginPlay (slot 118, 0x1453df510[22284]), TickComponent (slot 121, 0x1453fd440[22284]), ReceivePropGrabbed (inlined in
// NOTE:   thunk 0x14538e4a0), ReceivePropReleased 0x1454815d0, ResetToHome 0x1454834c0. Slot 84 ValidateGeneratedRepEnums is UHT-generated;
// NOTE:   dtor 0x145334000[22284] compiler-generated. Every own function is real; nothing left. Layout: all members reflected, asserted below.
// NOTE: Findings: the distance thresholds scale by the .data float 0x1496f9458 (100.0f). pedis refs shows only plain loads (no store, no lea),
// NOTE:   so it is never written or address-taken: mirrored here as a file-local static (AVRPawn.cpp keeps its own copy, MomentumTransferRange).
// NOTE:   ResetToHome: AActor vtable +0x6F0 = FindComponentByClass; UPrimitiveComponent +0x708 SetPhysicsLinearVelocity, +0x718
// NOTE:   SetPhysicsAngularVelocityInRadians; 0x1455b0c50 = UGrabComponent::ForceRelease impl; 0x14350cb10 = AActor::SetActorLocation.
#include "UPropHomeComponent.h"
#include "UGrabbableComponent.h"
#include "UGrabComponent.h"
#include "UPropMovementComponent.h"
#include "Components/PrimitiveComponent.h"
#include "GameFramework/Actor.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UPropHomeComponent, distanceMode) == 0xA9, "UPropHomeComponent::distanceMode +0xA9");
static_assert(STRUCT_OFFSET(UPropHomeComponent, homePoint) == 0xB0, "UPropHomeComponent::homePoint +0xB0");
static_assert(STRUCT_OFFSET(UPropHomeComponent, disablePhysicsOnReset) == 0xE0, "UPropHomeComponent::disablePhysicsOnReset +0xE0");
static_assert(STRUCT_OFFSET(UPropHomeComponent, startingPoint) == 0xE8, "UPropHomeComponent::startingPoint +0xE8");
static_assert(STRUCT_OFFSET(UPropHomeComponent, homeActor) == 0x118, "UPropHomeComponent::homeActor +0x118");
static_assert(STRUCT_OFFSET(UPropHomeComponent, homeOffset) == 0x140, "UPropHomeComponent::homeOffset +0x140");
static_assert(STRUCT_OFFSET(UPropHomeComponent, isHomeOffsetRelative) == 0x158, "UPropHomeComponent::isHomeOffsetRelative +0x158");
static_assert(STRUCT_OFFSET(UPropHomeComponent, resetOutOfBoundsDelay) == 0x15C, "UPropHomeComponent::resetOutOfBoundsDelay +0x15C");
static_assert(STRUCT_OFFSET(UPropHomeComponent, resetAfterReleasedDelay) == 0x160, "UPropHomeComponent::resetAfterReleasedDelay +0x160");
static_assert(STRUCT_OFFSET(UPropHomeComponent, minDistanceForReleasedReset) == 0x164, "UPropHomeComponent::minDistanceForReleasedReset +0x164");
static_assert(STRUCT_OFFSET(UPropHomeComponent, resetDistance) == 0x168, "UPropHomeComponent::resetDistance +0x168");
static_assert(STRUCT_OFFSET(UPropHomeComponent, outOfBoundsTimer) == 0x170, "UPropHomeComponent::outOfBoundsTimer +0x170");
static_assert(STRUCT_OFFSET(UPropHomeComponent, releasedTimer) == 0x174, "UPropHomeComponent::releasedTimer +0x174");
static_assert(sizeof(UPropHomeComponent) == 0x178, "UPropHomeComponent shipping size 0x178");
#endif
namespace
{
	// shipping .data float 0x1496f9458 (initial 100.0f; only ever loaded, never stored or address-taken).
	static float PropHomeDistanceScale = 100.0f;
}
// 0x145466b00
UPropHomeComponent::UPropHomeComponent()
{
	// CL 31419 ctor 0x145466b00 (no SetIsReplicatedByDefault)
	bShouldBeTicking = true;        // +0xA8
	disablePhysicsOnReset = true;   // +0xE0
	bUseOutOfBoundsTimer = false;   // +0x16C
	PrimaryComponentTick.bCanEverTick = true;           // +0x42 = (+0x42 & ~4) | 2
	PrimaryComponentTick.bStartWithTickEnabled = false;
	PrimaryComponentTick.TickInterval = 1.0f;           // +0x44
	distanceMode = EPropHomeDistanceMode::FromStart;
	homePoint = FVector::ZeroVector;
	homeActor = nullptr;
	homeOffset = FVector::ZeroVector;
	isHomeOffsetRelative = true;
	resetOutOfBoundsDelay = 3.0f;
	resetAfterReleasedDelay = 20.0f;
	minDistanceForReleasedReset = 3.0f;
	resetDistance = 20.0f;
	outOfBoundsTimer = 3.0f;
	releasedTimer = -1.0f;
}
// slot 118, 0x14546ee20 (CL 31419: clients skip it; rotations are recorded too; the TickInterval store moved to the ctor)
void UPropHomeComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x1436f9ba0
	if (GetWorld() != nullptr && GetWorld()->GetNetMode() == NM_Client) // +0xA0 / 0x14370bda0, 0x14402cf90
	{
		return;
	}
	startingPoint = GetOwner()->GetActorLocation();    // +0xE8 (root +0x200, else ZeroVector)
	startingRotation = GetOwner()->GetActorRotation(); // +0x100 (root rotation cache 0x1420ce6f0, else ZeroRotator)
	if (distanceMode == EPropHomeDistanceMode::FromStaticActor && homeActor.Get() != nullptr) // +0xA9, +0x118
	{
		homePoint = homeActor.Get()->GetActorLocation();    // +0xB0
		homeRotation = homeActor.Get()->GetActorRotation(); // +0xC8
	}
	else if (distanceMode == EPropHomeDistanceMode::FromStart)
	{
		homePoint = startingPoint;
		homeRotation = startingRotation;
	}
}
// slot 121, 0x1453fd440[22284]
void UPropHomeComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); // 0x14371c670

	if (distanceMode == EPropHomeDistanceMode::FromMovingActor && homeActor.Get())
	{
		homePoint = homeActor->GetActorLocation();
	}

	if (distanceMode != EPropHomeDistanceMode::None)
	{
		if ((homePoint - GetOwner()->GetActorLocation()).Size() <= PropHomeDistanceScale * resetDistance)
		{
			outOfBoundsTimer = resetOutOfBoundsDelay;
		}
		else if (outOfBoundsTimer >= 0.0f)
		{
			outOfBoundsTimer -= DeltaTime;
			if (outOfBoundsTimer <= 0.0f)
			{
				ResetToHome();
			}
		}
	}

	if (releasedTimer >= 0.0f && distanceMode != EPropHomeDistanceMode::None)
	{
		if ((homePoint - GetOwner()->GetActorLocation()).Size() > PropHomeDistanceScale * minDistanceForReleasedReset)
		{
			releasedTimer -= DeltaTime;
			if (releasedTimer <= 0.0f)
			{
				ResetToHome();
			}
		}
	}
}
// native thunk 0x14538e4a0 (body inlined in the thunk)
void UPropHomeComponent::ReceivePropGrabbed()
{
	releasedTimer = -1.0f;
}

// native thunk 0x14538e4c0, impl 0x1454815d0
void UPropHomeComponent::ReceivePropReleased()
{
	releasedTimer = resetAfterReleasedDelay;
}

// native thunk 0x14538e560, impl 0x1454834c0
void UPropHomeComponent::ResetToHome()
{
	if (distanceMode == EPropHomeDistanceMode::FromStart)
	{
		homePoint = startingPoint;
	}

	FVector Target = homePoint;
	if (isHomeOffsetRelative && homeActor.Get())
	{
		Target += homeActor->GetActorRotation().RotateVector(homeOffset); // 0x1410ad310
	}
	else
	{
		Target += homeOffset;
	}

	if (UGrabbableComponent* Grabbable = GetOwner()->FindComponentByClass<UGrabbableComponent>())
	{
		if (Grabbable->Grabber)
		{
			Grabbable->Grabber->ForceRelease(false, true); // 0x1455b0c50
		}
	}

	GetOwner()->SetActorLocation(Target, false, nullptr, ETeleportType::None); // 0x14350cb10

	if (UPrimitiveComponent* Primitive = GetOwner()->FindComponentByClass<UPrimitiveComponent>())
	{
		Primitive->SetPhysicsLinearVelocity(FVector::ZeroVector, false, NAME_None);
		Primitive->SetPhysicsAngularVelocityInRadians(FVector::ZeroVector, false, NAME_None);
		if (UPropMovementComponent* Movement = GetOwner()->FindComponentByClass<UPropMovementComponent>())
		{
			Movement->Velocity = FVector::ZeroVector;        // +0xC0
			Movement->AngularVelocity = FVector::ZeroVector; // +0x4E0
			if (disablePhysicsOnReset)
			{
				Movement->bSimulationEnabled = false; // +0x252 bit 2
			}
		}
	}

	outOfBoundsTimer = resetOutOfBoundsDelay;
	releasedTimer = -1.0f;
}

