// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1452ef440); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1452efec0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145431940); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454c74b0): cited-game function CHANGED since CL 22284 (0x145431bb0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14543d5a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454d18b0): cited-game function CHANGED since CL 22284 (0x14543d7e0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: The real vtable is 0x1485588b8 (decomp/virtuals is wrong: the ctor was inlined).
// NOTE: RPC impls: slot 91 (+0x2D8, called by exec LoadData_Server) = LoadData_Server_Implementation 0x1454c72d0;
// NOTE: slot 90 = SaveData_Server_Implementation 0x1454d16c0. Both start with 0x14549bf20(NetId, Token, &Out), which builds a Mothership
// NOTE:   unique net id from the strings (the Mothership FUniqueNetId type belongs to the Mothership online plugin, not in this project).
// NOTE: done: native LoadData 0x145431940[22284], SaveData 0x14543d5a0[22284], LoadDataInternal 0x1454c74b0, SaveDataInternal 0x1454d18b0 with the
// NOTE:   result delegates +0x30 / +0x48. Offline (no MOTHERSHIP online subsystem) these take shipping's own failure paths.
// NOTE: PLUGIN(mothership): with the subsystem present, shipping calls the Mothership user-data interface (subsystem vtable +0x50; load
// NOTE:   = interface vtable +0x50 (UserId, Key), save = +0x78 (UserId, Key, UTF-8 bytes, false)); that interface is part of the plugin.
// NOTE: Overrides not reconstructed yet: slot 88 Initialize 0x1454c4350, slot 89 Deinitialize 0x1454b8d50.
// NOTE: Original source: A2/Private/Persistence/A2PersistenceSubsystem.cpp. Log category LogA2Persistence (byte_149C5CAE8).
#include "UA2PersistenceSubsystem.h"
#include "A2Log.h"
#include "OnlineSubsystem.h"
#include "Interfaces/OnlineIdentityInterface.h"

