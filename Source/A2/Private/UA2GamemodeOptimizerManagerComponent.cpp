#include "UA2GamemodeOptimizerManagerComponent.h"

// native thunk 0x145319ad0
void UA2GamemodeOptimizerManagerComponent::HideObjectsOutsideOfSlot(AModuleSlot* Slot)
{

	// impl 0x145441cf0: the work happens over the following ticks
	ActiveSlot = Slot; // +0xC8
	bPendingHide = true;  // +0xD1 (one 16-bit store with +0xD2)
	bPendingShow = false; // +0xD2
	SetComponentTickEnabled(true); // vtable +0x3D8
}

// native thunk 0x14531ab80
void UA2GamemodeOptimizerManagerComponent::ShowAllObjects()
{
	// TODO: reconstruct from IDA
}

