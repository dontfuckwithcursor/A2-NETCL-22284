// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1445cab70); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1445cac50); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144638630): owned function CHANGED since CL 22284 (0x1445d7ae0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1445db020); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1445db3b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1445de2d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1445df170); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14551c150): cited-game function CHANGED since CL 22284 (0x1445dfd30); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1445dfd90); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1445e09a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1445e2530); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144646340): cited-game function CHANGED since CL 22284 (0x1445e59c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1445ebb40); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144657340): cited-game function CHANGED since CL 22284 (0x1445f0c90); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1445f74d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1445f7ae0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1445ffba0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1445ffe40); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144603110); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x144608290); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144609a40); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446105e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x144610ea0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446141d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144614390); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144619d10); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14461a0d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14461a510); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14461b320); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14461b590); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14461bd50); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144620890); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144620c90); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144694e30): cited-game function CHANGED since CL 22284 (0x144623390); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144625a60); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: ULuauVM on Luau 0.638 (ThirdParty/LuauLib). lua_* map: 0x146e3cf60[22284] luaL_openlibs, 0x146ebf140 luaL_sandbox,
// NOTE:   0x146ebf220 luaL_sandboxthread, 0x146e3d3c0[22284] lua_close, 0x146ebf7a0 lua_newstate, 0x146e3e410[22284] lua_callbacks,
// NOTE:   0x146ec2c20 lua_pcall, 0x146ec2ec0 lua_pushcclosurek, 0x146e411b0[22284] luau_load, 0x146e1d470[22284] luau_compile. Shipping's discarded
// NOTE:   lua_gettop / lua_type / lua_topointer calls (no side effects) are omitted. The script message log at +0x460 (FLuauScriptLog)
// NOTE:   is implemented in LuauScriptLog.cpp.
#include "ULuauVM.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "HAL/UnrealMemory.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "UObject/UObjectIterator.h"
#include "ULuauPlugin.h"
#include "ULuauScriptRunner.h"
#include "UTypeContainer.h"
#include "UUnrealLuaBridge.h"
#include "ULuauClock.h"
#include "LuauBinding.h"
THIRD_PARTY_INCLUDES_START
#include "lua.h"
#include "lualib.h"
#include "luacode.h"
THIRD_PARTY_INCLUDES_END

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(ULuauVM, InterruptCountHistory) == 0x-8, "ULuauVM::InterruptCountHistory +0x-8");
static_assert(STRUCT_OFFSET(ULuauVM, InterruptCountHistoryIndex) == 0x3F8, "ULuauVM::InterruptCountHistoryIndex +0x3F8");
static_assert(STRUCT_OFFSET(ULuauVM, bCountedOnLuaBridge) == 0x3FC, "ULuauVM::bCountedOnLuaBridge +0x3FC");
static_assert(STRUCT_OFFSET(ULuauVM, ScriptRunners) == 0x400, "ULuauVM::ScriptRunners +0x400");
static_assert(STRUCT_OFFSET(ULuauVM, L) == 0x410, "ULuauVM::L +0x410");
static_assert(STRUCT_OFFSET(ULuauVM, ScriptLog) == 0x418, "ULuauVM::ScriptLog +0x418");
static_assert(STRUCT_OFFSET(ULuauVM, bUnknown620) == 0x5D8, "ULuauVM::bUnknown620 +0x5D8");
static_assert(STRUCT_OFFSET(ULuauVM, bStepGCOnTick) == 0x5D9, "ULuauVM::bStepGCOnTick +0x5D9");
static_assert(sizeof(ULuauVM) == 0x5E0, "ULuauVM shipping size is 0x5E0");
#endif

// Luau runtime globals declared in LuauRuntime.h (0x14968c840, 0x149d22b7c, 0x149c07da0[22284]). Their original TU is unknown;
// they live here so the module needs no new .cpp file.
TSet<lua_State*> GClosedLuaStates;
int32 GLuaRefCount = 0;
TArray<FLuauScriptCallFrame> GLuauScriptCallStack;
static_assert(sizeof(FLuauScriptCallFrame) == 0x18, "FLuauScriptCallFrame shipping element size is 0x18");

// 0x149d22d28 / 0x149d22d2c: operation counter of LuauInterrupt and its "Lua disabled" latch.
static int32 GLuauInterruptCount = 0;
static bool GLuauDisabledByInterrupt = false;

