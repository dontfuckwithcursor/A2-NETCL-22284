// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x144757e50): cited-game function CHANGED since CL 22284 (0x1446d2120); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1446d23d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1447023c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1447033c0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: SerializeProjectData (slot 87, 0x1446d23d0[22284]) and SaveToFolder (slot 88, 0x1447033c0[22284]): <FolderPath>_a2quests/quests.json
// NOTE:   (the quest table, pretty printed) and project.json (the settings). Log records (LogTemp): 0x14804eb28[22284], 0x14804ebf8[22284] (quests.json),
// NOTE:   0x14804ec18[22284] / 0x14804ec38[22284] / 0x14804ec58[22284] (project.json).
#include "USandboxProjectQuestData.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Dom/JsonObject.h"
#include "JsonObjectConverter.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"

// slot 87, 0x1446d23d0[22284]
void USandboxProjectQuestData::SerializeProjectData(FArchive& Ar)
{
	Super::SerializeProjectData(Ar); // 0x144757e50
	FAAQuestFullTable::StaticStruct()->SerializeTaggedProperties(Ar, (uint8*)&QuestData, FAAQuestFullTable::StaticStruct(), nullptr); // 0x1446fd820, 0x14120a9f0
}

// slot 88, 0x1447033c0[22284]
bool USandboxProjectQuestData::SaveToFolder(const FString& FolderPath)
{
	Super::SaveToFolder(FolderPath); // 0x1447023c0[22284] (result ignored)

	const FString QuestsPath = FPaths::Combine(FolderPath + FString("_a2quests"), FString("quests.json")); // 0x141111840
	FString QuestsJson;
	if (!FJsonObjectConverter::UStructToJsonObjectString(FAAQuestFullTable::StaticStruct(), &QuestData, QuestsJson, 0, 0, 0, nullptr, true)) // 0x141fad3b0
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to convert quest data to json %s"), *QuestsPath);
		return false;
	}
	if (!FFileHelper::SaveStringToFile(QuestsJson, *QuestsPath, FFileHelper::EEncodingOptions::AutoDetect, &IFileManager::Get(), 0)) // 0x141101f40
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to write to path %s"), *QuestsPath);
		return false;
	}

	const FString ProjectPath = FPaths::Combine(FolderPath + FString("_a2quests"), FString("project.json"));
	TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
	if (!FJsonObjectConverter::UStructToJsonObject(FProjectDataInstance::StaticStruct(), &Settings, JsonObject, 0, 0)) // 0x141fad320
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to convert project settings to json object %s"), *ProjectPath);
		return false;
	}
	FString JsonString;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&JsonString, 0); // 0x141182470
	if (!FJsonSerializer::Serialize(JsonObject, Writer, true))                        // 0x141190190
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to convert json string to JSON Project settings %s"), *ProjectPath);
		return false;
	}
	if (!FFileHelper::SaveStringToFile(JsonString, *ProjectPath, FFileHelper::EEncodingOptions::AutoDetect, &IFileManager::Get(), 0))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to write to path %s"), *ProjectPath);
		return false;
	}
	return true;
}
