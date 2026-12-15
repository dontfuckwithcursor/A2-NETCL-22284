#include "AA2FreezeVolume.h"

// ctor 0x14542a510 (Super = APainCausingVolume 0x143b9c640)
AA2FreezeVolume::AA2FreezeVolume()
{
	bEntryPain = false;   // +0x2FC &= ~1
	PainInterval = 0.2f;  // +0x2F8 = 0x3E4CCCCD
	DamagePerSec = 10.f;  // +0x2EC = 0x41200000
}

