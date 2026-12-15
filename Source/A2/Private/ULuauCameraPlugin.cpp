// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1455208b0): owned function CHANGED since CL 22284 (0x145455b10); re-reconstruct from the 31419 binary
// NOTE:   BeginPlay (118) / TickComponent (121) are shared Super jump thunks. ctor not decompiled (inlined in the ictor).
// NOTE: Findings: AActor vtable slot 222 (+0x6F0) = FindComponentByClass.
#include "ULuauCameraPlugin.h"
#include "A2LuauClasses.h"
#include "UCameraLoader.h"
#include "GameFramework/Actor.h"
#include "ASpectatorCameraManagerPawn.h"
#include "USpectatorCamera.h"
#include "ULuauScriptRunner.h"
#include "LuauBinding.h"
#include "LuauTypes.h"
#include "UA2ReplaySystem.h"
#include "lualib.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "lua.h"

namespace
{
	// The camera transition callbacks (functors 0x14867d8e0 / 0x14867d948): the plugin, its own reference to the script environment
	// and the script name. The reference is released with the delegate binding.
	struct FCameraScriptEnv
	{
		lua_State* L = nullptr;
		int32 Ref = -1;
		FString ScriptName;
		~FCameraScriptEnv()
		{
			if (L != nullptr && Ref != -1)
			{
				lua_unref(L, Ref);
			}
		}
	};

	// CL 31419 0x145521a00 (onTransitionBegin, LuauCameraPlugin.cpp:207) / 0x145522600 (onTransitionEnd, :229): calls the script's handler,
	// if it defines one, with the transition as a Transition struct (0x14551e7b0); errors are logged with the script name.
	void CallTransitionHandler(const FCameraScriptEnv& Env, const char* Handler, const USpectatorCamera::FFollowTransition& Transition)
	{
		lua_State* L = Env.L;
		const int Top = lua_gettop(L); // 0x1446994b0
		lua_getref(L, Env.Ref);
		lua_getfield(L, -1, Handler);
		if (lua_type(L, -1) == LUA_TFUNCTION) // 7
		{
			FTransition Value;
			Value.length = Transition.PositionBlendTime;
			Value.easeIn = Transition.RotationBlendTime;
			Value.easeOut = Transition.FieldOfViewBlendTime;
			Value.startTime = Transition.StartTime;
			Value.startPosition = Transition.StartPosition;
			Value.startRotation = Transition.StartRotation;
			Value.startFieldOfView = Transition.StartFieldOfView;
			Value.mode = Transition.Name;
			Value.previousCamera = Transition.FromCamera;
			LuauBinding::PushStruct(L, FTransition::StaticStruct(), &Value);
			if (lua_pcall(L, 1, 0, 0) != 0) // 0x144699520
			{
				UE_LOG(LogTemp, Error, TEXT("%s: %s"), *Env.ScriptName, UTF8_TO_TCHAR(lua_tostring(L, -1)));
			}
		}
		lua_settop(L, Top); // 0x144699760
	}

	// CL 31419 0x14551c6f0 -> 0x1455227c0 (getCameraById): the camera component of the loaded camera whose id (the config name) matches
	// the argument, ignoring case; nil when there is none.
	int GetCameraById(lua_State* L)
	{
		ULuauCameraPlugin* Plugin = static_cast<ULuauCameraPlugin*>(lua_touserdata(L, lua_upvalueindex(1)));
		const FString Id = UTF8_TO_TCHAR(lua_tolstring(L, -1, nullptr)); // 0x144699380
		UActorComponent* Camera = nullptr;
		if (Plugin->CameraLoader != nullptr)
		{
			for (const FCameraLoaderEntry& Entry : Plugin->CameraLoader->GetLoadedCameras()) // +0xA8, stride 0x78 in shipping
			{
				if (Entry.Binding.Name.Equals(Id, ESearchCase::IgnoreCase))
				{
					Camera = Entry.Component;
					break;
				}
			}
		}
		if (Camera != nullptr)
		{
			LuauBinding::PushObject(L, Camera); // 0x144684700
		}
		else
		{
			lua_pushnil(L);
		}
		return 1;
	}

