#include "UOvrMicrophoneMethods.h"

// native thunk 0x1449207b0
void UOvrMicrophoneMethods::Microphone_SetAcceptableRecordingDelayHint(FOvrMicrophone& Model, int64 DelayMs)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144920890
void UOvrMicrophoneMethods::Microphone_Start(FOvrMicrophone& Model)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x144920920
void UOvrMicrophoneMethods::Microphone_Stop(FOvrMicrophone& Model)
{
	// TODO: reconstruct from IDA
}


#include "UObject/LinkerLoad.h"
void UOvrMicrophoneMethods::Serialize(FArchive& Ar)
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