// 0x144678bb0: GEngine->GetEngineSubsystem<UUnrealLuaBridge>(). Every caller passes GetWorld() (0x143f71200) first; the
// argument is unused and dropped from the callee, but the GetWorld() calls remain in shipping.
static UUnrealLuaBridge* GetLuaBridge(UWorld* /*World*/)
{
	return GEngine->GetEngineSubsystem<UUnrealLuaBridge>();
}

DEFINE_LOG_CATEGORY(LogLuau); // shipping category global 0x149d22c48 (declared in LuauRuntime.h)

namespace A2Luau
{
	// LuaBridge-style lambda trampoline: upvalue 1 is a userdata holding the owning ULuauVM (Align8 pointer).
	ULuauVM* GetUpvalueVM(lua_State* State)
	{
		void* Data = lua_touserdata(State, lua_upvalueindex(1)); // 0x146ec7bd0
		return Data != nullptr ? *static_cast<ULuauVM**>(Data) : nullptr;
	}

	FString ToFString(lua_State* State, int Index)
	{
		size_t Length = 0;
		const char* Text = luaL_tolstring(State, Index, &Length); // 0x14469b170 (std::string conversion)
		FString Result = Text != nullptr ? FString(UTF8_TO_TCHAR(Text)) : FString();
		lua_pop(State, 1);
		return Result;
	}

	// 0x1445cab70[22284] -> 0x144657340: spawn(fn, ...) runs fn on a new thread right away (errors are logged, not raised).
	int Spawn(lua_State* State)
	{
		const int ArgCount = lua_gettop(State);
		if (ArgCount < 1)
		{
			return 0;
		}
		// spawn(thread, ...) resumes an existing coroutine (Promise.luau resumes awaiting threads this way);
		// spawn(fn, ...) runs fn on a new thread.
		lua_State* Thread = lua_tothread(State, 1);
		int ThreadRef = LUA_NOREF;
		if (Thread == nullptr)
		{
			if (lua_type(State, 1) != LUA_TFUNCTION)
			{
				luaL_typeerrorL(State, 1, "function or thread");
			}
			Thread = lua_newthread(State); // 0x146f3cc70
			++GLuaRefCount;
			ThreadRef = lua_ref(State, -1);
			lua_pop(State, 1);
			lua_xpush(State, Thread, 1);
		}
		else if (lua_status(Thread) != LUA_YIELD && lua_status(Thread) != LUA_OK)
		{
			return 0;
		}
		for (int Arg = 2; Arg <= ArgCount; ++Arg)
		{
			lua_xpush(State, Thread, Arg);
		}
		const int Status = lua_resume(Thread, State, ArgCount - 1); // 0x146f404c0
		if (Status != LUA_OK && Status != LUA_YIELD)
		{
			UE_LOG(LogLuau, Error, TEXT("spawn: %s"), *ToFString(Thread, -1));
		}
		if (ThreadRef != LUA_NOREF && !GClosedLuaStates.Contains(State))
		{
			lua_unref(State, ThreadRef);
			--GLuaRefCount;
		}
		lua_pushthread(Thread);
		lua_xmove(Thread, State, 1);
		return 1;
	}

	// 0x1445cac50[22284]: debuglog(value)
	int DebugLog(lua_State* State)
	{
		UE_LOG(LogLuau, Display, TEXT("[Global]: %s"), *ToFString(State, 1)); // LuauVM.cpp:188
		return 0;
	}

