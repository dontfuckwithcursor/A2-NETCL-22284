#include "UMetaXRHapticsFunctionLibrary.h"

// native thunk 0x144ae9b30
UMetaXRHapticsPlayerComponent* UMetaXRHapticsFunctionLibrary::SpawnHapticsPlayerComponent(AActor* ActorToAttachTo, UMetaXRHapticClip* HapticClip, const EMetaXRHapticController Controller, const int32 Priority, const float Amplitude, const float FrequencyShift, const bool bIsLooping)
{
	// TODO: reconstruct from IDA
	return nullptr;
}


#include "UObject/LinkerLoad.h"
void UMetaXRHapticsFunctionLibrary::Serialize(FArchive& Ar)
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
