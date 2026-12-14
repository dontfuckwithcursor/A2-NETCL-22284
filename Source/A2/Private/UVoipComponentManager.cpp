#include "UVoipComponentManager.h"
#include "UVoipInputComponent.h"

// 0x145420dc0
void UVoipComponentManager::SetParticipantBubbleVolume(const FString& ParticipantId, float Volume)
{
	// TODO(ida31419 stub): the +0x2E8 ring (16 TMap<FString, float> slots, write index +0x2F8, dirty flag +0x2FC) and its consumer are
	// not modelled; this needs the VOIP manager ctor 0x1453e42f0 layout first. CODE_DEVIATIONS D-31419-STUBS.
}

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

	// impl 0x145416990
	for (UVoipInputComponent* Component : VoipComponents) // +0x318
	{
		if (Component != nullptr)
		{
			Component->SetRTPCValue(RTPC, Value, 0, FString()); // 0x1452af420
		}
	}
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

	// impl 0x145417230 (UAxSoundComponent::SetSwitch inlined)
	for (UVoipInputComponent* Component : VoipComponents)
	{
		if (Component != nullptr)
		{
			Component->SetSwitch(const_cast<UAkSwitchValue*>(SwitchValue), FString(), FString()); // UAxSoundComponent::SetSwitch, inlined
		}
	}
}

