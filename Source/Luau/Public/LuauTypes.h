// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "LuauRuntime.h"
#include "LuauTypes.generated.h"

class UTypeContainer;

UENUM(BlueprintType)
enum ExecutionLayerType : int
{
	UObjectDelegateCallback = 0,
	LuaScriptInstance = 1,
	CustomData = 2,
};

// size 0x1
USTRUCT(BlueprintType)
struct LUAU_API FLuaBridgeableStruct
{
	GENERATED_BODY()

};

// size 0x20
USTRUCT(BlueprintType)
struct LUAU_API FLuauInstanceIdentifier
{
	GENERATED_BODY()

	UPROPERTY()
	FGuid TargetPrefab; // 0x0000
	UPROPERTY()
	FString ScriptID; // 0x0010
};

// size 0x40
USTRUCT(BlueprintType)
struct LUAU_API FLuaCallEntry
{
	GENERATED_BODY()

	UPROPERTY()
	bool IsC = false; // 0x0000
	UPROPERTY()
	FString FunctionName; // 0x0008
	UPROPERTY()
	FLuauInstanceIdentifier Source; // 0x0018
	UPROPERTY()
	int32 LineNumber = 0; // 0x0038
};

// size 0x10
USTRUCT(BlueprintType)
struct LUAU_API FLuauExecutionStack
{
	GENERATED_BODY()

};

// size 0x28
USTRUCT(BlueprintType)
struct LUAU_API FLuaCallStack
{
	GENERATED_BODY()

	UPROPERTY()
	TOptional<FLuauExecutionStack> ContextStack; // 0x0000
	UPROPERTY()
	TArray<FLuaCallEntry> Entries; // 0x0018
};

// size 0x20
// Runtime (mc helper #26): a counted Luau registry reference. StructOps vftable 0x148011198[22284] (params 0x14968c778):
// Construct 0x1445c7530[22284], Destruct 0x14464ebc0, Copy 0x1446277d0 (= operator=). Every counted lua_ref is
// ++GLuaRefCount and every counted lua_unref is --GLuaRefCount. Releases are skipped while L is in GClosedLuaStates.
// RTTI also shows `TArray<TTuple<FLuaRef, FLuaRef>> FLuaRef::GetEntries() const` (not reconstructed yet).
USTRUCT(BlueprintType)
struct LUAU_API FLuaRef
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<UTypeContainer> TypeContainer; // 0x0000

	lua_State* L = nullptr; // +0x08
	uint64 Unknown10 = 0;   // +0x10 NOTE: zeroed by every ctor (0x1445c7530[22284]); neither the copy 0x1446277d0 nor the destruct 0x14464ebc0 touches it and no reader was identified, so its role is unknown
	int32 Ref = -1;         // +0x18 (registry reference, -1 = none)

	// 0x1445c7530[22284]
	FLuaRef();
	// inlined (e.g. ULuauClock::CreateTimer thunk 0x144624e2b[22284])
	FLuaRef(const FLuaRef& Other);
	// inlined (ULuauClock::CreateTimer 0x14466f380): steals L/Ref
	FLuaRef(FLuaRef&& Other);
	// inlined in StructOps Copy 0x1446277d0
	FLuaRef& operator=(const FLuaRef& Other);
	// 0x14464ebc0
	~FLuaRef();

	// 0x144673180 (8 callers): drop the registry reference
	void Release();

	// Helpers used by the binding layer (shipping inlines lua_rawgeti(LUA_REGISTRYINDEX, Ref) / lua_pushvalue + lua_ref at each site).
	// Pushes the referenced value onto Target (any thread of the same VM; default L), or nil when unset.
	void Push(lua_State* Target = nullptr) const;
	bool IsValid() const;
	static FLuaRef FromStack(lua_State* State, int Index, UTypeContainer* Container = nullptr);
};

// size 0x20
// StructOps vftable 0x148011488[22284]: Construct/Destruct shared with FLuaRef, own Copy instantiation 0x1445c7860[22284]. No own members.
USTRUCT(BlueprintType)
struct LUAU_API FLuaCallable : public FLuaRef
{
	GENERATED_BODY()

};

// size 0x20
USTRUCT(BlueprintType)
struct LUAU_API FLuaTable : public FLuaRef
{
	GENERATED_BODY()

};

