// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14540df20): owned function CHANGED since CL 22284 (0x145391110); re-reconstruct from the 31419 binary
#include "UNetVarModifierComponent.h"
#include "A2LuauClasses.h"

// native thunk 0x145384710
// impl 0x1453ee930
void UNetVarModifierComponent::BindLuauClasses(ULuauVM* luauVM)
{
	// 0x1453ee930: the class table _G.NetVarModifier (LuaBridge beginClass; its members come from reflection here)
	if (lua_State* L = A2LuauClasses::StateOf(luauVM))
	{
		LuauBinding::EnsureGlobalClassTable(L, "NetVarModifier");
	}
}

// ctor 0x1453e39c0 (shipping; ULuauBehavior() 0x144748860 first)
UNetVarModifierComponent::UNetVarModifierComponent()
{
	ComponentName = FString("netVarModifier"); // +0x360
}
