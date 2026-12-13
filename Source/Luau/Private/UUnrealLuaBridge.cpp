// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x144638820): owned function CHANGED since CL 22284 (0x1445d7d50); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14465d1b0): cited-game function CHANGED since CL 22284 (0x1445f7780); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14466a710): cited-game function CHANGED since CL 22284 (0x144603a90); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144679260): cited-game function CHANGED since CL 22284 (0x14460f640); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14467e8c0): cited-game function CHANGED since CL 22284 (0x1446124b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144612f00); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144621bb0); re-reconstruct from the 31419 binary
// NOTE: done (mc helper #28): ctor (UHT default: ictor 0x144638820 = UEngineSubsystem() + FCriticalSection + Unknown60 = 0),
//       PostLoad 0x144683630, Initialize 0x14467da20 (+ lambda 0x144672230), Deinitialize 0x14466f850,
//       ReloadTypes 0x14466a710, GetBridgeDataAsset 0x144679260. Dtor 0x14465d1b0 is implicit (DeleteCriticalSection + Super).
// NOTE: vftable 0x1480cc288 vs UEngineSubsystem: slots 0, 20, 88, 89 only (all four verified by content).
// NOTE: the UTypeContainer entry points it calls (RegisterBuiltinTypes 0x14467e8c0, LoadTypeData 0x144612f00[22284],
//       MigrateTo 0x144621bb0[22284]) and LuaType vslot 5 live in UTypeContainer / LuauBridgeTypeData.h (still partial there).
// NOTE: finding: Initialize's lambda builds a container + built-ins and then ReloadTypes immediately builds a SECOND one,
//       handing the first over to it (shipping behaviour, kept).
#include "UUnrealLuaBridge.h"
#include "LuauBinding.h"
#include "Engine/AssetManager.h"
#include "UObject/Package.h"
#include "UTypeContainer.h"
#include "UUnrealLuaBridgeDataAsset.h"
#include "UnrealLuaBridge/LuauBridgeTypeData.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(FCriticalSection) == 0x28, "FWindowsCriticalSection 0x28");
static_assert(STRUCT_OFFSET(UUnrealLuaBridge, bReloadingTypes) == 0x30, "UUnrealLuaBridge +0x30");
static_assert(STRUCT_OFFSET(UUnrealLuaBridge, ReloadLock) == 0x38, "UUnrealLuaBridge critical section +0x38");
static_assert(STRUCT_OFFSET(UUnrealLuaBridge, Unknown60) == 0x60, "UUnrealLuaBridge +0x60");
static_assert(STRUCT_OFFSET(UUnrealLuaBridge, TypeContainer) == 0x68, "UUnrealLuaBridge::TypeContainer +0x68");
static_assert(STRUCT_OFFSET(UUnrealLuaBridge, Unknown70) == 0x70, "UUnrealLuaBridge +0x70");
static_assert(sizeof(UUnrealLuaBridge) == 0x78, "UUnrealLuaBridge shipping size 0x78");
#endif

// slot 20, 0x144683630: Super (UObject::PostLoad 0x1412eadd0), then the asset lookup with its result discarded.
void UUnrealLuaBridge::PostLoad()
{
	Super::PostLoad();
	GetBridgeDataAsset();
}

// slot 88, 0x14467da20
void UUnrealLuaBridge::Initialize(FSubsystemCollectionBase& Collection)
{
	// 0x14360c3e0; delegate instance vftable 0x1480d3ea0 captures this at +0x18; body 0x144672230
	UAssetManager::CallOrRegister_OnCompletedInitialScan(FSimpleMulticastDelegate::FDelegate::CreateLambda([this]()
	{
		TypeContainer = NewObject<UTypeContainer>(GetTransientPackage()); // 0x1412e75f0, 0x144639210
		TypeContainer->RegisterBuiltinTypes(); // 0x14467e8c0
		ReloadTypes(); // 0x14466a710
	}));
}

// slot 89, 0x14466f850
void UUnrealLuaBridge::Deinitialize()
{
	TypeContainer->ConditionalBeginDestroy(); // 0x1412e30d0 (no null check in shipping)
	TypeContainer = nullptr;
}

// 0x14466a710
void UUnrealLuaBridge::ReloadTypes()
{
	{
		FScopeLock Lock(&ReloadLock);
		if (bReloadingTypes)
		{
			return;
		}
		bReloadingTypes = true;
	}

	UTypeContainer* OldContainer = TypeContainer;
	TypeContainer = NewObject<UTypeContainer>(GetTransientPackage()); // 0x1412e75f0, 0x144639210
	TypeContainer->RegisterBuiltinTypes(); // 0x14467e8c0

	UUnrealLuaBridgeDataAsset* DataAsset = GetBridgeDataAsset(); // 0x144679260 (result not null-checked in shipping)
	if (DataAsset->BridgeTypeData.IsSet()) // +0x180
	{
		TypeContainer->LoadTypeData(DataAsset->BridgeTypeData.GetValue()); // 0x144612f00[22284](container, asset + 0x40)
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Lua Types could not be loaded, This is really bad")); // UUnrealLuaBridge.cpp:158
	}

	for (TPair<FName, LuaType*>& Pair : TypeContainer->Types) // TMap at container +0x78
	{
		Pair.Value->PostTypesLoaded(); // LuaType vslot 5 (+0x28)
	}

	if (OldContainer != nullptr)
	{
		OldContainer->MigrateTo(TypeContainer); // 0x144621bb0[22284](Old, New)
	}

	FScopeLock Lock(&ReloadLock);
	bReloadingTypes = false;
}

// 0x144679260
UUnrealLuaBridgeDataAsset* UUnrealLuaBridge::GetBridgeDataAsset()
{
	UUnrealLuaBridgeDataAsset* Result = nullptr;
	if (UAssetManager* AssetManager = UAssetManager::GetIfInitialized()) // 0x14361a190
	{
		TArray<FAssetData> AssetDataList;
		if (AssetManager->GetPrimaryAssetDataList(FPrimaryAssetType(TEXT("UnrealLuaBridge")), AssetDataList)) // vslot +0x318
		{
			// no bounds check in shipping; GetAsset() = FastGetAsset(true, {}) 0x1420217a0
			Result = Cast<UUnrealLuaBridgeDataAsset>(AssetDataList[0].GetAsset());
		}
	}
	return Result;
}

// 0x14467db30
void UUnrealLuaBridge::RegisterTypesWithState(lua_State* State)
{
	LastRegisteredState = State;
	LuauBinding::RegisterTypes(State, TypeContainer);
}
