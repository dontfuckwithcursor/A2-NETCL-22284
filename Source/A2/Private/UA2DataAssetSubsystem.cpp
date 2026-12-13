// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 10 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: Done: GetQuestAssets (0x145440930), GetQuestDataTable (0x145440a10), ShouldCreateSubsystem (slot 87, 0x142e303f0).
// NOTE: The real vtable is 0x14852ed80 (decomp/virtuals is wrong: the ctor was inlined).
// NOTE: Findings: 0x143faff00 = UEngine::GetWorldFromContextObject; 0x14543faf0 = World->GetGameInstance()->GetSubsystem<UA2DataAssetSubsystem>().
// NOTE: Shipping quirk kept: GetQuestAssets' "World is invalid" message names GetQuestDataTable.
#include "UA2DataAssetSubsystem.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"

DEFINE_LOG_CATEGORY_STATIC(LogA2DataAssetSubsystem, Log, All);

// slot 87, 0x142e303f0
bool UA2DataAssetSubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
	return CreateSubsystem;
}

// native thunk 0x1453143e0
// impl 0x145440930
UQuestAssets* UA2DataAssetSubsystem::GetQuestAssets(const UObject* WorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);
	if (!World)
	{
		UE_LOG(LogA2DataAssetSubsystem, Error, TEXT("UA2DataAssetSubsystem::GetQuestDataTable: World is invalid, can't get quest data table."));
		return nullptr;
	}
	UA2DataAssetSubsystem* Subsystem = World->GetGameInstance() ? World->GetGameInstance()->GetSubsystem<UA2DataAssetSubsystem>() : nullptr;
	if (!Subsystem)
	{
		UE_LOG(LogA2DataAssetSubsystem, Error, TEXT("UA2DataAssetSubsystem::GetQuestAssets: Can't get data asset subsystem causing a failure to get quest data table."));
		return nullptr;
	}
	if (!Subsystem->QuestAssets)
	{
		UE_LOG(LogA2DataAssetSubsystem, Error, TEXT("UA2DataAssetSubsystem::GetQuestAssets: Data table isn't set in subsystem %s!"), *Subsystem->GetName());
	}
	return Subsystem->QuestAssets;
}

// native thunk 0x145314470
// impl 0x145440a10
UDataTable* UA2DataAssetSubsystem::GetQuestDataTable(const UObject* WorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);
	if (!World)
	{
		UE_LOG(LogA2DataAssetSubsystem, Error, TEXT("UA2DataAssetSubsystem::GetQuestDataTable: World is invalid, can't get quest data table."));
		return nullptr;
	}
	UA2DataAssetSubsystem* Subsystem = World->GetGameInstance() ? World->GetGameInstance()->GetSubsystem<UA2DataAssetSubsystem>() : nullptr;
	if (!Subsystem)
	{
		UE_LOG(LogA2DataAssetSubsystem, Error, TEXT("UA2DataAssetSubsystem::GetQuestDataTable: Can't get data asset subsystem causing a failure to get quest data table."));
		return nullptr;
	}
	if (!Subsystem->QuestDataTable)
	{
		UE_LOG(LogA2DataAssetSubsystem, Error, TEXT("UA2DataAssetSubsystem::GetQuestDataTable: Data table isn't set in subsystem %s!"), *Subsystem->GetName());
	}
	return Subsystem->QuestDataTable;
}
