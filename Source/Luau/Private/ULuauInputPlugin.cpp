// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1446346c0): cited-game function CHANGED since CL 22284 (0x1445d5470); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144656050): cited-game function CHANGED since CL 22284 (0x1445f1e90); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144666ee0): cited-game function CHANGED since CL 22284 (0x1446007b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446918b0): owned function CHANGED since CL 22284 (0x144620d30); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x144620d48); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x144620d55); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x144620d71); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x144620d79); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x144620e1f); re-reconstruct from the 31419 binary
// NOTE: ctor 0x1446383c0, InitializeComponent 0x14467daf0, TickComponent 0x1446918b0, the cached key lists 0x144679c40 /
//       0x144679930 and their filters 0x144656050 / 0x144655f50, BindLuauClasses 0x144666ee0 (global Input.Key / Input.Gamepad
//       tables of FKey values) and PreScriptLoad 0x1446836d0 (the script environment's Input).
// NOTE: dtor 0x14465cef0 is compiler-generated (vptr resets + UActorComponent dtor 0x1436f3890).
// NOTE: layout: UActorComponent 0xA8, ILuauPlugin vptr +0xA8, PlayerController +0xB0, sizeof 0xB8 (asserted below).
// NOTE: identified: 0x143d31c30 = APlayerController::WasInputKeyJustPressed(FKey) and 0x143d31ce0 = WasInputKeyJustReleased
//       (both read PlayerInput at APlayerController+0x410); the DB names "APlayerController::WasInputKeyJust*" on their callees
//       are really UPlayerInput::WasJustPressed/WasJustReleased. 0x1413b2e20 = EKeys::GetKeyDetails, 0x1413b1f20 = EKeys::GetAllKeys,
//       0x1498e4c18/9e0/9e8 = EKeys::NAME_GamepadCategory/NAME_MouseCategory/NAME_KeyboardCategory, 0x1498e29f8 = EKeys::AnyKey,
//       0x1446382a0 = UWorld::GetSubsystem<ULuauVM>, 0x14370ddb0 = UActorComponent::InitializeComponent,
//       0x14371c670 = UActorComponent::TickComponent, ULuauVM +0x458 = its lua_State*.
#include "ULuauInputPlugin.h"
#include "ULuauScriptRunner.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerInput.h"
#include "InputCoreTypes.h"
#include "LuauBinding.h"
#include "ULuauVM.h"
THIRD_PARTY_INCLUDES_START
#include "lua.h"
THIRD_PARTY_INCLUDES_END

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(ULuauInputPlugin, PlayerController) == 0xB0, "ULuauInputPlugin::PlayerController +0xB0");
static_assert(sizeof(ULuauInputPlugin) == 0xB8, "ULuauInputPlugin shipping size is 0xB8");
#endif

// 0x144679c40: function-local static cache, filled once (when empty) from EKeys::GetAllKeys, returned by value.
// Used by TickComponent and BindLuauClasses.
static TArray<FKey> GetKeyboardKeys()
{
	static TArray<FKey> KeyboardKeys;
	if (KeyboardKeys.Num() == 0)
	{
		TArray<FKey> AllKeys;
		EKeys::GetAllKeys(AllKeys);
		// predicate 0x144656050 (takes the key by value): category Key, else Mouse; and not AnyKey
		KeyboardKeys = AllKeys.FilterByPredicate([](FKey Key)
		{
			return (EKeys::GetKeyDetails(Key)->GetMenuCategory() == EKeys::NAME_KeyboardCategory
					|| EKeys::GetKeyDetails(Key)->GetMenuCategory() == EKeys::NAME_MouseCategory)
				&& Key != EKeys::AnyKey;
		});
	}
	return KeyboardKeys;
}

// 0x144679930: same pattern, gamepad keys. Used by BindLuauClasses only.
static TArray<FKey> GetGamepadKeys()
{
	static TArray<FKey> GamepadKeys;
	if (GamepadKeys.Num() == 0)
	{
		TArray<FKey> AllKeys;
		EKeys::GetAllKeys(AllKeys);
		// predicate 0x144655f50 (by value): category Gamepad and not AnyKey
		GamepadKeys = AllKeys.FilterByPredicate([](FKey Key)
		{
			return EKeys::GetKeyDetails(Key)->GetMenuCategory() == EKeys::NAME_GamepadCategory
				&& Key != EKeys::AnyKey;
		});
	}
	return GamepadKeys;
}

// 0x1446383c0: PrimaryComponentTick.bCanEverTick (+0x42 |= 2), then bWantsInitializeComponent (+0x92 |= 0x80)
ULuauInputPlugin::ULuauInputPlugin()
{
	PrimaryComponentTick.bCanEverTick = true;
	bWantsInitializeComponent = true;
}

