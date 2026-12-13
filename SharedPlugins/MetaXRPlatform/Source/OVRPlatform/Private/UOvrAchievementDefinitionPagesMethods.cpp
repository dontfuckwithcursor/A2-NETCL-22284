#include "UOvrAchievementDefinitionPagesMethods.h"

// native thunk 0x14491d180
FOvrAchievementDefinition UOvrAchievementDefinitionPagesMethods::AchievementDefinitionPages_GetElement(const FOvrAchievementDefinitionPages& Model, int64 Index)
{
	// TODO: reconstruct from IDA
	return FOvrAchievementDefinition();
}

// native thunk 0x14491d310
FString UOvrAchievementDefinitionPagesMethods::AchievementDefinitionPages_GetNextUrl(const FOvrAchievementDefinitionPages& Model)
{
	// TODO: reconstruct from IDA
	return FString();
}

// native thunk 0x14491d420
int64 UOvrAchievementDefinitionPagesMethods::AchievementDefinitionPages_GetSize(const FOvrAchievementDefinitionPages& Model)
{
	// TODO: reconstruct from IDA
	return int64();
}

// native thunk 0x14491d4f0
bool UOvrAchievementDefinitionPagesMethods::AchievementDefinitionPages_HasNextPage(const FOvrAchievementDefinitionPages& Model)
{
	// TODO: reconstruct from IDA
	return bool();
}


#include "UObject/LinkerLoad.h"
void UOvrAchievementDefinitionPagesMethods::Serialize(FArchive& Ar)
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
