// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1453a4420): cited-game function CHANGED since CL 22284 (0x14534a2a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1454d7bee); re-reconstruct from the 31419 binary
// NOTE: (mc helper #27) done: ctor 0x145560410, BeginPlay (slot 118) 0x145565080, TickComponent (slot 121) 0x145591590; layout asserted.
// NOTE: Slots verified against the USceneComponent vtable 0x147c80170: only 0 (implicit dtor 0x1453a4420, frees the two sampler arrays),
// NOTE:   118 and 121 differ. No UFUNCTIONs; no direct callers of the ctor besides the ictor 0x1453a3090.
// NOTE: The two samplers are FA2PawnVelocitySampler (AVRPawn.h). FINDING for its owner: shipping's inline sampler init (here and in the
// NOTE:   AVRPawn ctor 0x1454d7bee[22284]) writes only Head, LastFrame, CurrentTime, Count and Samples; LastPosition (+0x10) and the pad at +0x04
// NOTE:   are not written, while the project struct value-initializes them (no behavior change: UObject memory is zeroed).
// NOTE: The shipping tail +0x2B8..+0x2BF is alignment padding (USceneComponent is 16-byte aligned).
#include "UVelocityTracker.h"
#include "Engine/World.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(USceneComponent) == 0x240, "USceneComponent shipping size 0x240");
static_assert(sizeof(FA2PawnVelocitySampler) == 0x40, "sampler shipping sizeof 0x40");
static_assert(STRUCT_OFFSET(UVelocityTracker, doManualTick) == 0x240, "shipping +0x240");
static_assert(STRUCT_OFFSET(UVelocityTracker, maxDataPoints) == 0x244, "shipping +0x244");
static_assert(STRUCT_OFFSET(UVelocityTracker, ParentLocationSampler) == 0x248, "shipping +0x248");
static_assert(STRUCT_OFFSET(UVelocityTracker, LocationSampler) == 0x288, "shipping +0x288");
static_assert(sizeof(UVelocityTracker) == 0x2D0, "UVelocityTracker shipping size 0x2D0");
#endif

// 0x145560410: default ctor (FObjectInitializer::Get()). doManualTick = 0 (+0x230), PrimaryComponentTick.bCanEverTick (`or [+0x42], 2`),
// maxDataPoints = 10 (qword store at +0x234, which also zeroes the first sampler's Head), and the two samplers' inline defaults
// (LastFrame -1, CurrentTime -1.0f, Count 10, empty Samples).
UVelocityTracker::UVelocityTracker()
{
	PrimaryComponentTick.bCanEverTick = true;
	maxDataPoints = 10;
}

// slot 118, 0x145565080: Super (UActorComponent::BeginPlay 0x1436f9ba0), then Init 0x145570f80 on both samplers with maxDataPoints
// (read directly before each call).
void UVelocityTracker::BeginPlay()
{
	Super::BeginPlay();
	ParentLocationSampler.Init(maxDataPoints);
	LocationSampler.Init(maxDataPoints);
}

// slot 121, 0x145591590. The world location (ComponentToWorld translation +0x1F0) is copied first; AttachParent (+0xB8) replaces the
// first sampler's input with its RelativeLocation (+0x130). GetWorld() (WorldPrivate +0xA0 or GetWorld_Uncached) and TimeSeconds
// (+0x6C0, double -> float) are read again for the second sample.
void UVelocityTracker::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!doManualTick)
	{
		const FVector Location = GetComponentLocation();
		FVector ParentLocation = Location;
		if (USceneComponent* Parent = GetAttachParent())
		{
			ParentLocation = Parent->GetRelativeLocation();
		}
		ParentLocationSampler.AddSample(DeltaTime, (float)GetWorld()->TimeSeconds, ParentLocation);
		LocationSampler.AddSample(DeltaTime, (float)GetWorld()->TimeSeconds, Location);
	}
}
