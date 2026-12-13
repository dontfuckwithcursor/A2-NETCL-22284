// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 16 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: done: the search logic of GetLocalPlayer / GetPlayerByID / GetPlayerByName, plus ToJson.
// NOTE: The found FReplayPlayer (or nil) is pushed into the world's Luau VM (LuauBinding::PushStruct) and returned as a registry ref.
// NOTE: ToJson uses FJsonObjectConverter::UStructToJsonObjectString (0x141fad3b0).
// NOTE: Log category LogA2ReplaySystem (global 0x149d7c578), source Replays/ReplayFormat/FReplayFrame.cpp:252.
#include "UFReplayFrame_LuauAPI.h"
#include "A2LuauClasses.h"
#include "LuauBinding.h"
#include "ULuauVM.h"
#include "lua.h"
#include "Engine/World.h"
#include "JsonObjectConverter.h"
#include "A2ReplaySystemLog.h"


// Pushes a replay player into the world's Luau VM and returns a ref to it (nullptr = push nil).
static FLuaRef PushReplayPlayer(const UObject* WorldContext, const FReplayPlayer* Player)
{
	// 0x144678bb0: the world's VM state
	UWorld* World = WorldContext != nullptr ? WorldContext->GetWorld() : nullptr;
	ULuauVM* VM = World != nullptr ? World->GetSubsystem<ULuauVM>() : nullptr;
	lua_State* L = A2LuauClasses::StateOf(VM);
	if (L == nullptr)
	{
		return FLuaRef();
	}
	if (Player != nullptr)
	{
		LuauBinding::PushStruct(L, FReplayPlayer::StaticStruct(), Player); // copy 0x14536fc70 + push 0x1454e2440
	}
	else
	{
		lua_pushnil(L); // 0x144673b80
	}
	FLuaRef Result = FLuaRef::FromStack(L, -1);
	lua_settop(L, -2);
	return Result;
}

// native thunk 0x1453716a0, impl 0x1454f8460
FLuaRef UFReplayFrame_LuauAPI::GetLocalPlayer(FReplayFrame& Frame)
{
	for (const FReplayPlayer& Player : Frame.Players)
	{
		if (Player.bIsLocalPlayer)
		{
			return PushReplayPlayer(this, &Player);
		}
	}
	return PushReplayPlayer(this, nullptr);
}

// native thunk 0x1453717c0, impl 0x1454f8a80
FLuaRef UFReplayFrame_LuauAPI::GetPlayerByID(FReplayFrame& Frame, int32 Index)
{
	for (const FReplayPlayer& Player : Frame.Players)
	{
		if (Player.PlayerId == Index)
		{
			return PushReplayPlayer(this, &Player);
		}
	}
	return PushReplayPlayer(this, nullptr);
}

// native thunk 0x1453718e0, impl 0x1454f8b50
FLuaRef UFReplayFrame_LuauAPI::GetPlayerByName(FReplayFrame& Frame, const FString& Name)
{
	const FReplayPlayer* Found = Frame.Players.FindByPredicate([&Name](const FReplayPlayer& Player)
	{
		return Player.PlayerName == Name;
	});
	return PushReplayPlayer(this, Found);
}

// native thunk 0x145372280, impl 0x145516d60
FString UFReplayFrame_LuauAPI::ToJson(FReplayFrame& Frame)
{
	FString JsonString;
	const bool bOk = FJsonObjectConverter::UStructToJsonObjectString(FReplayFrame::StaticStruct(), &Frame, JsonString, 0, 0, 0, nullptr, true);
	if (bOk)
	{
		return JsonString;
	}

	UE_LOG(LogA2ReplaySystem, Error, TEXT("Failed to serialize replay frame to JSON"));
	return FString(TEXT("{}"));
}
