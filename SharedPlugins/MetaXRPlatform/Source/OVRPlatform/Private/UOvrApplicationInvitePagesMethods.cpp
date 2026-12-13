#include "UOvrApplicationInvitePagesMethods.h"

// native thunk 0x14491da40
FOvrApplicationInvite UOvrApplicationInvitePagesMethods::ApplicationInvitePages_GetElement(const FOvrApplicationInvitePages& Model, int64 Index)
{
	// TODO: reconstruct from IDA
	return FOvrApplicationInvite();
}

// native thunk 0x14491dc80
FString UOvrApplicationInvitePagesMethods::ApplicationInvitePages_GetNextUrl(const FOvrApplicationInvitePages& Model)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x14491dd90
int64 UOvrApplicationInvitePagesMethods::ApplicationInvitePages_GetSize(const FOvrApplicationInvitePages& Model)
{
	// TODO: reconstruct from IDA
	return int64();
}

// native thunk 0x14491de60
bool UOvrApplicationInvitePagesMethods::ApplicationInvitePages_HasNextPage(const FOvrApplicationInvitePages& Model)
{
	// TODO: reconstruct from IDA
	return bool();
}


#include "UObject/LinkerLoad.h"
void UOvrApplicationInvitePagesMethods::Serialize(FArchive& Ar)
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
