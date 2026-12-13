// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x144748520): owned function CHANGED since CL 22284 (0x1446c0080); re-reconstruct from the 31419 binary
// NOTE: done: GetGamePosition (inlined in thunk). No ctor/virtual dump for this class.
#include "UA2Object.h"

// native thunk 0x144723ed0
FVector UA2Object::GetGamePosition()
{
	return GetComponentLocation();
}

// ctor 0x144748520 (shipping; ULuauBehavior() 0x144748860 first)
UA2Object::UA2Object()
{
	ComponentName = FString("A2Object"); // +0x360 (ULuauBehavior base defaults are the inlined base ctor)
}