// slot 116, 0x14467daf0
void ULuauInputPlugin::InitializeComponent()
{
	Super::InitializeComponent();
	PlayerController = GetWorld()->GetFirstPlayerController();
}

// slot 121, 0x1446918b0
void ULuauInputPlugin::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// 0x144620d48[22284]..0x144620d55[22284]: shipping evaluates GetWorld() once and discards the result (an ensure()/verify() or an
	// unused local in the source; indistinguishable in shipping), then calls it again for the net-mode test.
	(void)GetWorld();
	// 0x144620d71[22284]..0x144620d79[22284]: InternalGetNetMode() == NM_ListenServer (2) skips the whole body.
	if (GetWorld()->GetNetMode() != NM_ListenServer)
	{
		for (FKey Key : GetKeyboardKeys())
		{
			// No null check on PlayerController in shipping.
			if (PlayerController->WasInputKeyJustPressed(Key))
			{
				// Shipping copies Key for the event before this lookup (0x144620e1f[22284]).
				if (ULuauScriptRunner* ScriptRunner = GetOwner()->FindComponentByClass<ULuauScriptRunner>())
				{
					ScriptRunner->CallScriptEvent("OnKeyDown", Key); // 0x1446346c0
				}
			}
			else if (PlayerController->WasInputKeyJustReleased(Key))
			{
				if (ULuauScriptRunner* ScriptRunner = GetOwner()->FindComponentByClass<ULuauScriptRunner>())
				{
					ScriptRunner->CallScriptEvent("OnKeyUp", Key);
				}
			}
		}
	}
}

// The per-script Input functions (CL 31419, registered by 0x144633500 through the binding functor 0x144695a70; each closure carries the
// plugin as its upvalue). Every query answers false / zero on a listen server and logs (LogTemp, Warning) without a player controller.
namespace
{
	ULuauInputPlugin* GetInputPlugin(lua_State* L)
	{
		return static_cast<ULuauInputPlugin*>(lua_touserdata(L, lua_upvalueindex(1)));
	}

	FKey GetKeyArg(lua_State* L)
	{
		FKey Key;
		LuauBinding::ToStruct(L, 1, FKey::StaticStruct(), &Key); // 0x144643690
		return Key;
	}

	bool IsListenServer(const ULuauInputPlugin* Plugin)
	{
		return Plugin->GetWorld()->GetNetMode() == NM_ListenServer; // 0x14402cf90
	}

	// getKey 0x14463ee40 -> 0x144653c00 (LuauInputPlugin.cpp:61)
	int InputGetKey(lua_State* L)
	{
		ULuauInputPlugin* Plugin = GetInputPlugin(L);
		const FKey Key = GetKeyArg(L);
		bool bResult = false;
		if (!IsListenServer(Plugin))
		{
			if (Plugin->PlayerController == nullptr)
			{
				UE_LOG(LogTemp, Warning, TEXT("Attempting to get input for lua wihtout a playercontroller!"));
			}
			else
			{
				bResult = Plugin->PlayerController->IsInputKeyDown(Key); // 0x143d1a6d0
			}
		}
		lua_pushboolean(L, bResult); // 0x14469a910
		return 1;
	}

	// getKeyDown 0x14463f720 -> 0x1446571d0 (LuauInputPlugin.cpp:75)
	int InputGetKeyDown(lua_State* L)
	{
		ULuauInputPlugin* Plugin = GetInputPlugin(L);
		const FKey Key = GetKeyArg(L);
		bool bResult = false;
		if (!IsListenServer(Plugin))
		{
			if (Plugin->PlayerController == nullptr)
			{
				UE_LOG(LogTemp, Warning, TEXT("Attempting to get input for lua wihtout a playercontroller!"));
			}
			else
			{
				bResult = Plugin->PlayerController->WasInputKeyJustPressed(Key); // 0x143d31c30
			}
		}
		lua_pushboolean(L, bResult);
		return 1;
	}

	// getKeyUp 0x144640160 -> 0x1446584f0 (LuauInputPlugin.cpp:89)
	int InputGetKeyUp(lua_State* L)
	{
		ULuauInputPlugin* Plugin = GetInputPlugin(L);
		const FKey Key = GetKeyArg(L);
		bool bResult = false;
		if (!IsListenServer(Plugin))
		{
			if (Plugin->PlayerController == nullptr)
			{
				UE_LOG(LogTemp, Warning, TEXT("Attempting to get input for lua wihtout a playercontroller!"));
			}
			else
			{
				bResult = Plugin->PlayerController->WasInputKeyJustReleased(Key); // 0x143d31ce0
			}
		}
		lua_pushboolean(L, bResult);
		return 1;
	}