	// CL 31419 0x14551c750 (sendMessage(camera, message)): hands the message to the camera's script (UCameraLoader 0x14554c460).
	int SendMessage(lua_State* L)
	{
		ULuauCameraPlugin* Plugin = static_cast<ULuauCameraPlugin*>(lua_touserdata(L, lua_upvalueindex(1)));
		UActorComponent* Camera = Cast<UActorComponent>(LuauBinding::ToObject(L, -2)); // 0x14551df90
		if (Camera == nullptr)
		{
			luaL_error(L, "Camera must not be nil"); // 0x1446993b0 (does not return)
		}
		const FLuaRef Message = FLuaRef::FromStack(L, -1); // 0x144673b80
		if (Plugin->CameraLoader != nullptr) // +0xB0
		{
			Plugin->CameraLoader->SendMessageToCamera(Camera, Message);
		}
		return 0;
	}

	// CL 31419 0x14551c880 -> 0x1455229f0 (getGameData): the live frame (UA2ReplaySystem 0x1454f6d70) as a ReplayFrame. Shipping fills
	// the plugin's frame at +0xD0 and pushes a copy; the frame is local here.
	int GetGameData(lua_State* L)
	{
		ULuauCameraPlugin* Plugin = static_cast<ULuauCameraPlugin*>(lua_touserdata(L, lua_upvalueindex(1)));
		FReplayFrame Frame;
		if (UA2ReplaySystem* ReplaySystem = Plugin->GetWorld()->GetSubsystem<UA2ReplaySystem>()) // 0x1453d78b0
		{
			ReplaySystem->GetLiveFrame(Frame);
		}
		LuauBinding::PushStruct(L, FReplayFrame::StaticStruct(), &Frame); // 0x1446846e0
		return 1;
	}

	// CL 31419 0x14551c8e0 -> 0x1455215a0 (getAllGameData): the live frame and the current frame of every playing replay
	// (0x1454f7550, live and playback) as an array of ReplayFrame. Shipping keeps the array at +0x120; it is local here.
	int GetAllGameData(lua_State* L)
	{
		ULuauCameraPlugin* Plugin = static_cast<ULuauCameraPlugin*>(lua_touserdata(L, lua_upvalueindex(1)));
		TArray<FReplayFrame> Frames;
		if (UA2ReplaySystem* ReplaySystem = Plugin->GetWorld()->GetSubsystem<UA2ReplaySystem>())
		{
			ReplaySystem->GetAllFrames(Frames, true, true);
		}
		lua_createtable(L, Frames.Num(), 0); // Array<ReplayFrame> (0x14467b270 type, slot 7 push)
		for (int32 Index = 0; Index < Frames.Num(); ++Index)
		{
			LuauBinding::PushStruct(L, FReplayFrame::StaticStruct(), &Frames[Index]);
			lua_rawseti(L, -2, Index + 1);
		}
		return 1;
	}
}

// slot 116, shipping 0x145533390
void ULuauCameraPlugin::InitializeComponent()
{
	Super::InitializeComponent();
	CameraLoader = Cast<UCameraLoader>(GetOwner()->FindComponentByClass(UCameraLoader::StaticClass()));
}

// native thunk 0x145384690, impl 0x1455264a0
void ULuauCameraPlugin::BindLuauClasses(ULuauVM* luauVM)
{
	// 0x1455264a0: the class table _G.Camera (LuaBridge beginClass; its members come from reflection here)
	if (lua_State* L = A2LuauClasses::StateOf(luauVM))
	{
		LuauBinding::EnsureGlobalClassTable(L, "Camera");
	}
}

// ctor 0x1455208b0 (shipping; UActorComponent() first)
ULuauCameraPlugin::ULuauCameraPlugin()
{
	PrimaryComponentTick.bCanEverTick = true; // byte +0x42 |= 2
	bWantsInitializeComponent = true;         // byte +0x92 |= 0x80
	// NOTE: shipping also initializes non-reflected state that has no member here: word +0xD0 = 0x0A00 (+0xD1 = 10),
	// int +0xE0 = result of the folded thunk 0x14533c320 (FNetworkVersion::GetNetworkCompatibleChangelist body), +0xD8..+0x130 zeroed.
}

