// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x144666500): cited-game function CHANGED since CL 22284 (0x1445ffee0); re-reconstruct from the 31419 binary
// NOTE: BindLuauClasses_Implementation 0x144666500 registers the value types Transform / Color / LinearColor / DateTime on the
// NOTE:   VM (LuauValueTypes.cpp). PreScriptLoad 0x144683650 (ILuauPlugin slot 2) adds `getFileName()` (0x14463ed00, returns the
// NOTE:   script's name) to the script environment through the namespace helper 0x14465d430.
#include "UBasePlugin.h"
#include "LuauBinding.h"
#include "ULuauScriptRunner.h"
#include "ULuauVM.h"
THIRD_PARTY_INCLUDES_START
#include "lua.h"
THIRD_PARTY_INCLUDES_END

// native thunk 0x144696c90 -> 0x144666500
void UBasePlugin::BindLuauClasses(ULuauVM* luauVM)
{
	if (luauVM != nullptr && luauVM->GetLuaState() != nullptr)
	{
		LuauBinding::RegisterBasePluginTypes(luauVM->GetLuaState());
	}
}

// ILuauPlugin slot 2, 0x144683650
void UBasePlugin::PreScriptLoad(ScriptInfo& Context)
{
	lua_State* L = Context.Env.L;
	if (L == nullptr || Context.Env.Ref == -1)
	{
		return;
	}
	lua_rawgeti(L, LUA_REGISTRYINDEX, Context.Env.Ref);
	lua_pushstring(L, TCHAR_TO_UTF8(*Context.Name));
	lua_pushcclosure(L, [](lua_State* S) -> int
	{
		lua_pushvalue(S, lua_upvalueindex(1));
		return 1;
	}, "getFileName", 1);
	lua_setfield(L, -2, "getFileName");
	lua_pop(L, 1);
}
