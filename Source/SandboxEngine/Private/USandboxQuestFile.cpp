// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144723670); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: GetDataFilePath (slot 87), SaveProjectFile (slot 88) and GetDataFolderPath (slot 89). No native UFUNCTIONs.
// NOTE: finding: GetDataFilePath / GetDataFolderPath append "_a2quests..." to the absolute FullPath without a separator, while
// NOTE:   SaveProjectFile writes <FullPath + "_a2quests">/project.json from the raw FullPath.
#include "USandboxQuestFile.h"
#include "USandboxProjectQuestData.h"
#include "USandboxProjectDataBundle.h"

// LogSandbox (0x149d25bb0, static init 0x140ea62c0) is defined in USandboxEngine.cpp and declared in USandboxEngine.h.
#include "USandboxEngine.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Dom/JsonObject.h"
#include "JsonObjectConverter.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"

// 0x144723670[22284]: UtcNow round-tripped through ToString ("%Y.%m.%d-%H.%M.%S", 0x141104770) and FDateTime::Parse (0x1410fbb60), i.e.
// truncated to whole seconds.
static FDateTime SandboxUtcNowSeconds()
{
	FDateTime Result(0);
	FDateTime::Parse(FDateTime::UtcNow().ToString(), Result);
	return Result;
}

// slot 87, 0x14475e070
FString USandboxQuestFile::GetDataFilePath()
{
	FString Path = FullPath; // +0x30
	Path = IFileManager::Get().ConvertToAbsolutePathForExternalAppForRead(*Path);
	Path += "_a2quests/quests.json";
	return Path;
}

// slot 88, 0x144785820: writes Bundle's quest table (quests.json) and project settings (project.json).
bool USandboxQuestFile::SaveProjectFile(USandboxProjectDataBundle* Bundle)
{
	UpdateProjectManagerSettings(Bundle); // 0x1447856c0, result unused
	if (Bundle == nullptr || Bundle->ProjectData == nullptr) // +0x50
	{
		return false;
	}
	USandboxProjectQuestData* QuestData = Cast<USandboxProjectQuestData>(Bundle->ProjectData);
	if (QuestData == nullptr)
	{
		return false;
	}

	// CL 31419: the quest table is written here too (quests.json), pretty-printed
	const FString QuestsPath = FPaths::Combine(FullPath + FString("_a2quests"), FString("quests.json")); // 0x141111840
	FString QuestsJson;
	if (!FJsonObjectConverter::UStructToJsonObjectString(FAAQuestFullTable::StaticStruct(), &QuestData->QuestData, QuestsJson, 0, 0, 0, nullptr, true)) // 0x141fad3b0, +0x168
	{
		UE_LOG(LogSandbox, Error, TEXT("Failed to convert quest data to json %s"), *QuestsPath); // record 0x148117878 (:47)
		return false;
	}
	if (!FFileHelper::SaveStringToFile(QuestsJson, *QuestsPath, FFileHelper::EEncodingOptions::AutoDetect, &IFileManager::Get(), 0)) // 0x141101f40
	{
		UE_LOG(LogSandbox, Error, TEXT("Failed to write to path %s"), *QuestsPath); // record 0x148117940 (:53)
		return false;
	}

	const FString Path = FPaths::Combine(FullPath + FString("_a2quests"), FString("project.json"));
	TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>(); // 0x14117e910
	if (!FJsonObjectConverter::UStructToJsonObject(FProjectDataInstance::StaticStruct(), &QuestData->Settings, JsonObject, 0, 0)) // 0x141fad320, +0x68
	{
		UE_LOG(LogSandbox, Error, TEXT("Failed to convert project settings to json object %s"), *Path); // record 0x148117960 (:62)
		return false;
	}
	FString JsonString;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&JsonString, 0); // 0x141182470
	if (!FJsonSerializer::Serialize(JsonObject, Writer, true))                        // 0x141190190
	{
		UE_LOG(LogSandbox, Error, TEXT("Failed to convert json string to JSON Project settings %s"), *Path); // record 0x148117980 (:71)
		return false;
	}
	if (!FFileHelper::SaveStringToFile(JsonString, *Path, FFileHelper::EEncodingOptions::AutoDetect, &IFileManager::Get(), 0))
	{
		UE_LOG(LogSandbox, Error, TEXT("Failed to write to path %s"), *Path); // record 0x1481179a0 (:77)
		return false;
	}
	return true;
}

// 0x1447856c0 (CL 31419, new; name INFERRED)
bool USandboxQuestFile::UpdateProjectManagerSettings(USandboxProjectDataBundle* Bundle)
{
	if (Bundle == nullptr || Bundle->ProjectData == nullptr)
	{
		return false;
	}
	// TODO(ida31419 stub): NEW in CL 31419, no CL 22284 body. Shipping copies ProjectData->Settings (+0x68) / DataSource (+0xC0) into
	// SandboxEngine->SandboxProjectManager (+0x28 -> +0x170): updates the existing entry (find 0x1447c3c90, +0x118 0x144776cb0) or adds
	// one to the map at +0x168 (0x144737cb0), then clears the entry's flag (+0x7C) and rebuilds it (0x1447236a0). The project manager's
	// 31419 maps are not modelled yet. CODE_DEVIATIONS D-31419-STUBS.
	return true;
}

// slot 89, 0x14475e250
FString USandboxQuestFile::GetDataFolderPath()
{
	FString Path = FullPath;
	Path = IFileManager::Get().ConvertToAbsolutePathForExternalAppForRead(*Path);
	return Path + FString("_a2quests");
}
