// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1453793b8): cited-game function CHANGED since CL 22284 (0x1453745e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454a8580): cited-game function CHANGED since CL 22284 (0x14540df90); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454c91d0): cited-game function CHANGED since CL 22284 (0x145434d70); re-reconstruct from the 31419 binary
// NOTE: UA2LODChild is a UInterface; the native IA2LODChild has one virtual (slot 2, OnLODUpdated) and two data members (+0x8 / +0xC),
// NOTE:   added by mc helper #23 from RegisterChild 0x14557ab50 and the implementers' slot-2 bodies.
#include "UA2LODChild.h"

// IA2LODChild vtable slot 2, shipping 0x145328280 (default body; float store then bool store).
void IA2LODChild::OnLODUpdated(float Distance, bool bInView)
{
	LODDistance = Distance;
	bLODInView = bInView;
}
