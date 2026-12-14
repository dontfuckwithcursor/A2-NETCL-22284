// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1453e47d0): owned function CHANGED since CL 22284 (0x145360d40); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453644d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x14536ef50); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x14536ffe0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145376310); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Overrides from the vtable: BeginPlay (118), EndPlay (119), FillSamplesBuffer (200), GetChannelConfig (201). Slot 198 is the
// NOTE: parent's (0x1452a9ef0). The sample ring buffer is only consumed here.
// TODO(vivox): the producer that pushes decoded voice samples into VoipSamples and sets bVoipActive is the Vivox integration.
#include "UVoipInputComponent.h"
#include "A2Log.h"

// slot 118, 0x1453644d0[22284]: the base BeginPlay (0x145299840), then PostAssociatedAudioInputEvent (vtable slot 199).
void UVoipInputComponent::BeginPlay()
{
	Super::BeginPlay();
	PostAssociatedAudioInputEvent();
}
// slot 119, 0x14536ef50[22284]: the active flag is cleared (interlocked), then the base EndPlay (0x1437c2a30).
void UVoipInputComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	bVoipActive.Set(0);
	Super::EndPlay(EndPlayReason);
}
// ctor 0x1453e47d0 (shipping; UAkAudioInputComponent() first)
UVoipInputComponent::UVoipInputComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bVoipActive.Set(1); // +0x2F8 = 1
	// Ring buffer sized twice by an inlined helper (capacity = N, counters reset, Num = 0, then N zeroed samples):
	// first N = 1, then N = 16385.
	VoipSamplesCapacity = 16385; // +0x310
	VoipReadCounter.Reset();     // +0x314
	VoipWriteCounter.Reset();    // +0x318
	VoipSamples.Reset();
	VoipSamples.AddZeroed(VoipSamplesCapacity);
}
// native thunk 0x1453ac4b0
int32 UVoipInputComponent::PostAssociatedAudioInputEvent()
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x1453afb20
void UVoipInputComponent::StopAssociatedAudioInputEvent()
{

	// impl 0x14541b700
	PostAkEvent(StopVoipEvent, 0, nullptr, nullptr); // +0x2F0, vtable +0x600
	UE_LOG(LogA2VOIPSubsystem, Log, TEXT("Voip Audio Input Event Stopped: %s"), *StopVoipEvent->GetName()); // record 0x148656888 (:67)
	bAudioInputEventPlaying = false; // +0x2FC
}



#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// slot 200, 0x1453f8f50: frames are filled sample by sample, channel by channel, from the ring buffer (0 once it runs dry). The return
// value keeps the Wwise audio input alive while the active flag is set.
bool UVoipInputComponent::FillSamplesBuffer(uint32 NumChannels, uint32 NumSamples, float** BufferToFill)
{
	for (uint32 Sample = 0; Sample < NumSamples; ++Sample)
	{
		for (uint32 Channel = 0; Channel < NumChannels; ++Channel)
		{
			const uint32 Read = (uint32)VoipReadCounter.GetValue();
			const uint32 Write = (uint32)VoipWriteCounter.GetValue();
			const uint32 Available = Write < Read ? VoipSamplesCapacity - Read + Write : Write - Read;
			if (Available != 0)
			{
				const float Value = VoipSamples.GetData()[VoipReadCounter.GetValue()];
				VoipReadCounter.Set((int32)(((uint32)VoipReadCounter.GetValue() + 1) % VoipSamplesCapacity));
				BufferToFill[Channel][Sample] = Value;
			}
			else
			{
				BufferToFill[Channel][Sample] = 0.f;
			}
		}
	}
	return bVoipActive.GetValue() != 0;
}
// slot 201, 0x14536ffe0[22284]: 48 kHz stereo (standard channel config, mask 3).
void UVoipInputComponent::GetChannelConfig(AkAudioFormat& AudioFormat)
{
	AudioFormat.uSampleRate = 48000;
	AudioFormat.channelConfig.SetStandard(AK_SPEAKER_SETUP_STEREO);
}
#endif // CL 22284 reference (stubbed)
