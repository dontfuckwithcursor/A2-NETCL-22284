// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 7 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=offsets).
// NOTE: Done: ctor 0x14555d100. No other overrides (BeginPlay slot 114 is the inherited AActor::BeginPlay).
// NOTE: Left: the collision profile FName global qword_149A00658 and the grabbable subobject FName qword_149C5CEF0 are
// NOTE:   runtime-initialised (BSS); the raw bit set at AActor byte +0x60 (|= 8) is unidentified.
// NOTE: Findings: sub_1437A72B0 = UPrimitiveComponent::SetGenerateOverlapEvents; sub_143727FB0 = UActorComponent::SetIsReplicated;
// NOTE:   sub_14351E480 = AActor setter for byte +0x60 bit4 with push-model dirty (likely SetReplicatingMovement).
#include "AAxTransitHandle.h"
#include "Components/BoxComponent.h"
#include "Engine/CollisionProfile.h"
#include "UGrabbableComponent.h"

// ctor 0x14555d100 (default ctor; the binary ctor takes no FObjectInitializer)
AAxTransitHandle::AAxTransitHandle()
{
	PrimaryActorTick.bCanEverTick = true;

	CollisionComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("k_transitHandleRootComponentName"));
	SetRootComponent(CollisionComponent);
	CollisionComponent->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	CollisionComponent->SetGenerateOverlapEvents(true);
	CollisionComponent->SetCollisionProfileName(FName(TEXT("BlockAllDynamic")), true); // NAME_BlockAllDynamic 0x149b1ac88, vtable +0x738
	CollisionComponent->SetIsReplicated(true);

	GrabbableComponent = CreateDefaultSubobject<UGrabbableComponent>(TEXT("TransitHandleGrabbableComponent")); // NAME_TransitHandleGrabbableComponent 0x149d7c8d0
	GrabbableComponent->SetupAttachment(RootComponent);
	GrabbableComponent->SetIsReplicated(true);
	GrabbableComponent->bIsClimbable = true; // +0x261

	bReplicates = true;
	SetReplicatingMovement(true); // 0x145642e80
	bAlwaysRelevant = true;       // AActor byte +0x60 |= 8 (bit 3 of the 5.4 replication bitfield)
}
