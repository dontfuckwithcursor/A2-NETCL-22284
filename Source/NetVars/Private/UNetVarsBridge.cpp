// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1454d9e91); re-reconstruct from the 31419 binary
// NOTE: mc helper #33 verify sweep. Done: ctor. The class has no other own code.
// NOTE:   ictor 0x1446bb650 ignores the incoming initializer and calls FObjectInitializer::Get() 0x14138ea00 for the
// NOTE:   UActorComponent ctor 0x1436f29d0, so the source declared the default ctor UNetVarsBridge(). Its body clears
// NOTE:   +0x42 bit 1 = PrimaryComponentTick.bCanEverTick (FTickFunction at +0x38, bitfield byte +0xA, bit 0 is
// NOTE:   bTickEvenWhenPaused). vtables: primary 0x1480e04d0 (149 slots) and IInterface_AssetUserData 0x1480e0978 both equal
// NOTE:   UActorComponent's (0x147d43300 / 0x147d437a8) except slot 0 (dtors 0x1446cbbd0 / thunk 0x1446cabb0).
// NOTE:   0 UFUNCTIONs, 0 properties, size 0xA8 = UActorComponent, no hidden members. StaticClass 0x1446b5150 call sites
// NOTE:   0x1452d7105[22284] (ALevelEditorPawn ctor) and 0x1454d9e91[22284] (AVRPawn ctor) are their CreateDefaultSubobject("Net Var Bridge").
#include "UNetVarsBridge.h"

UNetVarsBridge::UNetVarsBridge()
{
	PrimaryComponentTick.bCanEverTick = false;
}
