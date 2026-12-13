#include "UOvrAchievementProgressPagesMethods.h"

// native thunk 0x14491d5c0
FOvrAchievementProgress UOvrAchievementProgressPagesMethods::AchievementProgressPages_GetElement(const FOvrAchievementProgressPages& Model, int64 Index)
{
	// TODO: reconstruct from IDA
	return FOvrAchievementProgress();
}

// native thunk 0x14491d790
FString UOvrAchievementProgressPagesMethods::AchievementProgressPages_GetNextUrl(const FOvrAchievementProgressPages& Model)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x14491d8a0
int64 UOvrAchievementProgressPagesMethods::AchievementProgressPages_GetSize(const FOvrAchievementProgressPages& Model)
{
	// TODO: reconstruct from IDA
	return int64();
}

// native thunk 0x14491d970
bool UOvrAchievementProgressPagesMethods::AchievementProgressPages_HasNextPage(const FOvrAchievementProgressPages& Model)
{
	// TODO: reconstruct from IDA
	return bool();
}


#include "UObject/LinkerLoad.h"
void UOvrAchievementProgressPagesMethods::Serialize(FArchive& Ar)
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
