#include "UOvrPlatformUtilsLibrary.h"

// native thunk 0x14493d2a0
FOvrId UOvrPlatformUtilsLibrary::Conv_Int64ToOvrId(int64 Id)
{
	// TODO: reconstruct from IDA
	return FOvrId();
}

// native thunk 0x14493d330
FString UOvrPlatformUtilsLibrary::Conv_OvrIdToString(const FOvrId& Id)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x14493d400
bool UOvrPlatformUtilsLibrary::EqualEqual_OvrIdOvrId(const FOvrId& A, const FOvrId& B)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x14493d4f0
FString UOvrPlatformUtilsLibrary::MakeRandomSessionId(const FString& Prefix)
{
	// TODO: reconstruct from IDA
	return FString();
}


#include "UObject/LinkerLoad.h"
void UOvrPlatformUtilsLibrary::Serialize(FArchive& Ar)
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