	// 0x1445dfd90[22284] -> 0x1445db020[22284] (Warning, severity 2) / 0x1445e09a0[22284] -> 0x1445db3b0[22284] (Error, severity 3): Logging.warn(source, value) /
	// Logging.error(source, value). The arguments are decoded by 0x1445e2530[22284] (a registry reference to argument 2, then argument 1 as
	// an FString). Logged as "[Global: <source>]: <tostring(value)>" and added to the VM's script log under the runner-less source.
	int LogMessage(lua_State* State, ELuauScriptLogSeverity Severity)
	{
		ULuauVM* VM = GetUpvalueVM(State);
		FLuauBridgeRef Value;
		Value.L = State;
		if (lua_checkstack(State, 1))
		{
			lua_pushvalue(State, 2);
			Value.Ref = lua_ref(State, -1);
			lua_pop(State, 1);
		}
		if (!lua_isstring(State, 1)) // 0x144625a60[22284] (Stack<FString>::get)
		{
			luaL_error(State, "Error decoding argument #%d: %s", 1, "string expected"); // 0x14469aaf0, does not return
		}
		const FString Source = UTF8_TO_TCHAR(lua_tostring(State, 1));
		lua_rawgeti(State, LUA_REGISTRYINDEX, Value.Ref);
		const FString Text = LuauBinding::ToDisplayString(State, -1); // 0x14469b170
		lua_pop(State, 1);
		if (Severity == ELuauScriptLogSeverity::Warning)
		{
			UE_LOG(LogLuau, Warning, TEXT("[Global: %s]: %s"), *Source, *Text);
		}
		else
		{
			UE_LOG(LogLuau, Error, TEXT("[Global: %s]: %s"), *Source, *Text); // LuauVM.cpp:199
		}
		if (VM != nullptr) // shipping uses the upvalue unchecked
		{
			FLuauScriptLogSource* LogSource = VM->ScriptLog.FindOrAddSource(nullptr, Source); // +0x460, 0x144609a40[22284]
			VM->ScriptLog.AddValue(LogSource, (uint8)Severity, Value);                     // 0x144614390[22284]
		}
		return 0;
	}
	int Warn(lua_State* State) { return LogMessage(State, ELuauScriptLogSeverity::Warning); }
	int Error(lua_State* State) { return LogMessage(State, ELuauScriptLogSeverity::Error); }

	// addFunction: a closure whose upvalue 1 is a userdata holding the VM pointer, stored at Table[Name].
	void AddVMFunction(lua_State* State, int TableIndex, const char* Name, lua_CFunction Function, ULuauVM* VM)
	{
		const int Table = lua_absindex(State, TableIndex);
		void* Holder = lua_newuserdatadtor(State, sizeof(ULuauVM*), [](void*) {}); // 0x146ec25c0, empty dtor 0x140faad80
		*static_cast<ULuauVM**>(Holder) = VM;
		lua_pushcclosurek(State, Function, Name, 1, nullptr); // 0x146ec2ec0
		lua_setfield(State, Table, Name);
	}

	void SetGlobalFunction(lua_State* State, const char* Name, lua_CFunction Function)
	{
		lua_pushcclosurek(State, Function, Name, 0, nullptr);
		lua_setfield(State, LUA_GLOBALSINDEX, Name);
	}
}

// ctor 0x144638630
ULuauVM::ULuauVM()
{
	// shipping order: +0x444 = false, vftables, ScriptRunners = {}, L, +0x460 init (0x144646340), +0x620/+0x621 = true.
	L = lua_newstate(&ULuauVM::LuauAlloc, nullptr); // 0x146ebf7a0
}

// slot 0, 0x1445f74d0[22284] (compiler-generated in shipping: member dtors in reverse order)
ULuauVM::~ULuauVM()
{
	// ScriptLog (shipping 0x1445ebb40[22284]) and ScriptRunners are freed by their own dtors.
}

// 0x1445ffe40[22284]
void* ULuauVM::LuauAlloc(void* /*UserData*/, void* Ptr, size_t /*OldSize*/, size_t NewSize)
{
	if (NewSize != 0)
	{
		return FMemory::Realloc(Ptr, NewSize, 0); // 0x141034280
	}
	FMemory::Free(Ptr);
	return nullptr;
}

// 0x14467e690
void ULuauVM::LuauInterrupt(lua_State* State, int /*GC*/)
{
	if (++GLuauInterruptCount > 1000000000)
	{
		if (GLuauDisabledByInterrupt)
		{
			luaL_error(State, "Lua is disabled due to infinite loop detection. You must restart the application."); // 0x1446993b0, does not return
		}
		GLuauDisabledByInterrupt = true;
		luaL_error(State, "Possible infinite loop detected (You exceeded 1 billion operations in a single frame. Calm down). Disabling Lua permanently. This is unrecoverable and you must restart the application"); // 0x1446993b0
	}
}

