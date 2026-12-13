// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145317ef0): cited-game function CHANGED since CL 22284 (0x1452e1ea0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x14548b2d0); re-reconstruct from the 31419 binary
// NOTE: mc helper #33 (K group). Done: ctor, BeginPlay, Tick; layout asserted. No UFUNCTIONs.
// NOTE:   ictor 0x145317b10 -> ctor 0x14555c150, which calls AActor() 0x1434e0cc0 (default ctor, no initializer), so the
// NOTE:   source declared the default ctor. vtable 0x148535e58 (227 slots) differs from AActor 0x147cc0cc8 only in slot 0
// NOTE:   (dtor 0x145317ef0), 114 BeginPlay 0x1455633f0 and 158 Tick 0x143039f30 (a 5-byte `jmp AActor::Tick 0x143511db0`,
// NOTE:   i.e. an override whose body is only Super::Tick). overrides.json lists wrong EAs for this class (0x14548b2d0[22284],
// NOTE:   0x1430675e0[22284]: mid-function addresses); verified against the binary vtable instead.
// NOTE:   +0x298 (4 bytes, zeroed in the ctor) is read by no code in this class; its type is not observable (int32 here).
// NOTE:   0x1437dd010 = USceneComponent::SetHiddenInGame(bool, EVisibilityPropagation); r8b = 2 = Propagate, i.e. the
// NOTE:   inline SetHiddenInGame(true, /*bPropagateToChildren*/ true).
#include "AA2DisplayFrequencyWarning.h"

#include "UAxTextRenderComponent.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(AActor) == 0x2A0, "AActor shipping size 0x2A0");
static_assert(STRUCT_OFFSET(AA2DisplayFrequencyWarning, Unknown298) == 0x2A0, "shipping +0x2A0");
static_assert(STRUCT_OFFSET(AA2DisplayFrequencyWarning, WarningText) == 0x2A8, "shipping +0x2A8");
static_assert(sizeof(AA2DisplayFrequencyWarning) == 0x2B0, "AA2DisplayFrequencyWarning shipping size 0x2B0");
#endif

// 0x14555c150
AA2DisplayFrequencyWarning::AA2DisplayFrequencyWarning()
{
	PrimaryActorTick.bCanEverTick = true;

	WarningText = CreateDefaultSubobject<UAxTextRenderComponent>(TEXT("WarningText"));
	SetRootComponent(WarningText);
}

// 0x1455633f0
void AA2DisplayFrequencyWarning::BeginPlay()
{
	Super::BeginPlay();
	WarningText->SetHiddenInGame(true, true);
}

// 0x143039f30
void AA2DisplayFrequencyWarning::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}
