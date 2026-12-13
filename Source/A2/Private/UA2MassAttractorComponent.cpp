#include "UA2MassAttractorComponent.h"

// native thunk 0x145493d20
void UA2MassAttractorComponent::ApplyEffect()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145494230
bool UA2MassAttractorComponent::IsTriggered() const
{
	return bTriggered; // +0x1D0 (read inline by the thunk)
}

// native thunk 0x1454943d0
void UA2MassAttractorComponent::ReleaseEnergy(uint8 Amount)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14480d3d0
void UA2MassAttractorComponent::SetMode(EEffectMode NewMode)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1454946b0
void UA2MassAttractorComponent::Trigger(bool bEnabled)
{
	// TODO: reconstruct from IDA
}

