#include "UOvrUserPagesMethods.h"

// native thunk 0x144921ac0
FOvrUser UOvrUserPagesMethods::UserPages_GetElement(const FOvrUserPages& Model, int64 Index)
{
	// TODO: reconstruct from IDA
	return FOvrUser();
}

// native thunk 0x144921ca0
FString UOvrUserPagesMethods::UserPages_GetNextUrl(const FOvrUserPages& Model)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x144921db0
int64 UOvrUserPagesMethods::UserPages_GetSize(const FOvrUserPages& Model)
{
	// TODO: reconstruct from IDA
	return int64();
}

// native thunk 0x144921e80
bool UOvrUserPagesMethods::UserPages_HasNextPage(const FOvrUserPages& Model)
{
	// TODO: reconstruct from IDA
	return bool();
}


#include "UObject/LinkerLoad.h"
void UOvrUserPagesMethods::Serialize(FArchive& Ar)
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
