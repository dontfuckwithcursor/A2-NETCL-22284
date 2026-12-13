#include "UOvrLeaderboardEntryPagesMethods.h"

// native thunk 0x14491fbd0
FOvrLeaderboardEntry UOvrLeaderboardEntryPagesMethods::LeaderboardEntryPages_GetElement(const FOvrLeaderboardEntryPages& Model, int64 Index)
{
	// TODO: reconstruct from IDA
	return FOvrLeaderboardEntry();
}

// native thunk 0x14491fdd0
FString UOvrLeaderboardEntryPagesMethods::LeaderboardEntryPages_GetNextUrl(const FOvrLeaderboardEntryPages& Model)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x14491fee0
FString UOvrLeaderboardEntryPagesMethods::LeaderboardEntryPages_GetPreviousUrl(const FOvrLeaderboardEntryPages& Model)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x14491fff0
int64 UOvrLeaderboardEntryPagesMethods::LeaderboardEntryPages_GetSize(const FOvrLeaderboardEntryPages& Model)
{
	// TODO: reconstruct from IDA
	return int64();
}

// native thunk 0x1449200c0
int64 UOvrLeaderboardEntryPagesMethods::LeaderboardEntryPages_GetTotalCount(const FOvrLeaderboardEntryPages& Model)
{
	// TODO: reconstruct from IDA
	return int64();
}

// native thunk 0x144920190
bool UOvrLeaderboardEntryPagesMethods::LeaderboardEntryPages_HasNextPage(const FOvrLeaderboardEntryPages& Model)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x144920260
bool UOvrLeaderboardEntryPagesMethods::LeaderboardEntryPages_HasPreviousPage(const FOvrLeaderboardEntryPages& Model)
{
	// TODO: reconstruct from IDA
	return bool();
}


#include "UObject/LinkerLoad.h"
void UOvrLeaderboardEntryPagesMethods::Serialize(FArchive& Ar)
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
