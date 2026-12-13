// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1446b9ff0): cited-game function CHANGED since CL 22284 (0x14463fe20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446bdc30): cited-game function CHANGED since CL 22284 (0x1446443b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14540df20): owned function CHANGED since CL 22284 (0x145391110); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453a4110); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453fe2a0): owned function CHANGED since CL 22284 (0x1453a88e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144756fc0): owned function CHANGED since CL 22284 (0x1453aedb0); re-reconstruct from the 31419 binary
// NOTE: Done: control flow of LuaEnable (0x145446040), LuaDisable (0x145445f90), BindLuauClasses (0x145438700).
// NOTE: Done (pass 2): the "isEnabled" game-data writes (ULuauBehavior::SetGameDataBool) and the game-virtual overrides:
// NOTE:   slot 195 0x144756fc0: reads Luau field "isEnabled" (+0x288); if it differs from isEnabled, stores it and broadcasts
// NOTE:     BlueprintOnEnabled (true) / BlueprintOnDisabled (false);
// NOTE:   slot 199 0x14540df20: Super thunk; slots 202 0x1453a4110[22284] / 203 0x1453fe2a0: "Properties" schema builders (shared bodies)
// NOTE:     that also reference "onCooldown" / "buttonText".
#include "UToggleableComponent.h"
#include "A2LuauClasses.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"

// native thunk 0x1453a7560, impl 0x145438700
void UToggleableComponent::BindLuauClasses(ULuauVM* luauVM)
{
	// 0x145438700: the class table _G.Toggleable (LuaBridge beginClass; its members come from reflection here)
	if (lua_State* L = A2LuauClasses::StateOf(luauVM))
	{
		LuauBinding::EnsureGlobalClassTable(L, "Toggleable");
	}
}

// native thunk 0x1453aab50, impl 0x145445f90
void UToggleableComponent::LuaDisable()
{
	SetGameDataBool(FName("isEnabled"), false); // +0x288, 0x1446b9ff0 + 0x1446bdc30
}

// native thunk 0x1453aab70, impl 0x145446040
void UToggleableComponent::LuaEnable()
{
	SetGameDataBool(FName("isEnabled"), true); // +0x288, 0x1446b9ff0 + 0x1446bdc30
}

// slot 195, 0x144756fc0 (no Super call): mirrors the game-data "isEnabled" flag and fires the matching Blueprint event on a change.
// The leaf is read without an IsSet check, as in shipping.
void UToggleableComponent::LuauSlot195_OnGameDataChanged()
{
	TOptional<FNetVarRef> EnabledRef = GameDataRef.FindLeaf(FName("isEnabled"), false); // +0x288, 0x1446b9ff0
	const FNetVarId& Id = EnabledRef.GetValue().Id;
	const bool bNewEnabled = static_cast<FNetworkedBool*>((Id.Local.PoolSelect == 0 ? Id.StoreData->Records0 : Id.StoreData->Records1).GetData()[Id.Local.Index]->Node)->Value; // node +0x38
	EnabledRef.Reset();
	if (bNewEnabled != isEnabled) // +0x479
	{
		isEnabled = bNewEnabled;
		if (bNewEnabled)
		{
			BlueprintOnEnabled.Broadcast();  // +0x490
		}
		else
		{
			BlueprintOnDisabled.Broadcast(); // +0x480
		}
	}
}

// slot 203, 0x1453fe2a0: the "default__isEnabled" bool default (Malloc 0x40, type 2) = DefaultEnabledValue (+0x478).
void UToggleableComponent::LuauSlot203_BuildDefaults(FNetworkedObject* Defaults)
{
	FNetworkedBool* EnabledNode = new FNetworkedBool(FName("default__isEnabled"), DefaultEnabledValue);
	NetVarTrackBoolAllocation(EnabledNode); // 0x1446c1aa0
	const int32 Index = Defaults->Children.Add(FNetVarNodePtr(EnabledNode));
	Defaults->ChildIndices.Add(EnabledNode->Name, Index);
}

// ctor 0x145430260 (shipping; ULuauBehavior() 0x144748860 first)
UToggleableComponent::UToggleableComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= ~2
	ComponentName = FString("toggleable"); // +0x360
	DefaultEnabledValue = true; // +0x478 (word 1: +0x478 = 1, isEnabled +0x479 = 0)
	// NOTE: shipping also sets float +0x4A0 = -1.0f (not modelled as a member).
}
