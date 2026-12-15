// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "InputCoreTypes.h"
#include "Dom/JsonObject.h"
#include "ULuauVM.h"
#include "UDirectoryWatcher.h"
#include "UCameraLoader.generated.h"

// The ImGui window paths of the spectator / gameplay debug windows (shipping .data pointers 0x1495df8f0[22284]..0x1495df918[22284]). UImGuiManager keys
// its windows by POINTER, so the registering code and UCameraLoader::TickComponent (F2-F7) must use these same pointers.
extern A2_API const char* GImGuiPath_GameplayReplay;        // 0x1495df8f0[22284] "Gameplay/Replay (F6)"
extern A2_API const char* GImGuiPath_SpectatorCameras;      // 0x1495df8f8[22284] "Spectator/Cameras (F2)"
extern A2_API const char* GImGuiPath_SpectatorCurrentCamera; // 0x1495df900[22284] "Spectator/Current Camera (F3)"
extern A2_API const char* GImGuiPath_SpectatorPostProcessing; // 0x1495df908[22284] "Spectator/Post Processing (F7)"
extern A2_API const char* GImGuiPath_SpectatorCameraLogs;   // 0x1495df910[22284] "Spectator/Camera Logs (F4)"
extern A2_API const char* GImGuiPath_SpectatorSettings;     // 0x1495df918[22284] "Spectator/Settings"

class ASpectatorCameraManagerPawn;
class UA2GameUserSettings;
class UDirectoryWatcher;
class ULuauScriptRunner;
struct lua_State;
struct FLuaRef;

// The keybinding part of a loaded camera (0x58 bytes; copy ctor 0x14551f9b0, dtor 0x145361ef0). Names INFERRED.
struct FCameraLoaderKeybinding
{
	FKey Key;                               // +0x00 (FName + TSharedPtr<FKeyDetails>)
	FString Name;                           // +0x18 (OnKeyPressed matches CurrentKeybindRemappingCamera against it)
	FString Script;                         // +0x28 (saved as "script" by SaveCameraConfig 0x14554b8f0)
	TOptional<TSharedPtr<FJsonObject>> CustomData; // +0x38 (set flag +0x48; saved as "customData", from the script's "config" table)
	bool bUnknown50 = false;                // +0x50 the config file sets "keybind" (else the script's metadata.defaultKeybind is used)
};

// One loaded camera script (element of UCameraLoader +0xA8, stride 0x90; teardown 0x14552b960 / 0x145539a90). Names INFERRED.
struct FCameraLoaderEntry
{
	FCameraLoaderKeybinding Binding;        // +0x00
	FString ScriptName;                     // +0x58
	lua_State* L = nullptr;                 // +0x68 the script environment (registry ref +0x70, unref 0x1446997f0 on teardown)
	int32 EnvRef = -1;                      // +0x70
	class UActorComponent* Component = nullptr; // +0x78 the camera component; its owner is destroyed on teardown
	FString ConfigPath;                     // +0x80
};

// shipping size 0x9F0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UCameraLoader : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<TObjectPtr<UDirectoryWatcher>> ScriptDirectoryWatchers; // 0x00E0
	UPROPERTY()
	TArray<TObjectPtr<UDirectoryWatcher>> ConfigDirectoryWatchers; // 0x00F0
	UPROPERTY()
	TArray<FString> JustSavedConfigs; // 0x0100
	UPROPERTY()
	FString CurrentKeybindRemappingCamera; // 0x0150
	UPROPERTY()
	TObjectPtr<UA2GameUserSettings> GameUserSettings; // 0x09C8
	UPROPERTY(EditAnywhere, Category="A2")
	FString rootFolder; // 0x09D0
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<ASpectatorCameraManagerPawn> cameraManager; // 0x09E0
	UPROPERTY(EditAnywhere, Instanced, Category="A2")
	TObjectPtr<ULuauScriptRunner> scriptRunner; // 0x09E8

	UFUNCTION()
	void OnKeyPressed(const FKey& Key); // thunk 0x145364720


	UCameraLoader(); // 0x14551fd80 (default ctor: FObjectInitializer::Get)

	virtual void BeginPlay() override;                                       // slot 118, 0x145526160
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 119, 0x14552b960
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x145552e20
	virtual void OnComponentDestroyed(bool bDestroyingHierarchy) override;   // slot 141, 0x145539a90

	// 0x145469700[22284]: F5 / first local tick of the spectator pawn: tears down and reloads every camera script of CameraDirectories, runs
	// their "main", activates GameUserSettings->DefaultCameraId, (re)creates the directory watchers and registers the debug windows once.
	// Name INFERRED.
	void ReloadCameras();
	// Read by ULuauCameraPlugin (PreScriptLoad, getCameraById), which reads +0xA8 directly in shipping.
	TArray<FCameraLoaderEntry>& GetLoadedCameras() { return LoadedCameras; }
	// 0x14554c460: calls onMessageReceived(Message) in the script of every loaded camera whose component is Camera (the camera API's
	// sendMessage). Name INFERRED.
	void SendMessageToCamera(UActorComponent* Camera, const FLuaRef& Message);