// CL 31419 0x14553d150 (ILuauPlugin slot 2; entered through the +0xA8 sub-object)
void ULuauCameraPlugin::PreScriptLoad(ScriptInfo& Context)
{
	UE_LOG(LogTemp, Log, TEXT("Loading %s"), *Context.Name); // LuauCameraPlugin.cpp:155

	// A reloaded script keeps its camera (shipping matches the loader entry's script context; here the entry holds the environment
	// reference the reload runs in). Its transition handlers are dropped and bound again below.
	USpectatorCamera* Camera = nullptr;
	if (CameraLoader != nullptr)
	{
		for (FCameraLoaderEntry& Entry : CameraLoader->GetLoadedCameras())
		{
			if (Entry.L == Context.Env.L && Entry.EnvRef == Context.Env.Ref)
			{
				Camera = Cast<USpectatorCamera>(Entry.Component); // +0x60
				if (Camera != nullptr)
				{
					Camera->UnknownDelegate_0E8.Clear(); // 0x1410eb000
					Camera->UnknownDelegate_100.Clear();
				}
				break;
			}
		}
	}
	if (Camera == nullptr)
	{
		// A bare actor (0x143aabd40, default spawn parameters) with a scene root and the camera, created as an instance component.
		AActor* CameraActor = GetWorld()->SpawnActor(AActor::StaticClass(), nullptr, nullptr, FActorSpawnParameters());
		USceneComponent* Root = NewObject<USceneComponent>(CameraActor);
		CameraActor->SetRootComponent(Root); // 0x143510cc0
		Camera = NewObject<USpectatorCamera>(CameraActor);
		Camera->CreationMethod = EComponentCreationMethod::Instance; // byte +0x95 = 3
		Camera->RegisterComponent(); // 0x143713e90
	}
	Camera->ManagerPawn = Cast<ASpectatorCameraManagerPawn>(GetOwner()); // +0x190

	lua_State* L = Context.Env.L;
	if (L == nullptr || Context.Env.Ref == -1)
	{
		return;
	}
	lua_getref(L, Context.Env.Ref);
	LuauBinding::PushObject(L, Camera); // 0x1446904b0
	lua_setfield(L, -2, "camera");

	// +0xE8 -> onTransitionBegin, +0x100 -> onTransitionEnd (0x14551ccf0 / 0x14551cfe0 AddLambda); each keeps its own environment reference.
	auto MakeEnv = [L, &Context]()
	{
		TSharedRef<FCameraScriptEnv> Env = MakeShared<FCameraScriptEnv>();
		lua_getref(L, Context.Env.Ref);
		Env->L = L;
		Env->Ref = lua_ref(L, -1);
		lua_pop(L, 1);
		Env->ScriptName = Context.Name;
		return Env;
	};
	TSharedRef<FCameraScriptEnv> BeginEnv = MakeEnv();
	Camera->UnknownDelegate_0E8.AddLambda([BeginEnv](USpectatorCamera::FFollowTransition Transition)
	{
		CallTransitionHandler(*BeginEnv, "onTransitionBegin", Transition);
	});
	TSharedRef<FCameraScriptEnv> EndEnv = MakeEnv();
	Camera->UnknownDelegate_100.AddLambda([EndEnv](USpectatorCamera::FFollowTransition Transition)
	{
		CallTransitionHandler(*EndEnv, "onTransitionEnd", Transition);
	});

	// The camera API closures (upvalue 1 = this plugin). TODO(ida31419 stub): the Replay table (load, loadSubsampled, unloadAll, listAll, getByIndex, unloadByIndex, listLoaded,
	// startRecording, stopRecording) and the World table (drawLine, drawPoint, drawTriangle, clear, clearAll, clearLights, spawnPointLight)
	// are not reconstructed yet. CODE_DEVIATIONS D-31419-STUBS.
	lua_pushlightuserdata(L, this);
	lua_pushcclosure(L, &GetCameraById, "getCameraById", 1); // 0x14551c6f0
	lua_setfield(L, -2, "getCameraById");
	lua_pushlightuserdata(L, this);
	lua_pushcclosure(L, &SendMessage, "sendMessage", 1);
	lua_setfield(L, -2, "sendMessage");
	lua_pushlightuserdata(L, this);
	lua_pushcclosure(L, &GetGameData, "getGameData", 1);
	lua_setfield(L, -2, "getGameData");
	lua_pushlightuserdata(L, this);
	lua_pushcclosure(L, &GetAllGameData, "getAllGameData", 1);
	lua_setfield(L, -2, "getAllGameData");
	lua_pop(L, 1);
}
