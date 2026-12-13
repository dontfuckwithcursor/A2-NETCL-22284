#include "UA2MassEnergyStorageComponent.h"
#include "Net/UnrealNetwork.h"

void UA2MassEnergyStorageComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UA2MassEnergyStorageComponent, Energy);
}

// native thunk 0x142f34500
int32 UA2MassEnergyStorageComponent::GetEnergy()
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x142f34520
int32 UA2MassEnergyStorageComponent::GetMaxEnergy()
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x145494130
FText UA2MassEnergyStorageComponent::GetText()
{
	// TODO: reconstruct from IDA
	return FText();
}

// native thunk 0x145494340
void UA2MassEnergyStorageComponent::OnRep_Energy()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145494470
void UA2MassEnergyStorageComponent::SetEnergy(int32 energyOverride)
{
	// TODO: reconstruct from IDA
}

