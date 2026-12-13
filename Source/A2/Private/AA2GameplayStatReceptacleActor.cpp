// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14531c700): cited-game function CHANGED since CL 22284 (0x1452e2110); re-reconstruct from the 31419 binary
// NOTE: done: ctor, BeginPlay, Tick (all of it). mc helper #2, offline capstone.
// NOTE: InternalConstructor 0x14531c460 -> ctor 0x1454e38f0 (FObjectInitializer forwarded). Primary vtable 0x148541ac8 (227 slots)
// NOTE: vs AActor 0x147cc0cc8 differs only in slot 0 (compiler dtor 0x14531c700), 114 BeginPlay = 0x14302f0a0 and 158 Tick = 0x143039f30
// NOTE: (shared ICF bodies that only tail-jump to AActor::BeginPlay / AActor::Tick, i.e. Super-only). No interfaces, no UFUNCTIONs.
// NOTE: Ctor callees: FObjectInitializer::SetDefaultSubobjectClass = AssertIfSubobjectSetupIsNotAllowed 0x141388c00 +
// NOTE: SubobjectOverrides.Add 0x141387550; FName(WIDE) 0x141149e70; UA2GlyphMeshComponent::StaticClass 0x1446fe960;
// NOTE: CreateDefaultSubobject 0x1412e33d0; vslot 181 SetMobility; SetupAttachment 0x1437e2330;
// NOTE: UPrimitiveComponent::SetGenerateOverlapEvents 0x143796f90 (bit 0x8 at +0x25A, then vslot 306); LDMaxDrawDistance (+0x24C) = 2000.f.
// NOTE: Not placed in any cooked map or BP found (grep of Extracted), so there are no CDO deltas to compare.
#include "AA2GameplayStatReceptacleActor.h"
#include "UA2GlyphMeshComponent.h"

// 0x1454e38f0
AA2GameplayStatReceptacleActor::AA2GameplayStatReceptacleActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UA2GlyphMeshComponent>(TEXT("StaticMesh")))
{
	StaticMeshComponent = CreateDefaultSubobject<UA2GlyphMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComponent->SetMobility(EComponentMobility::Static); // vslot 181, edx = 0
	StaticMeshComponent->SetupAttachment(RootComponent);           // 0x1437e2330
	StaticMeshComponent->SetGenerateOverlapEvents(false);          // 0x143796f90
	StaticMeshComponent->LDMaxDrawDistance = 2000.f;               // +0x24C = 0x44FA0000
}

// slot 114, 0x14302f0a0
void AA2GameplayStatReceptacleActor::BeginPlay()
{
	Super::BeginPlay();
}

// slot 158, 0x143039f30
void AA2GameplayStatReceptacleActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(AA2GameplayStatReceptacleActor, StaticMeshComponent) == 0x2A0, "AA2GameplayStatReceptacleActor::StaticMeshComponent +0x2A0");
static_assert(sizeof(AA2GameplayStatReceptacleActor) == 0x2A8, "AA2GameplayStatReceptacleActor size 0x2A8");
#endif