// slot 88, 0x144610ea0[22284]
void ULuauVM::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	// shipping: ((WorldType - 1) & 0xFD) == 0, one GetWorld() call
	const EWorldType::Type WorldType = GetWorld()->WorldType;
	if (WorldType == EWorldType::Game || WorldType == EWorldType::PIE)
	{
		++GetLuaBridge(GetWorld())->Unknown60; // UUnrealLuaBridge +0x60: number of Game/PIE ULuauVMs
		bCountedOnLuaBridge = true;
	}

	if (GetLuaBridge(GetWorld())->TypeContainer == nullptr)
	{
		return;
	}

	lua_State* State = L;
	luaL_openlibs(State); // 0x146e3cf60[22284]
	GetLuaBridge(GetWorld())->TypeContainer->WorldsByState.Emplace(L, GetWorld()); // TypeContainer +0x118 (0x14124c220)
	GClosedLuaStates.Remove(State);

	lua_Callbacks* Callbacks = lua_callbacks(State); // 0x146e3e410[22284]
	Callbacks->interrupt = &ULuauVM::LuauInterrupt; // 0x14467e690
	Callbacks->panic = [](lua_State*, int) {}; // empty 0x140faad80
	InterruptCountHistoryIndex = 0;

	// TObjectIterator<UClass> (GetObjectsOfClass(UClass::StaticClass(), .., true, RF_ClassDefaultObject, ..) 0x1413901b0,
	// null entries skipped).
	for (TObjectIterator<UClass> It; It; ++It)
	{
		UClass* Class = *It;
		if (Class->ImplementsInterface(ULuauPlugin::StaticClass()))
		{
			UFunction* BindFunction = Class->FindFunctionByName(FName("BindLuauClasses"), EIncludeSuperFlag::ExcludeSuper);
			if (BindFunction != nullptr && (BindFunction->FunctionFlags & FUNC_Static) != 0)
			{
				if (BindFunction->NumParms == 1)
				{
					struct { ULuauVM* luauVM; } Params{ this };
					Class->ProcessEvent(BindFunction, &Params);
				}
				else if (BindFunction->NumParms == 2)
				{
					struct { ULuauVM* luauVM; UWorld* World; } Params{ this, GetWorld() };
					Class->ProcessEvent(BindFunction, &Params);
				}
			}
		}
	}

	if (GetLuaBridge(GetWorld()) != nullptr)
	{
		GetLuaBridge(GetWorld())->RegisterTypesWithState(State); // 0x14467db30
	}

	BindEngineTypes();
	BindWorldDebugDraw();

	static const FString PromisePath = FPaths::Combine(FPaths::ProjectContentDir(), FString("Scripts/Lib/Promise.luau"));

	FString PromiseSource;
	FFileHelper::LoadFileToString(PromiseSource, *PromisePath);
	const FTCHARToUTF8 PromiseUtf8(*PromiseSource);
	size_t BytecodeSize = 0;
	char* Bytecode = luau_compile(PromiseUtf8.Get(), PromiseUtf8.Length(), nullptr, &BytecodeSize); // 0x146e1d470[22284]

	A2Luau::SetGlobalFunction(State, "spawn", &A2Luau::Spawn);       // 0x1445cab70[22284]
	A2Luau::SetGlobalFunction(State, "debuglog", &A2Luau::DebugLog); // 0x1445cac50[22284]

	// beginNamespace("Logging") on _G, addFunction "warn" (0x1445dfd90[22284]) / "error" (0x1445e09a0[22284]), endNamespace.
	lua_getfield(State, LUA_GLOBALSINDEX, "_G");
	lua_createtable(State, 0, 0);
	A2Luau::AddVMFunction(State, -1, "warn", &A2Luau::Warn, this);
	A2Luau::AddVMFunction(State, -1, "error", &A2Luau::Error, this);
	lua_setfield(State, -2, "Logging");
	// Deviation pending verification: club golf scripts call a global warn(); aliased to Logging.warn (shipping registration not located).
	A2Luau::AddVMFunction(State, -1, "warn", &A2Luau::Warn, this);
	lua_settop(State, -2);

	if (luau_load(State, "Promise.luau", Bytecode, BytecodeSize, 0) == 0) // 0x146e411b0[22284]
	{
		if (lua_pcall(State, 0, 1, 0) == LUA_OK) // 0x146ec2c20
		{
			lua_setfield(State, LUA_GLOBALSINDEX, "Promise");
		}
		else
		{
			UE_LOG(LogLuau, Error, TEXT("Promise.luau: %s"), UTF8_TO_TCHAR(lua_tostring(State, -1)));
			lua_settop(State, -2);
		}
	}
	else
	{
		UE_LOG(LogLuau, Error, TEXT("Promise.luau failed to load (%s): %s"), *PromisePath, UTF8_TO_TCHAR(lua_tostring(State, -1)));
		lua_settop(State, -2);
	}
	free(Bytecode); // shipping never frees it
	luaL_sandbox(State);       // 0x146ebf140
	luaL_sandboxthread(State); // 0x146ebf220
}

