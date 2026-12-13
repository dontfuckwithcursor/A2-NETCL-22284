#include "UOvrDestinationPagesMethods.h"

// native thunk 0x14491f7a0
FOvrDestination UOvrDestinationPagesMethods::DestinationPages_GetElement(const FOvrDestinationPages& Model, int64 Index)
{
	// TODO: reconstruct from IDA
	return FOvrDestination();
}

// native thunk 0x14491f920
FString UOvrDestinationPagesMethods::DestinationPages_GetNextUrl(const FOvrDestinationPages& Model)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x14491fa30
int64 UOvrDestinationPagesMethods::DestinationPages_GetSize(const FOvrDestinationPages& Model)
{
	// TODO: reconstruct from IDA
	return int64();
}

// native thunk 0x14491fb00
bool UOvrDestinationPagesMethods::DestinationPages_HasNextPage(const FOvrDestinationPages& Model)
{
	// TODO: reconstruct from IDA
	return bool();
}


#include "UObject/LinkerLoad.h"
void UOvrDestinationPagesMethods::Serialize(FArchive& Ar)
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
