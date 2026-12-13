// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x144ac4f80): owned function CHANGED since CL 22284 (0x1451d01a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144ac9350): owned function CHANGED since CL 22284 (0x1451d44a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144acff30): owned function CHANGED since CL 22284 (0x1451da180); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Real vtable 0x1482397a8 overrides the dtor, BeginPlay, EndPlay and PostInitializeComponents. PostInitializeComponents (0x144ad4910) is a bare Super tail-call, so it is omitted.
// NOTE: BeginPlay/EndPlay register/unregister the window with a per-world native visibility manager (0x1451dba90[22284]: static TMap<UWorld*, Manager*> lookup); the manager type is not in the project.
// NOTE: CAVEAT: vtables.json/decomp/virtuals show the AActor/USceneComponent parent ctor; the real vtable was diffed with vtdiff.py from the InternalConstructor.
#include "AA2VisibilityRoomWindow.h"

// 0x144ac9350
void AA2VisibilityRoomWindow::BeginPlay()
{
	Super::BeginPlay();
	// TODO(ida 0x1451d44cd[22284]): if global qword 0x1497c4710 is set: allocate a window id from the manager free list (+0x328) or counter (+0x2DC),
	//   add it to the manager map at +0x280 (0x14137ebc0), append an entry {0,0,3} to the array at manager+0x310, call 0x1451d5880[22284](id, this) and 0x14370f870(manager).
	// TODO(ida 0x1451d45ab[22284]): verbosity-gated log (>= Log) using RoomB (+0x2A8). The format string is not decoded yet (pedis logrec).
}

// 0x144acff30
void AA2VisibilityRoomWindow::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// TODO(ida 0x1451e1f30[22284]): Manager(GetWorld())->UnregisterWindow(this); Manager = 0x1451dba90[22284](GetWorld()).
	Super::EndPlay(EndPlayReason);
}
