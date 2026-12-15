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
#include "ALuauPointLight.h"
#include "Misc/Paths.h"
#include "Engine/Engine.h"
#include "UA2GameUserSettings.h"
#include "UReplayBuffer.h"
#include "Components/LineBatchComponent.h"
#include "Components/PointLightComponent.h"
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

	// The Replay table (replay files and playback for camera scripts). The replay system is the world's (0x1453d78b0).
	UA2ReplaySystem* GetPluginReplaySystem(lua_State* L)
	{
		ULuauCameraPlugin* Plugin = static_cast<ULuauCameraPlugin*>(lua_touserdata(L, lua_upvalueindex(1)));
		return Plugin->GetWorld()->GetSubsystem<UA2ReplaySystem>();
	}

	// Shipping returns string lists through the generic Array-of-String value push (0x144634570 / 0x14466b680, 0x144684980); the Lua
	// result is the same array of strings (CODE_DEVIATIONS D-31419-LUA-INPUT-UPVALUE).
	void PushStringArray(lua_State* L, const TArray<FString>& Strings)
	{
		lua_createtable(L, Strings.Num(), 0);
		for (int32 Index = 0; Index < Strings.Num(); ++Index)
		{
			lua_pushstring(L, TCHAR_TO_UTF8(*Strings[Index]));
			lua_rawseti(L, -2, Index + 1);
		}
	}

	// CL 31419 0x14551c8f0 -> 0x145522b80: load(name) reads <replay dir>/name into memory and adds it, paused, to the playback replays;
	// returns the replay, or nil when the file cannot be read.
	int ReplayLoad(lua_State* L)
	{
		ULuauCameraPlugin* Plugin = static_cast<ULuauCameraPlugin*>(lua_touserdata(L, lua_upvalueindex(1)));
		const FString Name = UTF8_TO_TCHAR(luaL_checkstring(L, -1)); // 0x144699380, 0x144693320
		UA2ReplaySystem* ReplaySystem = GetPluginReplaySystem(L);
		const FString Path = FPaths::Combine(UA2ReplaySystem::GetReplayDirectory(), Name); // 0x1454f9290, 0x141111840
		UReplayBuffer* Replay = NewObject<UReplayBuffer>(Plugin); // 0x1454e2630
		if (!Replay->LoadFromFile(Path, true, 0.f)) // 0x1454fba40
		{
			lua_pushnil(L);
			return 1;
		}
		ReplaySystem->PlaybackReplays.Add(Replay); // 0x145502100 (sets bIsPlaying)
		Replay->bIsPlaying = false; // +0x2EA
		LuauBinding::PushObject(L, Replay); // 0x14551e4a0
		return 1;
	}

	// CL 31419 0x14551c950 -> 0x14551e2a0: loadSubsampled(name, minFrameInterval) streams the file (not loaded into memory) indexing
	// frames at most minFrameInterval apart; the load result is not checked.
	int ReplayLoadSubsampled(lua_State* L)
	{
		ULuauCameraPlugin* Plugin = static_cast<ULuauCameraPlugin*>(lua_touserdata(L, lua_upvalueindex(1)));
		const FString Name = UTF8_TO_TCHAR(luaL_checkstring(L, -2));
		const float MinFrameInterval = (float)luaL_checknumber(L, -1);
		UA2ReplaySystem* ReplaySystem = GetPluginReplaySystem(L);
		const FString Path = FPaths::Combine(UA2ReplaySystem::GetReplayDirectory(), Name);
		UReplayBuffer* Replay = NewObject<UReplayBuffer>(Plugin);
		Replay->LoadFromFile(Path, false, MinFrameInterval);
		ReplaySystem->PlaybackReplays.Add(Replay);
		Replay->bIsPlaying = false;
		LuauBinding::PushObject(L, Replay); // 0x144684700 (nil when it cannot be pushed)
		return 1;
	}

	// CL 31419 0x14551c990: unloadAll() empties the playback replays (0x142f39020).
	int ReplayUnloadAll(lua_State* L)
	{
		GetPluginReplaySystem(L)->PlaybackReplays.Empty();
		return 0;
	}

	// CL 31419 0x14551b8b0 -> 0x1455211e0: listAll() returns the replay file names (FindReplayFiles 0x1454f93d0).
	int ReplayListAll(lua_State* L)
	{
		PushStringArray(L, UA2ReplaySystem::FindReplayFiles());
		return 1;
	}

	// CL 31419 0x14551b8c0: getByIndex(index) returns the playback replay at the 1-based index (a copy of the list, 0x1454f83e0), or nil.
	int ReplayGetByIndex(lua_State* L)
	{
		const int32 Index = (int32)luaL_checknumber(L, -1);
		const TArray<TObjectPtr<UReplayBuffer>> Replays = GetPluginReplaySystem(L)->PlaybackReplays;
		if (Index - 1 >= 0 && Index - 1 < Replays.Num())
		{
			LuauBinding::PushObject(L, Replays[Index - 1]);
		}
		else
		{
			lua_pushnil(L);
		}
		return 1;
	}

	// CL 31419 0x14551b9e0: unloadByIndex(index) removes the playback replay at the 1-based index (0x145518590 ignores bad indices).
	int ReplayUnloadByIndex(lua_State* L)
	{
		const int32 Index = (int32)luaL_checknumber(L, -1);
		UA2ReplaySystem* ReplaySystem = GetPluginReplaySystem(L);
		if (Index - 1 >= 0 && Index - 1 < ReplaySystem->PlaybackReplays.Num())
		{
			ReplaySystem->PlaybackReplays.RemoveAt(Index - 1); // RemoveAt + shrink (0x140fc5bc0)
		}
		return 0;
	}

	// CL 31419 0x14551ba50 -> 0x145520f00: listLoaded() returns each playback replay's file name (+0x1F0, 0x1454f6470).
	int ReplayListLoaded(lua_State* L)
	{
		TArray<FString> Names;
		for (UReplayBuffer* Replay : GetPluginReplaySystem(L)->PlaybackReplays)
		{
			Names.Add(Replay->FileName);
		}
		PushStringArray(L, Names);
		return 1;
	}

	// CL 31419 0x14551bab0 / 0x14551bbc0: startRecording() / stopRecording() start a new replay file (0x1455132a0) / stop it
	// (0x145513570) when UA2GameUserSettings::bAllowLuauReplayControl (+0x180, read without a null check) is set; return whether they did.
	int ReplayStartRecording(lua_State* L)
	{
		const UA2GameUserSettings* Settings = Cast<UA2GameUserSettings>(GEngine->GetGameUserSettings()); // 0x143fae800
		bool bStarted = false;
		if (Settings->bAllowLuauReplayControl)
		{
			GetPluginReplaySystem(L)->RestartRecordingToFile();
			bStarted = true;
		}
		lua_pushboolean(L, bStarted);
		return 1;
	}

	int ReplayStopRecording(lua_State* L)
	{
		const UA2GameUserSettings* Settings = Cast<UA2GameUserSettings>(GEngine->GetGameUserSettings());
		bool bStopped = false;
		if (Settings->bAllowLuauReplayControl)
		{
			GetPluginReplaySystem(L)->StopRecordingToFile();
			bStopped = true;
		}
		lua_pushboolean(L, bStopped);
		return 1;
	}

	// The World table (camera script debug drawing on the world's persistent line batcher, UWorld +0x48, and point lights).
	ULineBatchComponent* GetWorldLineBatcher(lua_State* L)
	{
		ULuauCameraPlugin* Plugin = static_cast<ULuauCameraPlugin*>(lua_touserdata(L, lua_upvalueindex(1)));
		return Plugin->GetWorld()->PersistentLineBatcher;
	}

	FVector CheckWorldVector(lua_State* L, int Index)
	{
		FVector Value = FVector::ZeroVector;
		LuauBinding::ToVector(L, Index, Value); // 0x144698a50
		return Value;
	}

	// CL 31419 0x14551bcd0: drawLine(startPos, endPos, r, g, b, thickness, lifetime)
	int WorldDrawLine(lua_State* L)
	{
		lua_checkstack(L, 7); // 0x144699420
		const FVector Start = CheckWorldVector(L, -7);
		const FVector End = CheckWorldVector(L, -6);
		const float R = (float)luaL_checknumber(L, -5); // 0x144699390
		const float G = (float)luaL_checknumber(L, -4);
		const float B = (float)luaL_checknumber(L, -3);
		const float Thickness = (float)luaL_checknumber(L, -2);
		const float LifeTime = (float)luaL_checknumber(L, -1);
		GetWorldLineBatcher(L)->DrawLine(Start, End, FLinearColor(R, G, B, 1.f), 0, Thickness, LifeTime, 0); // vtable +0xA08
		return 0;
	}

	// CL 31419 0x14551be60: drawPoint(position, r, g, b, pointSize, lifetime)
	int WorldDrawPoint(lua_State* L)
	{
		lua_checkstack(L, 6);
		const FVector Position = CheckWorldVector(L, -6);
		const float R = (float)luaL_checknumber(L, -5);
		const float G = (float)luaL_checknumber(L, -4);
		const float B = (float)luaL_checknumber(L, -3);
		const float PointSize = (float)luaL_checknumber(L, -2);
		const float LifeTime = (float)luaL_checknumber(L, -1);
		GetWorldLineBatcher(L)->DrawPoint(Position, FLinearColor(R, G, B, 1.f), PointSize, 0, LifeTime, 0); // vtable +0xA10
		return 0;
	}

	// CL 31419 0x14551bfe0 -> 0x145521360: drawTriangle(point1, point2, point3, color, lifetime) as a one-triangle mesh. Shipping
	// truncates each colour component to a byte (no 0-1 scaling), so the documented 0-1 colours come out (nearly) black.
	int WorldDrawTriangle(lua_State* L)
	{
		lua_checkstack(L, 5);
		const FVector Point1 = CheckWorldVector(L, -5);
		const FVector Point2 = CheckWorldVector(L, -4);
		const FVector Point3 = CheckWorldVector(L, -3);
		const FVector ColorValue = CheckWorldVector(L, -2);
		const float LifeTime = (float)luaL_checknumber(L, -1);
		const FColor Color((uint8)(int32)ColorValue.X, (uint8)(int32)ColorValue.Y, (uint8)(int32)ColorValue.Z, 255);
		TArray<int32> Indices;
		Indices.SetNumUninitialized(3); // 0x140fdc4b0
		Indices[0] = 0;
		Indices[1] = 1;
		Indices[2] = 2;
		TArray<FVector> Verts;
		Verts.SetNumUninitialized(3); // 0x1411af040
		Verts[0] = Point1;
		Verts[1] = Point2;
		Verts[2] = Point3;
		GetWorldLineBatcher(L)->DrawMesh(Verts, Indices, Color, 0, LifeTime, 0); // 0x14377dac0
		return 0;
	}

	// The lights spawned by spawnPointLight (ALuauPointLight::SpawnedLights, 0x149d78830) are destroyed (Destroy 0x1434eda20).
	void DestroySpawnedLights()
	{
		for (ALuauPointLight* Light : ALuauPointLight::SpawnedLights)
		{
			Light->Destroy(false, true);
		}
		ALuauPointLight::SpawnedLights.Empty(); // Num = 0, then free (0x140fc5c50) when allocated
	}

	// CL 31419 0x14551bff0: clear() flushes the lines and points (0x143780250).
	int WorldClear(lua_State* L)
	{
		GetWorldLineBatcher(L)->Flush();
		return 0;
	}

	// CL 31419 0x14551c150: clearAll() flushes and destroys the spawned lights.
	int WorldClearAll(lua_State* L)
	{
		GetWorldLineBatcher(L)->Flush();
		DestroySpawnedLights();
		return 0;
	}

	// CL 31419 0x14551c200: clearLights()
	int WorldClearLights(lua_State* L)
	{
		DestroySpawnedLights();
		return 0;
	}

	// CL 31419 0x14551c280 -> 0x145521d60: spawnPointLight(position, intensity, color, radius) spawns a movable ALuauPointLight; nil
	// without a world.
	int WorldSpawnPointLight(lua_State* L)
	{
		ULuauCameraPlugin* Plugin = static_cast<ULuauCameraPlugin*>(lua_touserdata(L, lua_upvalueindex(1)));
		lua_checkstack(L, 4);
		const FVector Position = CheckWorldVector(L, -4);
		const float Intensity = (float)luaL_checknumber(L, -3);
		const FVector ColorValue = CheckWorldVector(L, -2);
		const float Radius = (float)luaL_checknumber(L, -1);
		UWorld* World = Plugin->GetWorld();
		if (World == nullptr)
		{
			lua_pushnil(L);
			return 1;
		}
		const FTransform SpawnTransform(FRotator::ZeroRotator, Position); // 0x1410a9780
		ALuauPointLight* Light = World->SpawnActor<ALuauPointLight>(ALuauPointLight::StaticClass(), SpawnTransform, FActorSpawnParameters()); // 0x143aaa9a0
		Light->SetMobility(EComponentMobility::Movable); // 0x143acfa80
		if (Light->PointLightComponent != nullptr) // +0x2B0
		{
			Light->PointLightComponent->SetIntensity(Intensity); // 0x143797290
		}
		if (Light->PointLightComponent != nullptr)
		{
			Light->PointLightComponent->SetLightColor(FLinearColor(ColorValue), true); // 0x14108b0a0, 0x143797820
		}
		if (Light->PointLightComponent != nullptr)
		{
			Light->PointLightComponent->SetAttenuationRadius(Radius); // 0x143795da0
		}
		ALuauPointLight::SpawnedLights.Add(Light);
		LuauBinding::PushObject(L, Light); // 0x144684700
		return 1;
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

	// The camera API closures (upvalue 1 = this plugin).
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
	lua_createtable(L, 0, 9); // 0x144699450
	static const struct { const char* Name; lua_CFunction Function; } ReplayFunctions[] =
	{
		{ "load", &ReplayLoad },
		{ "loadSubsampled", &ReplayLoadSubsampled },
		{ "unloadAll", &ReplayUnloadAll },
		{ "listAll", &ReplayListAll },
		{ "getByIndex", &ReplayGetByIndex },
		{ "unloadByIndex", &ReplayUnloadByIndex },
		{ "listLoaded", &ReplayListLoaded },
		{ "startRecording", &ReplayStartRecording },
		{ "stopRecording", &ReplayStopRecording },
	};
	for (const auto& Function : ReplayFunctions)
	{
		lua_pushlightuserdata(L, this);
		lua_pushcclosure(L, Function.Function, Function.Name, 1);
		lua_setfield(L, -2, Function.Name);
	}
	lua_setfield(L, -2, "Replay");
	lua_createtable(L, 0, 7);
	static const struct { const char* Name; lua_CFunction Function; } WorldFunctions[] =
	{
		{ "drawLine", &WorldDrawLine },
		{ "drawPoint", &WorldDrawPoint },
		{ "drawTriangle", &WorldDrawTriangle },
		{ "clear", &WorldClear },
		{ "clearAll", &WorldClearAll },
		{ "clearLights", &WorldClearLights },
		{ "spawnPointLight", &WorldSpawnPointLight },
	};
	for (const auto& Function : WorldFunctions)
	{
		lua_pushlightuserdata(L, this);
		lua_pushcclosure(L, Function.Function, Function.Name, 1);
		lua_setfield(L, -2, Function.Name);
	}
	lua_setfield(L, -2, "World");
	lua_pop(L, 1);
}
