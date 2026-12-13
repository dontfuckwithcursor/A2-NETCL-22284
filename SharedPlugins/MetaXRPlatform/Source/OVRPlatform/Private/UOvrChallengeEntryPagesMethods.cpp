#include "UOvrChallengeEntryPagesMethods.h"

// native thunk 0x14491e480
FOvrChallengeEntry UOvrChallengeEntryPagesMethods::ChallengeEntryPages_GetElement(const FOvrChallengeEntryPages& Model, int64 Index)
{
	// TODO: reconstruct from IDA
	return FOvrChallengeEntry();
}

// native thunk 0x14491e670
FString UOvrChallengeEntryPagesMethods::ChallengeEntryPages_GetNextUrl(const FOvrChallengeEntryPages& Model)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x14491e780
FString UOvrChallengeEntryPagesMethods::ChallengeEntryPages_GetPreviousUrl(const FOvrChallengeEntryPages& Model)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x14491e890
int64 UOvrChallengeEntryPagesMethods::ChallengeEntryPages_GetSize(const FOvrChallengeEntryPages& Model)
{
	// TODO: reconstruct from IDA
	return int64();
}

// native thunk 0x14491e960
int64 UOvrChallengeEntryPagesMethods::ChallengeEntryPages_GetTotalCount(const FOvrChallengeEntryPages& Model)
{
	// TODO: reconstruct from IDA
	return int64();
}

// native thunk 0x14491ea30
bool UOvrChallengeEntryPagesMethods::ChallengeEntryPages_HasNextPage(const FOvrChallengeEntryPages& Model)
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x14491eb00
bool UOvrChallengeEntryPagesMethods::ChallengeEntryPages_HasPreviousPage(const FOvrChallengeEntryPages& Model)
{
	// TODO: reconstruct from IDA
	return bool();
}


#include "UObject/LinkerLoad.h"
void UOvrChallengeEntryPagesMethods::Serialize(FArchive& Ar)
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
