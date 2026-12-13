// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "HAL/CriticalSection.h"
#include "LuauTypes.h"
#include "Subsystems/EngineSubsystem.h"
#include "UUnrealLuaBridge.generated.h"

class UTypeContainer;
class UUnrealLuaBridgeDataAsset;

// shipping size 0x78 (vftable 0x1480cc288; original file Source\Luau\Private\UnrealLuaBridge\UUnrealLuaBridge.cpp)
UCLASS(Blueprintable, BlueprintType)
class LUAU_API UUnrealLuaBridge : public UEngineSubsystem
{
	GENERATED_BODY()

public:
	// UObject interface
	virtual void PostLoad() override; // slot 20, 0x144683630

	// USubsystem interface
	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // slot 88, 0x14467da20
	virtual void Deinitialize() override; // slot 89, 0x14466f850

	// 0x14466a710 (2 callers; name INFERRED): builds a fresh UTypeContainer from the built-in types plus the cooked
	// UnrealLuaBridge data asset, then hands the previous container over to it. Re-entry is guarded by bReloadingTypes.
	void ReloadTypes();

private:
	// 0x144679260 (2 callers: PostLoad, ReloadTypes; name INFERRED): the first primary asset of type "UnrealLuaBridge".
	static UUnrealLuaBridgeDataAsset* GetBridgeDataAsset();

public:
	// Non-reflected state (ctor 0x144638820: UEngineSubsystem(), then only the critical section and +0x60 are written).
	bool bReloadingTypes;               // shipping +0x30 (INFERRED name; not written by the ctor)
	FCriticalSection ReloadLock;        // shipping +0x38 (FWindowsCriticalSection, spin count 4000)
	int32 Unknown60 = 0;                // shipping +0x60 (ctor writes 0; no reader found in this class)

public:
	UPROPERTY()
	TObjectPtr<UTypeContainer> TypeContainer; // 0x0068

	// +0x70: the lua_State the types were last registered on (0x14467db30 writes it).
	lua_State* LastRegisteredState = nullptr;

	// 0x14467db30: creates the global "Enum" table and registers every type of TypeContainer on State (LuaType slot 4).
	void RegisterTypesWithState(lua_State* State);
};
