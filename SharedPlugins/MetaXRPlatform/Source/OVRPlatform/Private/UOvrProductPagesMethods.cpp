#include "UOvrProductPagesMethods.h"

// native thunk 0x144920c20
FOvrProduct UOvrProductPagesMethods::ProductPages_GetElement(const FOvrProductPages& Model, int64 Index)
{
	// TODO: reconstruct from IDA
	return FOvrProduct();
}

// native thunk 0x144920e60
FString UOvrProductPagesMethods::ProductPages_GetNextUrl(const FOvrProductPages& Model)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x144920f70
int64 UOvrProductPagesMethods::ProductPages_GetSize(const FOvrProductPages& Model)
{
	// TODO: reconstruct from IDA
	return int64();
}

// native thunk 0x144921040
bool UOvrProductPagesMethods::ProductPages_HasNextPage(const FOvrProductPages& Model)
{
	// TODO: reconstruct from IDA
	return bool();
}


#include "UObject/LinkerLoad.h"
void UOvrProductPagesMethods::Serialize(FArchive& Ar)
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
