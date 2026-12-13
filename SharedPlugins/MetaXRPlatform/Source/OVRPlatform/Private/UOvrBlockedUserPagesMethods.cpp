#include "UOvrBlockedUserPagesMethods.h"

// native thunk 0x14491e0b0
FOvrBlockedUser UOvrBlockedUserPagesMethods::BlockedUserPages_GetElement(const FOvrBlockedUserPages& Model, int64 Index)
{
	// TODO: reconstruct from IDA
	return FOvrBlockedUser();
}

// native thunk 0x14491e1d0
FString UOvrBlockedUserPagesMethods::BlockedUserPages_GetNextUrl(const FOvrBlockedUserPages& Model)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x14491e2e0
int64 UOvrBlockedUserPagesMethods::BlockedUserPages_GetSize(const FOvrBlockedUserPages& Model)
{
	// TODO: reconstruct from IDA
	return int64();
}

// native thunk 0x14491e3b0
bool UOvrBlockedUserPagesMethods::BlockedUserPages_HasNextPage(const FOvrBlockedUserPages& Model)
{
	// TODO: reconstruct from IDA
	return bool();
}


#include "UObject/LinkerLoad.h"
void UOvrBlockedUserPagesMethods::Serialize(FArchive& Ar)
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
