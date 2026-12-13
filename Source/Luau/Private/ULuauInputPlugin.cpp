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

// ILuauPlugin slot 2 (PreScriptLoad), 0x1446836d0 (entered through the +0xA8 sub-object; this = component)
void ULuauInputPlugin::PreScriptLoad(ScriptInfo& Context)
{
	// The script environment gets its own "Input" table whose __index is the global Input table.
	lua_State* L = Context.Env.L;
	if (L == nullptr || Context.Env.Ref == -1 || !lua_checkstack(L, 4))
	{
		return;
	}
	lua_rawgeti(L, LUA_REGISTRYINDEX, Context.Env.Ref);
	lua_createtable(L, 0, 0);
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
