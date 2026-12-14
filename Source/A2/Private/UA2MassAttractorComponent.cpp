#include "UA2MassAttractorComponent.h"

// native thunk 0x145493d20
// TODO(ida31419 stub): impl 0x14546b180. Owner's UA2MassEnergyStorageComponent (FindComponentByClass, vslot +0x6F0) gate (AVRPawn: a
// pawn-side energy reading 0x14556ca00 at +0x1948 compared with 0x1473e991c; otherwise storage +0xA8/+0xAC), then the A2 Mass
// subsystem (0x1454613a0) gets an effect built by 0x145476c60 (0x14546b340), and on a listen server (net mode 3) with bInstant a
// multicast on the subsystem's +0x50 actor (ProcessEvent 0x149d7bd78). The Mass effect structs are not reconstructed.
void UA2MassAttractorComponent::ApplyEffect()
{
}

// native thunk 0x145494230
bool UA2MassAttractorComponent::IsTriggered() const
{
	return bTriggered; // +0x1D0 (read inline by the thunk)
}

// native thunk 0x1454943d0
// TODO(ida31419 stub): impl 0x1454828b0. Takes Amount from the owner's UA2MassEnergyStorageComponent (+0xAC, push-model dirty rep
// index 2) when it holds enough, then spawns Mass entities around the owner through the A2 Mass subsystem (0x1454613a0); the spawn
// part is not reconstructed.
void UA2MassAttractorComponent::ReleaseEnergy(uint8 Amount)
{
}

// native thunk 0x14480d3d0
// inline in the thunk
void UA2MassAttractorComponent::SetMode(EEffectMode NewMode)
{
	EffectMode = NewMode; // +0xA8
}

// native thunk 0x1454946b0
// inline in the thunk (bool read as an int)
void UA2MassAttractorComponent::Trigger(bool bEnabled)
{
	bTriggered = bEnabled; // +0x1D0
	if (bEnabled && (uint8)EffectMode != 0)
	{
		ApplyEffect(); // 0x14546b180
	}
}

