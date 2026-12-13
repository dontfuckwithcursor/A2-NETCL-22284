#include "UOvrLeaderboardPagesMethods.h"

// native thunk 0x144920330
FOvrLeaderboard UOvrLeaderboardPagesMethods::LeaderboardPages_GetElement(const FOvrLeaderboardPages& Model, int64 Index)
{
	// TODO: reconstruct from IDA
	return FOvrLeaderboard();
}

// native thunk 0x144920500
FString UOvrLeaderboardPagesMethods::LeaderboardPages_GetNextUrl(const FOvrLeaderboardPages& Model)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x144920610
int64 UOvrLeaderboardPagesMethods::LeaderboardPages_GetSize(const FOvrLeaderboardPages& Model)
{
	// TODO: reconstruct from IDA
	return int64();
}

// native thunk 0x1449206e0
bool UOvrLeaderboardPagesMethods::LeaderboardPages_HasNextPage(const FOvrLeaderboardPages& Model)
{
	// TODO: reconstruct from IDA
	return bool();
}


#include "UObject/LinkerLoad.h"
void UOvrLeaderboardPagesMethods::Serialize(FArchive& Ar)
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
