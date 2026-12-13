// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145317e90): cited-game function CHANGED since CL 22284 (0x1452e1e40); re-reconstruct from the 31419 binary
// NOTE: done: ctor, BeginPlay, Tick (all of it). mc helper #2, offline capstone.
// NOTE: InternalConstructor 0x14536fba0 -> ctor 0x14555d700 (default ctor). Primary vtable 0x148535740 (227 slots) vs AActor
// NOTE: 0x147cc0cc8 differs only in slot 0 (compiler dtor 0x145317e90), 114 BeginPlay = 0x14302f0a0 and 158 Tick = 0x143039f30.
// NOTE: Both are shared ICF bodies that only tail-jump to AActor::BeginPlay 0x1434e8890 / AActor::Tick 0x143511db0 (Super-only).
// NOTE: No interfaces, no UFUNCTIONs. Cooked: BP_ArenaWall derives from Forcefield (no native subobjects to match).
// NOTE: FINDING: GameStateManager is a raw pointer in shipping (no CPF_TObjectPtr, never zeroed by the ctor); the UPROPERTY is left as generated.
#include "AForcefield.h"

// 0x14555d700
AForcefield::AForcefield()
{
	PrimaryActorTick.bCanEverTick = true; // or byte [this+0x3A], 2
	// testEnable = false (+0x2A0) comes from the member initializer.
}

// slot 114, 0x14302f0a0
void AForcefield::BeginPlay()
{
	Super::BeginPlay();
}

// slot 158, 0x143039f30
void AForcefield::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(AForcefield, GameStateManager) == 0x2A0, "AForcefield::GameStateManager +0x2A0");
static_assert(STRUCT_OFFSET(AForcefield, testEnable) == 0x2A8, "AForcefield::testEnable +0x2A8");
static_assert(sizeof(AForcefield) == 0x2B0, "AForcefield size 0x2B0");
#endif
