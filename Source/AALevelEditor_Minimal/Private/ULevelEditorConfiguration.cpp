// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145305f80): owned function CHANGED since CL 22284 (0x1452d5750); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: mc helper #33 verify sweep. InternalConstructor 0x145305f80 (registered by StaticClass 0x145305ea0) = UObject ctor
// NOTE:   0x1413858c0 with the incoming FObjectInitializer forwarded, vftable store, then zero-init of the 5 TSubclassOf
// NOTE:   members +0x28..+0x48 (default member init; no non-null defaults). That is the UHT-generated
// NOTE:   Cls(const FObjectInitializer&) : Super(ObjectInitializer) {}. vtable 0x1479c8f78 (87 slots) equals the plain
// NOTE:   UObject vtable 0x14744bdf0 except slot 0 (implicit dtor 0x142da74a0 = UObject dtor + delete). 0 UFUNCTIONs,
// NOTE:   size 0x50 = last UPROPERTY end, so no hidden members. Only code ref to the class: Z_Construct thunk 0x1452d5790[22284].
#include "ULevelEditorConfiguration.h"
