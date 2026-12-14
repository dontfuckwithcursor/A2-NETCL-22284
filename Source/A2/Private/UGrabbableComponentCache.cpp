// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145571090): owned function CHANGED since CL 22284 (0x1454b1fe0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1454b20ac); re-reconstruct from the 31419 binary
// NOTE: Done. Real vtable 0x1485e4688 (decomp\virtuals entry is a sibling's). Overrides: Initialize 0x145571090,
// NOTE:   Deinitialize 0x145568eb0, DoesSupportWorldType 0x143d5d660. Logs from GrabbableComponentCache.cpp:9/28 (LogTemp, Display).
// NOTE: The spawned actor's grabbableComp bIsPooledGrabbable (+0x260, non-reflected) is set together with bIsClimbable via one
// NOTE:   16-bit store 0x0101.
// NOTE: Findings: 0x144016810 = FActorSpawnParameters ctor; 0x143aabd40 = UWorld::SpawnActor(UClass*, const FVector*, const FRotator*, const FActorSpawnParameters&).
#include "UGrabbableComponentCache.h"
#include "AGrabbableActor.h"
#include "UGrabbableComponent.h"
#include "Engine/World.h"
#include "Subsystems/SubsystemCollection.h"

// slot 88, 0x145571090
void UGrabbableComponentCache::Initialize(FSubsystemCollectionBase& Collection)
{
	UE_LOG(LogTemp, Display, TEXT("Creating grab pool, size: %i"), GrabPool.Num());
	GrabPool.Empty(2);

	// Unrolled twice in shipping.
	for (int32 Index = 0; Index < 2; ++Index)
	{
		AGrabbableActor* GrabbableActor = Cast<AGrabbableActor>(GetWorld()->SpawnActor(AGrabbableActor::StaticClass(), nullptr, nullptr, FActorSpawnParameters()));
		// 0x1454b20ac[22284]: one 16-bit store 0x0101 sets +0x260 (non-reflected) and +0x261 together.
		GrabbableActor->grabbableComp->bIsPooledGrabbable = true;
		GrabbableActor->grabbableComp->bIsClimbable = true;
		GrabPool.Add(GrabbableActor);
	}
}

// slot 89, 0x145568eb0
void UGrabbableComponentCache::Deinitialize()
{
	UE_LOG(LogTemp, Display, TEXT("destroying grab pool, size: %i"), GrabPool.Num());
	GrabPool.Empty();
}

// slot 94, 0x143d5d660
bool UGrabbableComponentCache::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

// 0x14557dda0
void UGrabbableComponentCache::ReturnToPool(UGrabbableComponent* Grabbable)
{
	AGrabbableActor* GrabbableActor = Cast<AGrabbableActor>(Grabbable->GetOwner()); // +0x98
	GrabbableActor->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform); // 0x1434ee4e0, 0x149653b10
	GrabPool.Add(GrabbableActor); // +0x30
}

// 0x14557cee0
UGrabbableComponent* UGrabbableComponentCache::PopFromPool()
{
	if (GrabPool.Num() == 0) // +0x38
	{
		return nullptr;
	}
	AGrabbableActor* GrabbableActor = GrabPool.Pop(); // 0x140fc5bc0 (shrink)
	UGrabbableComponent* Grabbable = GrabbableActor->grabbableComp; // +0x2A0
	if (Grabbable != nullptr)
	{
		Grabbable->bIsClimbable = false; // +0x271
	}
	return Grabbable;
}
