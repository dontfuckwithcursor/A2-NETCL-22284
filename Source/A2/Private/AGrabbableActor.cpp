// @reconstructed (no own code: verified ctor 0x14555d730, vtable 0x147a486b0)
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 11 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=offsets).
// NOTE: done: ctor. Verified (mc helper #2, offline capstone): InternalConstructor 0x145378eb0 -> ctor 0x14555d730 (rdx not
// NOTE: forwarded = default ctor). Primary vtable 0x147a486b0 (227 slots) equals AActor's 0x147cc0cc8 except slot 0, the
// NOTE: compiler dtor 0x142f63b10 (vtable store + AActor::~AActor 0x1434e3090 only). No interfaces, no UFUNCTIONs, no statics.
// NOTE: The ctor references only engine code: FName(ANSI) 0x141149d20, UGrabbableComponent::StaticClass 0x145378200,
// NOTE: CreateDefaultSubobject 0x1412e33d0, AActor::SetRootComponent 0x143510cc0.
// NOTE: Cooked data: no cooked asset references AGrabbableActor (only spawned at runtime by UGrabbableComponentCache), so no CDO deltas to check.
// NOTE: FINDING: reflection marks grabbableComp as a raw pointer (no CPF_TObjectPtr); the ctor stores it without a GC barrier. The
// NOTE: generated header declares TObjectPtr (UPROPERTY left untouched per rule 2; Theo/generator decision).
#include "AGrabbableActor.h"
#include "UGrabbableComponent.h"

// 0x14555d730
AGrabbableActor::AGrabbableActor()
{
	PrimaryActorTick.bCanEverTick = false; // and byte [this+0x3A], 0xFD

	grabbableComp = CreateDefaultSubobject<UGrabbableComponent>("Grabbable Component"); // ANSI literal: FName ctor 0x141149d20
	SetRootComponent(grabbableComp); // 0x143510cc0
}

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(AGrabbableActor, grabbableComp) == 0x2A0, "AGrabbableActor::grabbableComp +0x2A0");
static_assert(STRUCT_OFFSET(AGrabbableActor, bUnknown2A0) == 0x2A8, "AGrabbableActor::bUnknown2A0 +0x2A8");
static_assert(sizeof(AGrabbableActor) == 0x2B0, "AGrabbableActor size 0x2B0");
#endif
