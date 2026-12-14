#include "UVoipComponentManager.h"

// native thunk 0x1453a7670
void UVoipComponentManager::ClearVoipPawnAssociation_Blueprints(AVRPawn* Pawn)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453a8930
void UVoipComponentManager::CreateVoipPawnAssociation_Blueprints(AVRPawn* Pawn)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453a9d90
bool UVoipComponentManager::GetShouldMuteStationVoip() const
{

	// impl 0x1453fb1f0
	return FPlatformAtomics::InterlockedCompareExchange(const_cast<volatile int32*>(&ShouldMuteStationVoip), 0, 0) != 0; // +0x32C
}

// native thunk 0x1453aa8e0
void UVoipComponentManager::LocalPlayerEnteredGameMode(const FString& SlotID)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453aa980
void UVoipComponentManager::LocalPlayerLeftGameMode(const FString& SlotID)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453abff0
void UVoipComponentManager::OnWorldReady()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453af1f0
void UVoipComponentManager::SetRTPCForAllVoipComponents(const UAkRtpc* RTPC, float Value)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453af4f0
void UVoipComponentManager::SetShouldMuteStationVoip(bool bInShouldMuteStationVoip)
{

	// impl 0x145417110
	FPlatformAtomics::InterlockedExchange(&ShouldMuteStationVoip, bInShouldMuteStationVoip); // +0x32C
}

// native thunk 0x1453af580
void UVoipComponentManager::SetSwitchForAllVoipComponents(const UAkSwitchValue* SwitchValue)
{
	// TODO: reconstruct from IDA
}

