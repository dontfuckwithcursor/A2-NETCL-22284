// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x144ac4f20): owned function CHANGED since CL 22284 (0x1451d0150); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1451d4470); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1451da140); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Real vtable 0x1485b2ea8 overrides only the dtor, BeginPlay and EndPlay. Both register/unregister with a per-world native visibility manager (0x1451dba90[22284]: static TMap<UWorld*, Manager*> lookup); the manager type is not in the project.
// NOTE: CAVEAT: vtables.json/decomp/virtuals show the AActor/USceneComponent parent ctor; the real vtable was diffed with vtdiff.py from the InternalConstructor.
#include "AA2VisibilityRoomVolume.h"

// 0x1451d4470[22284]
void AA2VisibilityRoomVolume::BeginPlay()
{
	Super::BeginPlay();
	// TODO(ida 0x1451dfa30[22284]): Manager(GetWorld())->RegisterRoomVolume(this); Manager = 0x1451dba90[22284](GetWorld()).
}

// 0x1451da140[22284]
void AA2VisibilityRoomVolume::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// TODO(ida 0x1451e1910[22284]): Manager(GetWorld())->UnregisterRoomVolume(this); Manager = 0x1451dba90[22284](GetWorld()).
	Super::EndPlay(EndPlayReason);
}