// A pending ULuauClock::Timeout (shipping: 0x28-byte shared waiter in the global TMap 0x14957c540[22284]). Resolve is the
// Promise resolver captured when the binding layer turns the Timeout call into a Promise.
struct LUAU_API FLuauTimeoutWaiter
{
	float Seconds = 0.f;
	FLuaRef Resolve;
};
// shipping 0x149c07d40[22284]: the waiter of the Timeout call in progress (set by ULuauClock::Timeout, consumed by the binding layer).
extern LUAU_API TSharedPtr<FLuauTimeoutWaiter> GLuauPendingTimeout;
// size 0x48
USTRUCT(BlueprintType)
struct LUAU_API FLuauOutputReference
{
	GENERATED_BODY()

};

// size 0x20
USTRUCT(BlueprintType)
struct LUAU_API FSharableLogEntry
{
	GENERATED_BODY()

	UPROPERTY()
	uint8 LuaLogLevel = 0; // 0x0000
	UPROPERTY()
	uint8 ScriptIdentifierIndex = 0; // 0x0001
	UPROPERTY()
	uint8 StackTraceIndex = 0; // 0x0002
	UPROPERTY()
	uint8 IsNil : 1 = 0; // 0x0003
	UPROPERTY()
	uint8 IsBool : 1 = 0; // 0x0003
	UPROPERTY()
	uint8 IsNumber : 1 = 0; // 0x0003
	UPROPERTY()
	uint8 BoolValue : 1 = 0; // 0x0003
	UPROPERTY()
	uint8 IsString : 1 = 0; // 0x0003
	UPROPERTY()
	uint8 IsLuaRef : 1 = 0; // 0x0003
	UPROPERTY()
	FString LogText; // 0x0008
	UPROPERTY()
	float NumberValue = 0.f; // 0x0018
};

// size 0x20
USTRUCT(BlueprintType)
struct LUAU_API FShareableCallStack
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<uint8> ContextStackData; // 0x0000
	UPROPERTY()
	TArray<FLuaCallEntry> Entries; // 0x0010
};

// size 0x78
USTRUCT(BlueprintType)
struct LUAU_API FSharableLogBunch
{
	GENERATED_BODY()

	UPROPERTY()
	uint64 StartingLogIndex = 0; // 0x0000
	UPROPERTY()
	TArray<FShareableCallStack> CallStacks; // 0x0008
	UPROPERTY()
	TArray<FSharableLogEntry> LogEntries; // 0x0018
};

// size 0x28
USTRUCT(BlueprintType)
struct LUAU_API FShareableLuauRefEntry
{
	GENERATED_BODY()

	UPROPERTY()
	uint8 LuauType = 0; // 0x0000
	UPROPERTY()
	uint8 BoolValue : 1; // 0x0001
	UPROPERTY()
	uint32 ActiveReferenceID = 0; // 0x0004
	UPROPERTY()
	FString LogText; // 0x0008
	UPROPERTY()
	float NumberValue = 0.f; // 0x0018
	UPROPERTY()
	uint64 InactiveReferenceID = 0; // 0x0020
};

// size 0x20
USTRUCT(BlueprintType)
struct LUAU_API FShareableLuauRefTableEntry
{
	GENERATED_BODY()

	UPROPERTY()
	float KeyNumberValue = 0.f; // 0x0000
	UPROPERTY()
	FString KeyStringValue; // 0x0008
	UPROPERTY()
	uint32 KeyRefIndex = 0; // 0x0018
	UPROPERTY()
	uint32 ValueRef = 0; // 0x001C
};

// size 0x18
USTRUCT(BlueprintType)
struct LUAU_API FShareableLuauRefTableData
{
	GENERATED_BODY()

	UPROPERTY()
	uint32 ActiveIndex = 0; // 0x0000
	UPROPERTY()
	TArray<FShareableLuauRefTableEntry> Entries; // 0x0008
};

// size 0x20
USTRUCT(BlueprintType)
struct LUAU_API FSharableLuauLogRefBunch
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FShareableLuauRefEntry> RefEntries; // 0x0000
	UPROPERTY()
	TArray<FShareableLuauRefTableData> TableEntries; // 0x0010
};

// size 0xC
USTRUCT(BlueprintType)
struct LUAU_API FTableDataRequest
{
	GENERATED_BODY()

	UPROPERTY()
	int32 MaxProperties = 0; // 0x0000
	UPROPERTY()
	TOptional<int32> TargetIndex; // 0x0004
};

