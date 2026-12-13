#include "UOvrUserCapabilityPagesMethods.h"

// native thunk 0x144921610
FOvrUserCapability UOvrUserCapabilityPagesMethods::UserCapabilityPages_GetElement(const FOvrUserCapabilityPages& Model, int64 Index)
{
	// TODO: reconstruct from IDA
	return FOvrUserCapability();
}

// native thunk 0x144921810
FString UOvrUserCapabilityPagesMethods::UserCapabilityPages_GetNextUrl(const FOvrUserCapabilityPages& Model)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x144921920
int64 UOvrUserCapabilityPagesMethods::UserCapabilityPages_GetSize(const FOvrUserCapabilityPages& Model)
{
	// TODO: reconstruct from IDA
	return int64();
}

// native thunk 0x1449219f0
bool UOvrUserCapabilityPagesMethods::UserCapabilityPages_HasNextPage(const FOvrUserCapabilityPages& Model)
{
	// TODO: reconstruct from IDA
	return bool();
}


#include "UObject/LinkerLoad.h"
void UOvrUserCapabilityPagesMethods::Serialize(FArchive& Ar)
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
