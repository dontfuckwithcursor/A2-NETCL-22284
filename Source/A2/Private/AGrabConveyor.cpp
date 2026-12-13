// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145326b20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14546cc10): owned function CHANGED since CL 22284 (0x1453dda90); re-reconstruct from the 31419 binary
// NOTE: Both UFUNCTIONs done. ConnectToGrabbable spawns a UGrabbableReference proxy that forwards to this conveyor's
// NOTE:   GrabbableComponent and snaps it onto the given scene component.
// NOTE: ctor 0x145464f40 done 1:1 (mc #47): "Path" USplineComponent = root, SetMobility(Static) once (vslot 181);
// NOTE:   "GrabbableComponent" attached to RootComponent, bIsClimbable = true; MaxDrawDistance 2500, Speed 1, no tick.
#include "AGrabConveyor.h"
#include "UGrabbableReference.h"
#include "UGrabbableComponent.h"
#include "Components/SplineComponent.h"
#include "Components/SplineMeshComponent.h"

// shipping 0x145464f40 (ictor 0x14537dae0). Default ctor: AActor::AActor() 0x1434e0cc0 is called with `this` only.
AGrabConveyor::AGrabConveyor()
{
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= ~0x02

	// member defaults, in store order
	MaxDrawDistance = 2500.0f;         // +0x298 = 0x451C4000
	bGrindRail = false;                // word +0x2CC = 0
	bAutomaticallyMergeMesh = false;

	SplineComponent = CreateDefaultSubobject<USplineComponent>("Path"); // FName(ANSI) 0x141149d20, CDSO 0x1412e33d0 (required, not transient)
	SplineComponent->SetMobility(EComponentMobility::Static);          // vslot 181 (+0x5A8), edx = 0
	SetRootComponent(SplineComponent);                                  // 0x143510cc0

	GrabbableComponent = CreateDefaultSubobject<UGrabbableComponent>("GrabbableComponent");
	GrabbableComponent->SetupAttachment(RootComponent); // 0x1437e2330, parent = this+0x1A8 (RootComponent), socket NAME_None
	GrabbableComponent->bIsClimbable = true;            // +0x261 = 1

	Speed = 1.0f; // +0x2C8 = 0x3F800000 (last store)
}
// native thunk 0x14537eef0, impl 0x145473c50
void AGrabConveyor::ConnectToGrabbable(USceneComponent* SceneComponent)
{
	if (SceneComponent != nullptr)
	{
		UGrabbableReference* Reference = NewObject<UGrabbableReference>(this);
		Reference->BaseGrabbable = GrabbableComponent;
		Reference->bFollowRefEvenIfAlreadyGrabbed = true;
		Reference->RegisterComponent();
		Reference->AttachToComponent(SceneComponent, FAttachmentTransformRules::SnapToTargetNotIncludingScale, NAME_None);
	}
}

// native thunk 0x142f34030
// native thunk 0x145326b20[22284] (inlined: returns the byte at +0x2CC)
bool AGrabConveyor::IsGrindRail()
{
	return bGrindRail;
}


// 0x14546cc10
void AGrabConveyor::BeginPlay()
{
	Super::BeginPlay(); // 0x143548e40
	// every spline mesh segment gets a grab proxy forwarding to GrabbableComponent (+0x230 = it, +0x238 = true)
	TArray<USplineMeshComponent*> Segments;
	GetComponents<USplineMeshComponent>(Segments);
	for (USplineMeshComponent* Segment : Segments)
	{
		if (Segment == nullptr)
		{
			continue;
		}
		UGrabbableReference* Reference = NewObject<UGrabbableReference>(this);
		Reference->BaseGrabbable = GrabbableComponent;
		Reference->bFollowRefEvenIfAlreadyGrabbed = true;
		Reference->RegisterComponent(); // 0x143713e90
		Reference->AttachToComponent(Segment, FAttachmentTransformRules::SnapToTargetNotIncludingScale, NAME_None); // vtable +0x4B8
	}
	if (GrabbableComponent == nullptr)
	{
		return;
	}
	// the four hooks of the grabbable (lambdas 0x1454704b0 / 0x145470550 / 0x140b9c1f0 / 0x145470560)
	GrabbableComponent->ConveyorVelocityFunc = [this](const FVector& HandLocation, const FVector& PlayerVelocity)
	{
		return ComputeConveyorVelocity(HandLocation, PlayerVelocity);
	};
	GrabbableComponent->IsConveyorGrindRailFunc = [this]() { return bGrindRail; };
	GrabbableComponent->IsGrabConveyorFunc = []() { return true; };
	// 0x145469fe0: the climb ends at either end of an open spline
	GrabbableComponent->ShouldEndClimbFunc = [this](const FVector& Location)
	{
		if (SplineComponent->IsClosedLoop()) // 0x14381d300
		{
			return false;
		}
		const float Key = SplineComponent->FindInputKeyClosestToWorldLocation(Location);
		return Key <= 0.f || Key >= (float)(SplineComponent->GetNumberOfSplinePoints() - 1); // 0x1437854c0
	};
}
// 0x145476f60: the hooks capture this, so they are dropped with the actor
void AGrabConveyor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (GrabbableComponent != nullptr)
	{
		GrabbableComponent->ConveyorVelocityFunc = nullptr;
		GrabbableComponent->IsConveyorGrindRailFunc = nullptr;
		GrabbableComponent->IsGrabConveyorFunc = nullptr;
		GrabbableComponent->ShouldEndClimbFunc = nullptr;
	}
	Super::EndPlay(EndPlayReason);
}
// 0x145467b00
FVector AGrabConveyor::ComputeConveyorVelocity(const FVector& HandLocation, const FVector& PlayerVelocity)
{
	const float Key = SplineComponent->FindInputKeyClosestToWorldLocation(HandLocation);
	const float Distance = SplineComponent->GetDistanceAlongSplineAtSplineInputKey(Key); // 0x14380fff0
	const FVector Closest = SplineComponent->GetLocationAtDistanceAlongSpline(Distance, ESplineCoordinateSpace::World); // 0x1438122d0
	Direction = SplineComponent->GetWorldDirectionAtDistanceAlongSpline(Distance);   // +0x2D0
	const FVector VelocityDir = PlayerVelocity.GetSafeNormal();
	const float Dot = (float)FVector::DotProduct(VelocityDir, Direction);
	if (Dot < 0.f)
	{
		Direction = -Direction; // ride the way the player is already moving
	}
	if (FVector::DistSquared(HandLocation, Closest) > 100.0)
	{
		Direction = (Closest - HandLocation).GetSafeNormal(); // more than 10 cm off the line: pull back onto it first
	}
	double SpeedValue = 100.f * Speed; // flt 0x1496f9458 = 100
	if (bGrindRail || SpeedValue <= PlayerVelocity.Size())
	{
		SpeedValue = PlayerVelocity.Size() * FMath::Abs(Dot);
	}
	Result = Direction * SpeedValue; // +0x2E8
	return Result;
}