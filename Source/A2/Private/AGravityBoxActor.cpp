// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1455b9690): cited-game function CHANGED since CL 22284 (0x1454b82e0); re-reconstruct from the 31419 binary
// NOTE: OnOverlapBegin/End: the exec thunks 0x14537f500 / 0x14537f900 are shared (identical-code folding) with AGravitySphereActor, so the
// NOTE:   bodies are AGravitySphereActor's (impl 0x1455b9690 / its OnOverlapEnd) on the same +0x2C8 OverlappingPawns array.
#include "AGravityBoxActor.h"
#include "Components/BoxComponent.h"
#include "AVRPawn.h"
#include "UA2GravityComponent.h"

// slot 114, shipping 0x1455a6f00
void AGravityBoxActor::BeginPlay()
{
	Super::BeginPlay();
	boxTrigger->SetCollisionProfileName(CollisionProfileName, true); // +0x2B8, vtable +0x738, +0x2C0
}

// The shipping category (byte 0x14b80d7f8[22284]) is runtime-initialised; declared here with a Warning default so the per-tick Display line
// below stays silent unless the category is raised.
DEFINE_LOG_CATEGORY_STATIC(LogGravityBoxActor, Warning, All);

// native thunk 0x14537f500 (impl 0x1455b9690, shared with AGravitySphereActor)
void AGravityBoxActor::OnOverlapBegin(AActor* overlappedActor, AActor* otherActor)
{
	if (AVRPawn* Pawn = Cast<AVRPawn>(otherActor))
	{
		OverlappingPawns.AddUnique(Pawn);
	}
}

// native thunk 0x14537f900 (shared with AGravitySphereActor)
void AGravityBoxActor::OnOverlapEnd(AActor* overlappedActor, AActor* otherActor)
{
	if (AVRPawn* Pawn = Cast<AVRPawn>(otherActor))
	{
		OverlappingPawns.Remove(Pawn);
		Pawn->GravityComponent->RemoveGravityModifier(GetName());
	}
}

// 0x14559df00
AGravityBoxActor::AGravityBoxActor()
{
	ArenaZone = 0.2f;        // +0x298
	TransitionZone = 0.3f;   // +0x29C
	ThrusterZone = 0.35f;    // +0x2A0 (+0x2A4..+0x2A7 = false)
	CancelYAxis = true;      // dword +0x2A8 = 0x10000
	CollisionProfileName = FName(TEXT("OverlapAllDynamic")); // +0x2B8
	PrimaryActorTick.bCanEverTick = true; // +0x3A |= 2
	gravity = 850.f;         // +0x2C0
	boxTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Box Trigger")); // +0x2B0 (not attached or made root by the ctor)
	OnActorBeginOverlap.AddDynamic(this, &AGravityBoxActor::OnOverlapBegin); // +0x1E3
	OnActorEndOverlap.AddDynamic(this, &AGravityBoxActor::OnOverlapEnd);     // +0x1E4
	PrimaryActorTick.TickGroup = TG_PostPhysics; // byte +0x38 = 4 (0x14103a6e0)
}

// slot 158, 0x1455ccd50: Super::Tick, then the overlapping pawns' gravity update.
void AGravityBoxActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	UpdateOverlappingPawns();
}

// 0x1455a52f0. Ratio = clamp(distance from the box centre / largest scaled box extent, 0, 1); Strength = Ratio * gravity. Unlike the
// sphere version the gravity direction is the raw pawn - box offset (not normalized). The zone logic matches
// AGravitySphereActor::UpdateOverlappingPawns, including the two InvertGravity paths that leave the loop after their call.
void AGravityBoxActor::UpdateOverlappingPawns()
{
	const FVector ScaledExtent = boxTrigger->GetUnscaledBoxExtent() * boxTrigger->GetComponentScale(); // +0x210 * ComponentToWorld scale
	const float MaxGravityDistance = (float)FMath::Max(FMath::Max(ScaledExtent.Y, ScaledExtent.X), ScaledExtent.Z);
	for (AVRPawn* Pawn : OverlappingPawns)
	{
		const FVector Delta = Pawn->GetActorLocation() - boxTrigger->GetComponentLocation();
		const float Distance = (float)Delta.Size();
		const float Ratio = FMath::Clamp((1.0f / MaxGravityDistance) * Distance, 0.f, 1.f);
		const float Strength = Ratio * gravity; // +0x2C0
		UE_LOG(LogGravityBoxActor, Display, TEXT("scaledGravity: %f, distanceFraction: %f, maxGravityDistance: %f, distance %f"), Strength, Ratio,
			MaxGravityDistance, Distance); // GravityBoxActor.cpp:79 (category byte 0x14b80d7f8[22284])

		FA2Gravity Gravity;
		Gravity.GravityDir = Delta;
		Gravity.GravityScale = 0.f;
		Gravity.bInitialized = false;
		Gravity.bIsAdditive = false;
		if (Ratio <= ArenaZone) // +0x298
		{
			if (!Pawn->bSlidingAllowed) { Pawn->bSlidingAllowed = true; }   // +0x1C88
			if (!Pawn->bEnableThrusters) { Pawn->bEnableThrusters = true; } // +0x1C89
			Gravity.bAffectsOrientation = false;
			Pawn->GravityComponent->SetGravityModifier(GetName(), Gravity); // +0x930, 0x1453cd940
			continue;
		}
		Gravity.bAffectsOrientation = true;
		const bool bSlidingAllowed = !DisableSlidingOutsideArenaZones; // +0x2A8
		if (Ratio <= TransitionZone) // +0x29C
		{
			if (Pawn->bSlidingAllowed != bSlidingAllowed) { Pawn->bSlidingAllowed = bSlidingAllowed; }
			if (!Pawn->bEnableThrusters) { Pawn->bEnableThrusters = true; }
			Pawn->GravityComponent->SetGravityModifier(GetName(), Gravity);
			continue;
		}
		if (Ratio <= ThrusterZone) // +0x2A0
		{
			if (InvertGravity) // +0x2A6
			{
				if (Pawn->bSlidingAllowed != bSlidingAllowed) { Pawn->bSlidingAllowed = bSlidingAllowed; }
				if (Pawn->bEnableThrusters != AllowThrustersInGravZones) { Pawn->bEnableThrusters = AllowThrustersInGravZones; } // +0x2A7
				Gravity.GravityScale = Strength;
				Pawn->GravityComponent->SetGravityModifier(GetName(), Gravity);
				return;
			}
			if (Pawn->bSlidingAllowed != bSlidingAllowed) { Pawn->bSlidingAllowed = bSlidingAllowed; }
			if (!Pawn->bEnableThrusters) { Pawn->bEnableThrusters = true; }
			Pawn->GravityComponent->SetGravityModifier(GetName(), Gravity);
			continue;
		}
		if (InvertGravity)
		{
			if (Pawn->bSlidingAllowed != bSlidingAllowed) { Pawn->bSlidingAllowed = bSlidingAllowed; }
			if (!Pawn->bEnableThrusters) { Pawn->bEnableThrusters = true; }
			Pawn->GravityComponent->SetGravityModifier(GetName(), Gravity);
			return;
		}
		if (Pawn->bSlidingAllowed != bSlidingAllowed) { Pawn->bSlidingAllowed = bSlidingAllowed; }
		if (Pawn->bEnableThrusters != AllowThrustersInGravZones) { Pawn->bEnableThrusters = AllowThrustersInGravZones; }
		Gravity.GravityScale = Strength;
		Pawn->GravityComponent->SetGravityModifier(GetName(), Gravity);
	}
}