protected:
	// non-reflected (shipping offsets).
	TArray<FCameraLoaderEntry> LoadedCameras; // +0xA8 (entry type above)
	// Tears down every loaded camera (owner Destroy, Lua unref, strings) and empties the array (inlined in EndPlay 0x14552b960 and
	// OnComponentDestroyed 0x145539a90). Name INFERRED.
	void DestroyLoadedCameras();
	// 0x145528870: <UserDir>/Behaviors/.vscode/settings.json for luau-lsp (copied from the scripts' one, paths made absolute). Name INFERRED.
	void SetupBehaviorsLuauLsp(FString UserDirectory, FString ScriptsDirectory);
	// 0x14546cf30[22284]: loads <Directory>/Configs/*.json cameras, then every <Directory>/Behaviors/*.luau without a config. Name INFERRED.
	void LoadCamerasFromDirectory(const FString& Directory);
	// 0x145464890[22284]. Name INFERRED.
	static TArray<FCameraLoaderKeybinding> ReadCameraConfigs(const FString& ConfigDirectory);
	// 0x1454603e0[22284] (RTTI: UCameraLoader::CreateCameraBundle). Without ExistingEntry: loads the script and returns the appended camera
	// (or null). With ExistingEntry: reloads that camera's script in its environment (ULuauScriptRunner::ReloadScript 0x1446108d0[22284]) and
	// takes Binding as its new binding; returns ExistingEntry.
	FCameraLoaderEntry* CreateCameraBundle(FCameraLoaderKeybinding& Binding, const FString& Directory, FCameraLoaderEntry* ExistingEntry = nullptr);
	// 0x145471390[22284] (bound to +0xC0 by ReloadCameras): a <dir>/Behaviors file changed. Deleted: its cameras are destroyed and dropped.
	// Created / modified: its cameras reload (re-activated when active), or a new camera is created with a saved default config.
	void OnScriptDirectoryChanged(FFileChangedInfo Info);
	// 0x14546f850[22284] (bound to +0xD0 by ReloadCameras): a <dir>/Configs file changed (a config this loader just saved is skipped once).
	// Deleted: the named camera is destroyed. Created / modified: the named cameras reload with the new config, or a new camera loads.
	void OnConfigDirectoryChanged(FFileChangedInfo Info);
	// 0x14544f310[22284] (lambda 0x14552bc10 bound to the script runner's message hook by BeginPlay): logs a camera script message into ScriptLog.
	void OnScriptMessage(uint8 Severity, FString Source, const FLuauBridgeRef& Value);
	// 0x14547ea00[22284]: "Spectator/Camera Logs (F4)", ScriptLog's own view (0x14461a510[22284]).
	void DrawCameraLogsWindow();
	// ImGui windows registered by ReloadCameras (0x14547d6c0[22284], 0x14547c5d0[22284], 0x14547e500[22284], 0x14547ea20[22284]). Names INFERRED.
	void RegisterDebugWindows();
	void DrawCamerasWindow();
	void DrawCurrentCameraWindow();
	void DrawPostProcessingWindow();
	void DrawSettingsWindow();
	// 0x14554b8f0 (0x7a9 bytes): writes the camera's config JSON (<entry dir>/Configs/<Name><.Suffix>.json). Name INFERRED.
	bool SaveCameraConfig(UActorComponent* Component, FString Suffix, bool bReadScriptConfig);
	class APlayerController* PlayerController = nullptr; // +0xB8 (GetFirstPlayerController in BeginPlay)
	// +0xC0 / +0xD0: the directory watchers' callbacks, bound (BindUObject) by ReloadCameras 0x145469700[22284] and unbound by ReloadCameras
	// and OnComponentDestroyed (0x145539a90).
	FOnDirectoryFileChanged ScriptDirectoryChanged; // -> OnScriptDirectoryChanged 0x145471390[22284]
	FOnDirectoryFileChanged ConfigDirectoryChanged; // -> OnConfigDirectoryChanged 0x14546f850[22284]
	FString UserCamerasDirectory;      // +0x110 <UserDir>/Another-Axiom/A2/Cameras
	FString DevCamerasScriptDirectory; // +0x120 <ProjectContentDir>/Scripts/DevCameras
	FString CamerasScriptDirectory;    // +0x130 <ProjectContentDir>/Scripts/Cameras
	TArray<FString> CameraDirectories; // +0x140 { UserCamerasDirectory, CamerasScriptDirectory }
	bool bUnknown_0x160 = false;       // +0x160 the debug windows are registered (ReloadCameras 0x145469700[22284] sets it after the first time)
	// +0x168..+0x327: the script message log of this loader's cameras (same type as ULuauVM +0x460: ctor 0x144646340).
	FLuauScriptLog ScriptLog;
};
