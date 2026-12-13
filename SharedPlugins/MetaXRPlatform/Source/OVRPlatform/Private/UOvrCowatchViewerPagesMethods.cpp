#include "UOvrCowatchViewerPagesMethods.h"

// native thunk 0x14491f380
FOvrCowatchViewer UOvrCowatchViewerPagesMethods::CowatchViewerPages_GetElement(const FOvrCowatchViewerPages& Model, int64 Index)
{
	// TODO: reconstruct from IDA
	return FOvrCowatchViewer();
}

// native thunk 0x14491f4f0
FString UOvrCowatchViewerPagesMethods::CowatchViewerPages_GetNextUrl(const FOvrCowatchViewerPages& Model)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x14491f600
int64 UOvrCowatchViewerPagesMethods::CowatchViewerPages_GetSize(const FOvrCowatchViewerPages& Model)
{
	// TODO: reconstruct from IDA
	return int64();
}

// native thunk 0x14491f6d0
bool UOvrCowatchViewerPagesMethods::CowatchViewerPages_HasNextPage(const FOvrCowatchViewerPages& Model)
{
	// TODO: reconstruct from IDA
	return bool();
}


#include "UObject/LinkerLoad.h"
void UOvrCowatchViewerPagesMethods::Serialize(FArchive& Ar)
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
