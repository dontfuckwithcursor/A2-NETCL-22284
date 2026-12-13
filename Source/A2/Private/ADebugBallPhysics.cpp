// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1453e0530): owned function CHANGED since CL 22284 (0x14535dbb0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453ea7c0): owned function CHANGED since CL 22284 (0x145362aa0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453f4110): cited-game function CHANGED since CL 22284 (0x14536e900); re-reconstruct from the 31419 binary
// NOTE: done: DoMove (impl 0x1453f4110). No virtuals file (the ctor isn't in the decomp). Source: Debug/DebugBallPhysics.cpp.
// NOTE: the sweep goes through FSafeMoveUtil::SafeMoveUpdatedComponent (FRotator overload 0x14557e360).
#include "ADebugBallPhysics.h"
#include "Components/SphereComponent.h"
#include "TimerManager.h"
#include "Engine/World.h"

// native thunk 0x145369ea0, impl 0x1453f4110
void ADebugBallPhysics::DoMove()
{
	SetActorLocation(StartLocation, false, nullptr, ETeleportType::None);

	FHitResult Hit;
	const FRotator Rotation = RootComponent ? RootComponent->GetComponentRotation() : FRotator::ZeroRotator;
	SafeMoveUtil.SafeMoveUpdatedComponent(MoveDelta, Rotation, true, Hit, ETeleportType::None); // +0x2B8, 0x14557e360

	UE_LOG(LogTemp, Display, TEXT("Did DebugBallPhysics sweep, results:\nTime: %f, Distance: %f, ImpactPoint: %s, ImpactNormal: %s, Location: %s"),
		Hit.Time, Hit.Distance, *Hit.ImpactPoint.ToString(), *Hit.ImpactNormal.ToString(), *Hit.Location.ToString());
}

// 0x1453e0530
ADebugBallPhysics::ADebugBallPhysics()
{
	MoveDelta = FVector::ZeroVector;      // +0x298
	StartLocation = FVector::ZeroVector;  // +0x2D0
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= ~2
	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent")); // +0x2B0
	SetRootComponent(SphereComponent);
}

// slot 114, 0x1453ea7c0: Super; the start location is the current one, the move helper drives the sphere (Init 0x145585ba0, flags 0),
// and DoMove repeats every 2.5 s (looping timer, no first delay override; the handle is a local in shipping).
void ADebugBallPhysics::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetActorLocation(); // +0x2D0
	SafeMoveUtil.Init(MOVECOMP_NoFlags, SphereComponent); // +0x2B8, +0x2B0
	FTimerHandle TimerHandle;
	GetWorldTimerManager().SetTimer(TimerHandle, FTimerDelegate::CreateUObject(this, &ADebugBallPhysics::DoMove), 2.5f, true, -1.0f);
}
