// @reconstructed (no own code: verified ctor 0x145464e80, vtable 0x1479cad20)
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 11 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=offsets).
// NOTE: done: ctor. Verified (mc helper #2, offline capstone): InternalConstructor 0x14534a9e0 -> ctor 0x145464e80 with the
// NOTE: initializer forwarded (rdx) = FObjectInitializer ctor; AActor's two ctors are folded at 0x1434e0cc0. Primary vtable
// NOTE: 0x1479cad20 (227 slots) equals AActor's 0x147cc0cc8 except slot 0, the compiler dtor 0x142da7270 (vtable store +
// NOTE: AActor::~AActor 0x1434e3090 only). No interfaces, no UFUNCTIONs, no statics, no tick settings.
// NOTE: The ctor references only engine code: FName(WIDE) 0x141149e70, UAxTextRenderComponent::StaticClass 0x145349460,
// NOTE: CreateDefaultSubobject 0x1412e33d0, TObjectPtr GC barrier 0x14126de80 (x2: TextRender, RootComponent).
// NOTE: RootComponent is written directly (store to +0x1A8), not through SetRootComponent.
// NOTE: Cooked data: instances in LD_PKR_Onboarding, PKR_Scraprun, PKR_FTUE_EntranceArea_Unbugged and Prime_SuperStructure use the
// NOTE: archetype Default__AxTextRenderActor with the subobject name "NewTextRenderComponent" (matches the ctor). No cooked BP subclass.
#include "AAxTextRenderActor.h"
#include "UAxTextRenderComponent.h"

// 0x145464e80
AAxTextRenderActor::AAxTextRenderActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	TextRender = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("NewTextRenderComponent"));
	RootComponent = TextRender;
}

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(AAxTextRenderActor, TextRender) == 0x2A0, "AAxTextRenderActor::TextRender +0x2A0");
static_assert(sizeof(AAxTextRenderActor) == 0x2A8, "AAxTextRenderActor size 0x2A8");
#endif
