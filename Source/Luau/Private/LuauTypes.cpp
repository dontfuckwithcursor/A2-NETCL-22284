// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1445c7530); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14466f380): cited-game function CHANGED since CL 22284 (0x144608010); re-reconstruct from the 31419 binary
// NOTE: FLuaRef runtime (Luau registry references). Construct 0x1445c7530[22284], copy (inlined, e.g. 0x144624e6b[22284]), move (0x14466f380),
// NOTE:   Copy 0x1446277d0, Destruct 0x14464ebc0, Release 0x144673180. Every counted lua_ref is ++GLuaRefCount and every counted
// NOTE:   lua_unref is --GLuaRefCount; releases are skipped while L is in GClosedLuaStates. Shipping's discarded lua_gettop calls
// NOTE:   (no side effects) are omitted. FLuaCallable/FLuaTable add nothing.
#include "LuauTypes.h"
#include "UTypeContainer.h"
THIRD_PARTY_INCLUDES_START
#include "lua.h"
THIRD_PARTY_INCLUDES_END

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(FLuaRef, TypeContainer) == 0x00, "FLuaRef::TypeContainer +0x00");
static_assert(STRUCT_OFFSET(FLuaRef, L) == 0x08, "FLuaRef::L +0x08");
static_assert(STRUCT_OFFSET(FLuaRef, Unknown10) == 0x10, "FLuaRef::Unknown10 +0x10");
static_assert(STRUCT_OFFSET(FLuaRef, Ref) == 0x18, "FLuaRef::Ref +0x18");
static_assert(sizeof(FLuaRef) == 0x20, "FLuaRef shipping size is 0x20");
static_assert(sizeof(FLuaCallable) == 0x20, "FLuaCallable shipping size is 0x20");
static_assert(sizeof(FLuaTable) == 0x20, "FLuaTable shipping size is 0x20");
#endif

// 0x1445c7530[22284]
FLuaRef::FLuaRef()
	: TypeContainer(nullptr)
{
}

FLuaRef::FLuaRef(const FLuaRef& Other)
	: TypeContainer(Other.TypeContainer)
	, L(Other.L)
	, Unknown10(0)
	, Ref(Other.Ref)
{
	if (L != nullptr)
	{
		lua_rawgeti(L, LUA_REGISTRYINDEX, Ref); // 0x146ec4100
		++GLuaRefCount;
		Ref = lua_ref(L, -1); // 0x146ec5210
		lua_settop(L, -2);
	}
}

FLuaRef::FLuaRef(FLuaRef&& Other)
	: TypeContainer(Other.TypeContainer)
	, L(Other.L)
	, Unknown10(0)
	, Ref(Other.Ref)
{
	if (Other.L != nullptr)
	{
		Other.L = nullptr;
		Other.Ref = -1;
	}
}

// inlined in 0x1446277d0
FLuaRef& FLuaRef::operator=(const FLuaRef& Other)
{
	if (this != &Other && Other.L != nullptr)
	{
		Release();
		L = Other.L;
		TypeContainer = Other.TypeContainer;
		lua_rawgeti(L, LUA_REGISTRYINDEX, Other.Ref);
		++GLuaRefCount;
		Ref = lua_ref(L, -1);
		lua_settop(L, -2);
	}
	return *this;
}

// 0x14464ebc0
FLuaRef::~FLuaRef()
{
	if (L == nullptr || Ref == -1)
	{
		return;
	}
	if (GClosedLuaStates.Contains(L))
	{
		return;
	}
	lua_unref(L, Ref); // 0x146ec8010
	--GLuaRefCount;
	Ref = -1;
}

// 0x144673180
void FLuaRef::Release()
{
	if (Ref != -1 && L != nullptr && !GClosedLuaStates.Contains(L))
	{
		lua_unref(L, Ref);
		--GLuaRefCount;
		Ref = -1;
	}
}

void FLuaRef::Push(lua_State* Target) const
{
	lua_State* State = Target != nullptr ? Target : L;
	if (State == nullptr)
	{
		return;
	}
	if (L != nullptr && Ref != -1)
	{
		lua_rawgeti(State, LUA_REGISTRYINDEX, Ref);
	}
	else
	{
		lua_pushnil(State);
	}
}

bool FLuaRef::IsValid() const
{
	return L != nullptr && Ref != -1;
}

FLuaRef FLuaRef::FromStack(lua_State* State, int Index, UTypeContainer* Container)
{
	FLuaRef Result;
	Result.TypeContainer = Container;
	// the registry is shared by every thread of the VM: keep the main thread, which outlives coroutines
	Result.L = lua_mainthread(State);
	lua_pushvalue(State, Index);
	++GLuaRefCount;
	Result.Ref = lua_ref(State, -1);
	lua_settop(State, -2);
	return Result;
}