// slot 89, 0x144608290[22284]
void ULuauVM::Deinitialize()
{
	if (bCountedOnLuaBridge)
	{
		--GetLuaBridge(GetWorld())->Unknown60;
	}

	for (ULuauScriptRunner* Runner : ScriptRunners)
	{
		Runner->UnloadScripts(); // 0x144694e30
	}

	ULuauClock::ClearWorld(GetWorld());
	LuauBinding::OnStateClosing(L);
	lua_close(L); // 0x146e3d3c0[22284]
	GClosedLuaStates.Add(L);

	Super::Deinitialize();
}

// FTickableGameObject slot 0, 0x144620c90[22284]
void ULuauVM::Tick(float DeltaTime)
{
	// `this` is the FTickableGameObject subobject (+0x30) in shipping.
	++InterruptCountHistoryIndex;
	if (InterruptCountHistoryIndex >= 256)
	{
		InterruptCountHistoryIndex = 0;
	}
	InterruptCountHistory[InterruptCountHistoryIndex] = GLuauInterruptCount;
	GLuauInterruptCount = 0;

	Super::Tick(DeltaTime); // 0x140faad80 (empty)

	if (!GLuauDisabledByInterrupt)
	{
		ULuauClock::ProcessTimers(GetWorld(), DeltaTime); // 0x144620890[22284]
		if (bStepGCOnTick)
		{
			lua_gc(L, LUA_GCSTEP, 1000); // 0x146ec1150
		}
	}
}

// FTickableGameObject slot 4, 0x140fc6070
TStatId ULuauVM::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(ULuauVM, STATGROUP_Tickables);
}

namespace
{
	FColor DebugColor(lua_State* State, int First)
	{
		FLinearColor Color;
		if (LuauBinding::ToLinearColor(State, First, Color))
		{
			return Color.ToFColor(true);
		}
		return FLinearColor(float(luaL_optnumber(State, First, 1.0)), float(luaL_optnumber(State, First + 1, 0.0)),
			float(luaL_optnumber(State, First + 2, 0.0))).ToFColor(true);
	}

	// 0x1445de2d0[22284]: World.drawLine(start, end, r, g, b, thickness, duration)
	int DrawLine(lua_State* State)
	{
		ULuauVM* VM = A2Luau::GetUpvalueVM(State);
		FVector Start, End;
		if (VM == nullptr || !LuauBinding::ToVector(State, 1, Start) || !LuauBinding::ToVector(State, 2, End))
		{
			return 0;
		}
		const bool bColorObject = lua_type(State, 3) == LUA_TUSERDATA;
		const int After = bColorObject ? 4 : 6;
		DrawDebugLine(VM->GetWorld(), Start, End, DebugColor(State, 3), false, float(luaL_optnumber(State, After + 1, 0.0)), 0,
			float(luaL_optnumber(State, After, 1.0)));
		return 0;
	}

	// 0x1445df170[22284]: World.drawPoint(position, size, r, g, b, duration)
	int DrawPoint(lua_State* State)
	{
		ULuauVM* VM = A2Luau::GetUpvalueVM(State);
		FVector Position;
		if (VM == nullptr || !LuauBinding::ToVector(State, 1, Position))
		{
			return 0;
		}
		const bool bColorObject = lua_type(State, 3) == LUA_TUSERDATA;
		DrawDebugPoint(VM->GetWorld(), Position, float(luaL_optnumber(State, 2, 8.0)), DebugColor(State, 3), false,
			float(luaL_optnumber(State, bColorObject ? 4 : 6, 0.0)));
		return 0;
	}

	// 0x14551c150: World.clear() flushes the world's line batcher.
	int ClearDebug(lua_State* State)
	{
		if (ULuauVM* VM = A2Luau::GetUpvalueVM(State))
		{
			FlushDebugStrings(VM->GetWorld());
			FlushPersistentDebugLines(VM->GetWorld());
		}
		return 0;
	}
}

// 0x1445ffba0[22284]
void ULuauVM::BindWorldDebugDraw()
{
	lua_getfield(L, LUA_GLOBALSINDEX, "_G");
	lua_createtable(L, 0, 3);
	A2Luau::AddVMFunction(L, -1, "drawLine", &DrawLine, this);
	A2Luau::AddVMFunction(L, -1, "drawPoint", &DrawPoint, this);
	A2Luau::AddVMFunction(L, -1, "clear", &ClearDebug, this);
	lua_setfield(L, -2, "World");
	lua_pop(L, 1);
}
