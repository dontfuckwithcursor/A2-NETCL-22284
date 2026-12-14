#include "UA2MassEnergyStorageComponent.h"
#include "Net/UnrealNetwork.h"
#include "Components/TextRenderComponent.h"

void UA2MassEnergyStorageComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UA2MassEnergyStorageComponent, Energy);
}

// native thunk 0x142f34500
int32 UA2MassEnergyStorageComponent::GetEnergy()
{
	return Energy; // +0xAC (read inline by the thunk)
}

// native thunk 0x142f34520
int32 UA2MassEnergyStorageComponent::GetMaxEnergy()
{
	return MaxEnergy; // +0xA8 (read inline by the thunk)
}

// native thunk 0x145494130
FText UA2MassEnergyStorageComponent::GetText()
{
	return FText::FromString(FString::Printf(TEXT("%d%%"), Energy * 100 / MaxEnergy)); // unsigned divide, inline in the thunk
}

// native thunk 0x145494340
void UA2MassEnergyStorageComponent::OnRep_Energy()
{
	if (TextRender != nullptr) // inline in the thunk
	{
		TextRender->SetText(FText::FromString(FString::Printf(TEXT("%d%%"), Energy * 100 / MaxEnergy))); // 0x14381d5f0
	}
}

// native thunk 0x145494470
void UA2MassEnergyStorageComponent::SetEnergy(int32 energyOverride)
{
	Energy = energyOverride; // inline in the thunk; no push-model dirty mark
}

