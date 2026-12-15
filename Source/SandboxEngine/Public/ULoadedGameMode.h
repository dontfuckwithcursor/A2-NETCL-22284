// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "UImGuiDebuggable.h"
#include "NetVarRef.h"
#include "UObject/NoExportTypes.h"
#include "ULoadedGameMode.generated.h"

class AActor;
class AModuleSlot;
class ATicketManager;
class ULuauExecutionInstance;
class ULuauScript;
class UModuleState;
class UModuleStateLuaAPI;
class UPrefabComponent;
class USandboxEngine;
class USandboxModuleFile;
class USandboxProject;
class UWorld;

// shipping size 0x3B8
UCLASS(Blueprintable, BlueprintType, Transient)
class SANDBOXENGINE_API ULoadedGameMode : public UObject, public IImGuiDebuggable
{
	GENERATED_BODY()
public:
	UPROPERTY()
	TObjectPtr<ULuauExecutionInstance> ExecutionInstance; // 0x0060
	UPROPERTY()
	TObjectPtr<UWorld> World; // 0x0068
	UPROPERTY(Transient)
	TObjectPtr<ATicketManager> SpawnedTicketManager; // 0x0070
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool IsLoaded = false; // 0x013D
	// Non-reflected (bin0 #2 for UPhysicalComponent, approved by Theo 2026-12-05; SandboxEngine #4 owns this file). Read by
	// UPhysicalComponent::HideLua 0x1453fcdf0 / ShowLua 0x145417ec0 (via UPrefabComponent::Gamemode): when set they write the Luau
	// property "isVisible" instead of calling USceneComponent::SetVisibility. Also gates the BeginPlay of newly spawned prefabs (0x1446ef420[22284] +0x11D).
	bool bUnknown_0x11D = false; // 0x011D (reconstructed layout does not reproduce shipping offsets, so no static_assert)
	UPROPERTY(Transient)
	TObjectPtr<USandboxEngine> ObjectPrefabManagerSystem; // 0x0140
	UPROPERTY(Transient)
	TObjectPtr<AActor> parentActor; // 0x0148
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TWeakObjectPtr<UModuleState> ModuleState; // 0x02AC
	UPROPERTY()
	TObjectPtr<UModuleStateLuaAPI> ModuleStateLuaAPI; // 0x02B8
	UPROPERTY()
	TArray<TObjectPtr<AActor>> SpawnedBalls; // 0x02C0
	UPROPERTY()
	TObjectPtr<USandboxModuleFile> ModuleFile; // 0x02D0
	UPROPERTY()
	TObjectPtr<USandboxProject> Project; // 0x02D8
	UPROPERTY()
	TArray<TObjectPtr<UPrefabComponent>> loadedPrefabs; // 0x02E0
	UPROPERTY()
	TMap<FName, TObjectPtr<ULuauScript>> ThisGamemodesScripts; // 0x0340
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AModuleSlot> AttachedSlot; // 0x0390

	UFUNCTION(BlueprintCallable, Category="A2")
	void EnterImportanceVolume(); // thunk 0x144786310
	UFUNCTION(BlueprintCallable, Category="A2")
	void ExitImportanceVolume(); // thunk 0x144786380
	UFUNCTION(BlueprintPure, Category="A2")
	FString GetSlotID(); // thunk 0x1447863f0
	UFUNCTION()
	void PushNetVars(); // thunk 0x1447864c0

	// ---- non-reflected runtime (shipping offsets in the comments; the class layout itself is not reproduced) ----
	bool bRunning = false;                 // +0x70 the entry's "running" bool (Init 0x1446e6a00[22284], kept current by the running subscription)
	FString GamemodeName;                  // +0x78 settings.name
	FString SlotIDString;                  // +0x88 the attached slot's SlotID (AttachToSlot)
	FString ProjectID;                     // +0x98 project.projectID
	int32 GamemodeId = 0;                  // +0x118 settings.id (Atoi)
	FString ProjectFolder;                 // the project folder the scripts resolve against (shipping: Project +0x2B8 / ModuleFile +0x2B0)
	FNetVarRef SettingsRef;                // +0x130
	FNetVarRef ScriptsRef;                 // +0x178
	FNetVarRef RootRef;                    // +0x218 the gamemode's entry under "loadedGamemodes"
	FNetVarRef ObjectsRef;                 // the entry's "objects"

	// 0x1446e6a00[22284]: RootRef = Entry, then running / settings (id, name) / scripts from it.
	void Init(const FNetVarRef& Entry);
	// 0x1446ee2e0[22284]: binds to Slot (slot state 6, settings / project / running / scripts subscriptions, the ModuleStateLuaAPI, the slot's module state
	// on "moduleState"), then follows the "objects" children (existing ones spawned right away).
	void AttachToSlot(USandboxEngine* Engine, AModuleSlot* Slot);
	// 0x1446ef420[22284]: spawns the prefab of a new "objects" child (USandboxEngine::SpawnPrefab 0x14472a980[22284]) and activates it.
	void OnObjectAdded(const FNetVarRef& Child);
	// 0x1446efa50[22284]: despawns the prefab of a removed "objects" child.
	void OnObjectRemoved(const FNetVarRef& Child);
	// 0x1446f0660[22284] / 0x1446efce0[22284] / 0x1446eff30[22284] / 0x1446f01f0[22284]: the settings / project / running / scripts subscriptions.
	void OnSettingsChanged();
	void OnProjectChanged();
	void OnRunningChanged();
	void OnScriptsChanged();
	// Detaches every subscription and despawns the loaded prefabs (UGamemodesManager child-removed path 0x1446ec3b0[22284]).
	void Unload();

	// slot 22, 0x1446cb180[22284]
	virtual void BeginDestroy() override;
	/** vtable slot 49: the shared `mov rax, [rcx+0x68]; ret` body 0x142ab3c70, i.e. the World member (the object itself lives in the transient package). */
	virtual UWorld* GetWorld() const override { return World; }
	// 0x1446f1500[22284] (BeginDestroy while loaded; also UGamemodesManager::RemoveSlot 0x144777950): slot state 8, clears IsLoaded / +0x11D,
	// despawns every "objects" child, drops this listener's subscriptions (when attached), slot state 1. Name INFERRED.
	void UnloadGamemode();
	// CL 31419 0x14477df70 (caller: the gamemode start 0x144751be0). Name INFERRED. Spawns this gamemode's ticket manager on the attached slot once.
	void SpawnTicketManager(const TMap<FName, float>& MaxTeamSizesConfig);
	// shipping +0x328 (non-reflected): set at the end of AttachToSlot 0x1446ee2e0[22284], gates the UnregisterAll in UnloadGamemode. Name INFERRED.
	bool bAttachedToSlot = false;
};
