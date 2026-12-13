// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145383320): cited-game function CHANGED since CL 22284 (0x14532b190); re-reconstruct from the 31419 binary
// NOTE: Complete: the only own code is the default ctor 0x145465870 (AActor ctor + tick bits). Shipping creates NO default
// NOTE:   subobject: Selector is assigned by the Blueprint subclass. Dtor 0x145383320 is compiler-generated.
#include "ALevelEditorSlotSelector.h"

// shipping 0x145465870: AActor::AActor(); byte +0x3A |= 6 (PrimaryActorTick.bCanEverTick | bStartWithTickEnabled)
ALevelEditorSlotSelector::ALevelEditorSlotSelector()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
}

// slot 115, 0x145476fc0: the base EndPlay (AActor 0x1434f09d0), then the selector component reference is dropped.
void ALevelEditorSlotSelector::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	Selector = nullptr; // +0x298
}