	// getMouseDelta 0x144640c10 -> 0x14463c650 (LuauInputPlugin.cpp:142): a Vector2. Shipping leaves the value uninitialised when
	// there is no player controller; zero here.
	int InputGetMouseDelta(lua_State* L)
	{
		ULuauInputPlugin* Plugin = GetInputPlugin(L);
		float X = 0.f;
		float Y = 0.f;
		if (!IsListenServer(Plugin)) // listen server: the zero vector 0x1495cc200
		{
			if (Plugin->PlayerController == nullptr)
			{
				UE_LOG(LogTemp, Warning, TEXT("Attempting to get input for lua wihtout a playercontroller!"));
			}
			else
			{
				Plugin->PlayerController->GetInputMouseDelta(X, Y); // 0x143d15440
			}
		}
		LuauBinding::PushVector2(L, FVector2D(X, Y));
		return 1;
	}

	// getAnalog 0x144641610 -> 0x14463c9f0 -> 0x144678c80 (LuauInputPlugin.cpp:119 / :124): the key's axis value.
	int InputGetAnalog(lua_State* L)
	{
		ULuauInputPlugin* Plugin = GetInputPlugin(L);
		const FKey Key = GetKeyArg(L);
		float Value = 0.f;
		if (!IsListenServer(Plugin))
		{
			if (Plugin->PlayerController == nullptr)
			{
				UE_LOG(LogTemp, Warning, TEXT("Attempting to get input for lua without a playercontroller!"));
			}
			else if (!IsValid(Plugin->PlayerController->PlayerInput)) // +0x418
			{
				UE_LOG(LogTemp, Warning, TEXT("Attempting to get input for lua without a valid PlayerInput!"));
			}
			else
			{
				Value = Plugin->PlayerController->PlayerInput->GetKeyValue(Key); // 0x143ff4260
			}
		}
		lua_pushnumber(L, Value); // 0x14469a1e0
		return 1;
	}
}

// ILuauPlugin slot 2 (PreScriptLoad), CL 31419 0x1446836d0 (entered through the +0xA8 sub-object; this = component)
void ULuauInputPlugin::PreScriptLoad(ScriptInfo& Context)
{
	// The script environment gets its own Input table holding the query functions above (0x14465d430 with functor 0x1480d3de0),
	// whose __index is the global Input table (Key / Gamepad).
	lua_State* L = Context.Env.L;
	if (L == nullptr || Context.Env.Ref == -1 || !lua_checkstack(L, 4))
	{
		return;
	}
	lua_rawgeti(L, LUA_REGISTRYINDEX, Context.Env.Ref);
	lua_createtable(L, 0, 5);
	static const struct { const char* Name; lua_CFunction Function; } Functions[] =
	{
		{ "getKey", &InputGetKey },
		{ "getKeyDown", &InputGetKeyDown },
		{ "getKeyUp", &InputGetKeyUp },
		{ "getMouseDelta", &InputGetMouseDelta },
		{ "getAnalog", &InputGetAnalog },
	};
	for (const auto& Function : Functions)
	{
		lua_pushlightuserdata(L, this);
		lua_pushcclosure(L, Function.Function, Function.Name, 1);
		lua_setfield(L, -2, Function.Name);
	}
	lua_createtable(L, 0, 1);
	lua_getglobal(L, "Input");
	lua_setfield(L, -2, "__index");
	lua_setmetatable(L, -2);
	lua_setfield(L, -2, "Input");
	lua_pop(L, 1);
}

// native thunk 0x144696d10, impl 0x144666ee0
void ULuauInputPlugin::BindLuauClasses(ULuauVM* luauVM)
{
	lua_State* L = luauVM != nullptr ? luauVM->GetLuaState() : nullptr;
	if (L == nullptr)
	{
		return;
	}
	// _G.Input = { Key = { <KeyName> = FKey ... }, Gamepad = { <Name without "Gamepad_"> = FKey ... } }
	lua_createtable(L, 0, 2);
	lua_createtable(L, 0, 0);
	for (FKey Key : GetKeyboardKeys())
	{
		const FString KeyName = Key.ToString(); // 0x1411f7df0
		LuauBinding::PushStruct(L, FKey::StaticStruct(), &Key);
		lua_setfield(L, -2, TCHAR_TO_UTF8(*KeyName));
	}
	lua_setfield(L, -2, "Key");
	lua_createtable(L, 0, 0);
	for (FKey Key : GetGamepadKeys())
	{
		const FString FieldName = Key.ToString().Replace(TEXT("Gamepad_"), TEXT("")); // 0x140fdb1c0, IgnoreCase
		LuauBinding::PushStruct(L, FKey::StaticStruct(), &Key);
		lua_setfield(L, -2, TCHAR_TO_UTF8(*FieldName));
	}
	lua_setfield(L, -2, "Gamepad");
	lua_setglobal(L, "Input");
}