static const FName MothershipSubsystemName(TEXT("MOTHERSHIP"));
DEFINE_LOG_CATEGORY_STATIC(LogA2Persistence, Log, All); // byte_149C5CAE8 (also defined file-static in AVRPawn.cpp)
// 0x145431940[22284]
void UA2PersistenceSubsystem::LoadData(int32 LocalUserNum, const FString& KeyName)
{
	if (LocalUserNum < 0)
	{
		UE_LOG(LogA2Persistence, Error, TEXT("UA2PersistenceSubsystem::LoadData: Attempt to load with invalid player index %d."), LocalUserNum);
		return;
	}
	IOnlineSubsystem* Mothership = IOnlineSubsystem::Get(MothershipSubsystemName); // 0x1448bcea0
	if (Mothership == nullptr)
	{
		UE_LOG(LogA2Persistence, Error, TEXT("UA2PersistenceSubsystem::LoadData: Failed to get mothership online subsystem."));
		OnLoadFailed.Broadcast(TEXT("Unknown"), 1, KeyName);
		return;
	}
	const IOnlineIdentityPtr Identity = Mothership->GetIdentityInterface(); // vtable +0x80
	if (!Identity.IsValid())
	{
		UE_LOG(LogA2Persistence, Error, TEXT("UA2PersistenceSubsystem::LoadData: Failed to get mothership identity interface."));
		OnLoadFailed.Broadcast(TEXT("Unknown"), 0, KeyName);
		return;
	}
	const FUniqueNetIdPtr UserId = Identity->GetUniquePlayerId(LocalUserNum); // vtable +0xF0
	if (!UserId.IsValid())
	{
		UE_LOG(LogA2Persistence, Error, TEXT("UA2PersistenceSubsystem::LoadData: Get unique player id failed."));
		OnLoadFailed.Broadcast(TEXT("Unknown"), 2, KeyName);
		return;
	}
	LoadDataInternal(UserId, KeyName);
}
// 0x1454c74b0
void UA2PersistenceSubsystem::LoadDataInternal(const TSharedPtr<const FUniqueNetId>& UserId, const FString& KeyName)
{
	if (!UserId.IsValid())
	{
		A2_LOG_FL(LogA2Persistence, Error, "UA2PersistenceSubsystem::LoadDataInternal", 16, TEXT("Attempt to load data with invalid NetId.")); // 0x1486732f8
		OnLoadFailed.Broadcast(TEXT("Unknown"), 3, KeyName); // 0x1454b1c20
		return;
	}
	IOnlineSubsystem* Mothership = IOnlineSubsystem::Get(MothershipSubsystemName);
	if (Mothership == nullptr)
	{
		A2_LOG_FL(LogA2Persistence, Error, "UA2PersistenceSubsystem::LoadDataInternal", 34, TEXT("Failed to get mothership online subsystem.")); // 0x148673390
		OnLoadFailed.Broadcast(UserId->ToString(), 1, KeyName); // net id vtable +0x30
		return;
	}
	// PLUGIN(mothership): Mothership->(vtable +0x50 user-data interface)->ReadUserFile(*UserId, KeyName); on failure line 28 "Failed to
	// ReadUserFile." and Broadcast(UserId->ToString(), 1, KeyName); its completion fires OnLoadSucceeded / OnLoadFailed. The interface
	// type ships with the Mothership plugin.
}
// 0x14543d5a0[22284]
void UA2PersistenceSubsystem::SaveData(int32 LocalUserNum, const FString& KeyName, const FString& JsonData)
{
	if (LocalUserNum < 0)
	{
		UE_LOG(LogA2Persistence, Error, TEXT("UA2PersistenceSubsystem::SaveData: Attempt to save with invalid player index %d."), LocalUserNum);
		return;
	}
	IOnlineSubsystem* Mothership = IOnlineSubsystem::Get(MothershipSubsystemName);
	if (Mothership == nullptr)
	{
		UE_LOG(LogA2Persistence, Error, TEXT("UA2PersistenceSubsystem::SaveData: Failed to get mothership online subsystem."));
		return;
	}
	const IOnlineIdentityPtr Identity = Mothership->GetIdentityInterface();
	if (!Identity.IsValid())
	{
		UE_LOG(LogA2Persistence, Error, TEXT("UA2PersistenceSubsystem::SaveData: Failed to get mothership identity interface."));
		return;
	}
	const FUniqueNetIdPtr UserId = Identity->GetUniquePlayerId(LocalUserNum);
	if (!UserId.IsValid())
	{
		UE_LOG(LogA2Persistence, Error, TEXT("UA2PersistenceSubsystem::SaveData: Get unique player id failed; LocalPlayerIndex %d, KeyName %s, Data %s"),
			LocalUserNum, *KeyName, *JsonData);
		return;
	}
	SaveDataInternal(UserId, KeyName, JsonData);
}
// 0x1454d18b0
void UA2PersistenceSubsystem::SaveDataInternal(const TSharedPtr<const FUniqueNetId>& UserId, const FString& KeyName, const FString& JsonData)
{
	if (!UserId.IsValid())
	{
		UE_LOG(LogA2Persistence, Error, TEXT("UA2PersistenceSubsystem::SaveDataInternal: Attempt to save data with invalid NetId."));
		return;
	}
	IOnlineSubsystem* Mothership = IOnlineSubsystem::Get(MothershipSubsystemName);
	if (Mothership == nullptr)
	{
		UE_LOG(LogA2Persistence, Error, TEXT("UA2PersistenceSubsystem::SaveDataInternal: Attempt to save data with invalid mothership."));
		return;
	}
	const IOnlineIdentityPtr Identity = Mothership->GetIdentityInterface();
	if (!Identity.IsValid())
	{
		return;
	}
	// JSON -> UTF-8 bytes (0x1454a4ef0[22284]); an empty conversion is not written
	FTCHARToUTF8 Utf8(*JsonData);
	if (Utf8.Length() <= 0)
	{
		UE_LOG(LogA2Persistence, Warning, TEXT("UA2PersistenceSubsystem::SaveDataInternal: length of data is 0, cannot write."));
		return;
	}
	// PLUGIN(mothership): Mothership->(vtable +0x50 user-data interface)->(vtable +0x78)(*UserId, KeyName, bytes, false).
}
// native thunk 0x145329e40
void UA2PersistenceSubsystem::Server_LoadDataFromClient_Implementation(const FString& NetId, const FString& Token, const FString& KeyName)
{
	// impl 0x1454c72d0 (slot 91; same code as CL 22284 LoadData_Server_Implementation)
	// PLUGIN(mothership): 0x14549bf20(NetId, Token) builds the Mothership unique id; without the plugin there is none, so the internal load
	// takes its invalid-NetId path (log line 29, failure code 3), as shipping does for an id it cannot build.
	LoadDataInternal(nullptr, KeyName);
}

// native thunk 0x14532a320
void UA2PersistenceSubsystem::Server_SaveDataFromClient_Implementation(const FString& NetId, const FString& Token, const FString& Name, const FString& JsonData)
{
	// impl 0x1454d16c0 (slot 90; same code as CL 22284 SaveData_Server_Implementation)
	// PLUGIN(mothership): see Server_LoadDataFromClient_Implementation.
	SaveDataInternal(nullptr, Name, JsonData);
}



#if 0 // CL 31419: the CL 22284 reconstruction below has no 31419 counterpart under the same name
       // (UFUNCTION/type renamed or removed). Kept as reference for the 31419 equivalent; not compiled.
// native thunk 0x1452ef440[22284]
// impl 0x1454c72d0
void UA2PersistenceSubsystem::LoadData_Server_Implementation(const FString& NetId, const FString& Token, const FString& KeyName)
{
	// PLUGIN(mothership): 0x14549bf20(NetId, Token) builds the Mothership unique id; without the plugin there is none, so the internal load
	// takes its invalid-NetId path (log line 29, failure code 3), as shipping does for an id it cannot build.
	LoadDataInternal(nullptr, KeyName);
}
// native thunk 0x1452efec0[22284]
// impl 0x1454d16c0
void UA2PersistenceSubsystem::SaveData_Server_Implementation(const FString& NetId, const FString& Token, const FString& Name, const FString& JsonData)
{
	// PLUGIN(mothership): see LoadData_Server_Implementation.
	SaveDataInternal(nullptr, Name, JsonData);
}
#endif // CL 22284 reference
