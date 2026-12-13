#include "UMetaXRHapticsPlayerComponent.h"

// native thunk 0x144ae8f40
float UMetaXRHapticsPlayerComponent::GetAmplitude() const
{
	// TODO: reconstruct from IDA
	return float();
}

// native thunk 0x144ae8ff0
float UMetaXRHapticsPlayerComponent::GetClipDuration() const
{
	// TODO: reconstruct from IDA
	return float();
}

// native thunk 0x144ae9060
EMetaXRHapticController UMetaXRHapticsPlayerComponent::GetController() const
{
	// TODO: reconstruct from IDA
	return EMetaXRHapticController();
}

// native thunk 0x144ae9080
float UMetaXRHapticsPlayerComponent::GetFrequencyShift() const
{
	// TODO: reconstruct from IDA
	return float();
}

// native thunk 0x1433d5e70
UMetaXRHapticClip* UMetaXRHapticsPlayerComponent::GetHapticClip() const
{
	// TODO: reconstruct from IDA
	return nullptr;
}

// native thunk 0x144ae9130
bool UMetaXRHapticsPlayerComponent::GetLooping() const
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x144ae91d0
int32 UMetaXRHapticsPlayerComponent::GetPriority() const
{
	// TODO: reconstruct from IDA
	return int32();
}

// native thunk 0x144ae9270
void UMetaXRHapticsPlayerComponent::Play()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ae92c0
void UMetaXRHapticsPlayerComponent::PlayOnController(const EMetaXRHapticController InController)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ae9360
void UMetaXRHapticsPlayerComponent::PlayWithInputs(const EMetaXRHapticController InController, const int32 InPriority, const float InAmplitude, const float InFrequencyShift, const bool bInIsLooping)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ae9610
void UMetaXRHapticsPlayerComponent::SetAmplitude(const float InAmplitude)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ae96d0
void UMetaXRHapticsPlayerComponent::SetController(const EMetaXRHapticController& InController)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ae9770
void UMetaXRHapticsPlayerComponent::SetFrequencyShift(const float InFrequencyShift)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ae9830
void UMetaXRHapticsPlayerComponent::SetHapticClip(UMetaXRHapticClip* InHapticClip)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ae99c0
void UMetaXRHapticsPlayerComponent::SetLooping(const bool bInIsLooping)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ae9a80
void UMetaXRHapticsPlayerComponent::SetPriority(const int32 InPriority)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144ae9e00
void UMetaXRHapticsPlayerComponent::Stop()
{
	// TODO: reconstruct from IDA
}


#include "UObject/LinkerLoad.h"
void UMetaXRHapticsPlayerComponent::Serialize(FArchive& Ar)
{
	Super::Serialize(Ar);
	FLinkerLoad* Linker = GetLinker();
	if (Ar.IsLoading() && Linker && Ar.GetLinker() == static_cast<FLinker*>(Linker) && Linker->ExportMap.IsValidIndex(GetLinkerIndex()))
	{
		const FObjectExport& Export = Linker->ExportMap[GetLinkerIndex()];
		const int64 End = Export.SerialOffset + Export.SerialSize;
		if (Ar.Tell() < End)
		{
			Ar.Seek(End);
		}
	}
}
