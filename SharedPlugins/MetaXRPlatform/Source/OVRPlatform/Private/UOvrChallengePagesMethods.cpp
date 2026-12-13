#include "UOvrChallengePagesMethods.h"

// native thunk 0x14491ebd0
FOvrChallenge UOvrChallengePagesMethods::ChallengePages_GetElement(const FOvrChallengePages& Model, int64 Index)
{
	// TODO: reconstruct from IDA
	return FOvrChallenge();
}

// native thunk 0x14491ee20
FString UOvrChallengePagesMethods::ChallengePages_GetNextUrl(const FOvrChallengePages& Model)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x14491ef30
FString UOvrChallengePagesMethods::ChallengePages_GetPreviousUrl(const FOvrChallengePages& Model)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x14491f040
int64 UOvrChallengePagesMethods::ChallengePages_GetSize(const FOvrChallengePages& Model)
{
	// TODO: reconstruct from IDA
	return int64();
}

// native thunk 0x14491f110
int64 UOvrChallengePagesMethods::ChallengePages_GetTotalCount(const FOvrChallengePages& Model)
{
	// TODO: reconstruct from IDA
	return int64();
}

// native thunk 0x14491f1e0
bool UOvrChallengePagesMethods::ChallengePages_HasNextPage(const FOvrChallengePages& Model)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x14491f2b0
bool UOvrChallengePagesMethods::ChallengePages_HasPreviousPage(const FOvrChallengePages& Model)
{
	// TODO: reconstruct from IDA
	return bool();
}


#include "UObject/LinkerLoad.h"
void UOvrChallengePagesMethods::Serialize(FArchive& Ar)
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
