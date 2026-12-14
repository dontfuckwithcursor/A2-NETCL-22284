// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UImGuiDebuggable.h"
#include "USandboxEngine.generated.h"

SANDBOXENGINE_API DECLARE_LOG_CATEGORY_EXTERN(LogSandbox, Log, All); // shipping 0x149d25bb0

// (details, title, message)
DECLARE_MULTICAST_DELEGATE_ThreeParams(FSandboxContentErrorEvent, const FString&, const FString&, const FString&);

class UGamemodesManager;
class ULoadedGameMode;
class UObjectPrefabDefinition;
class UPrefabFolder;
class UPrefabComponent;
class UPrefabLODSystem;
class UPrefabTypeManager;
class USandboxProjectManager;
class UWorld;
class AActor;
struct FNetVarRef;
struct FNetworkedObjectPrefabData;

// shipping size 0x4F8
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxEngine : public UWorldSubsystem, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<UPrefabTypeManager> PrefabTypeManager; // 0x0160
	UPROPERTY()
	TObjectPtr<UGamemodesManager> GamemodesManager; // 0x0168
	UPROPERTY()
	TObjectPtr<USandboxProjectManager> SandboxProjectManager; // 0x0170
	UPROPERTY()
	TObjectPtr<UPrefabLODSystem> LODSystem; // 0x0178
	UPROPERTY()
	TObjectPtr<UPrefabFolder> RootFolder; // 0x0180
	UPROPERTY()
	TSet<TObjectPtr<UObjectPrefabDefinition>> NativeDefinitions; // 0x0188
	UPROPERTY()
	TArray<TObjectPtr<UObjectPrefabDefinition>> RawPrefabDefinitions; // 0x01D8
	UPROPERTY()
	TMap<FName, TObjectPtr<UObjectPrefabDefinition>> prefabTypes; // 0x01E8
	UPROPERTY(EditAnywhere, Category="A2")
	FString levelDefinitionFileName; // 0x0238
	UPROPERTY()
	TArray<TObjectPtr<ULoadedGameMode>> loadedGamemodes; // 0x0260
	UPROPERTY()
	TObjectPtr<UWorld> world; // 0x0428
	UPROPERTY()
	bool isAuthority = false; // 0x0430

	UFUNCTION()
	virtual void BeginPlay(); // thunk 0x1437201a0 (exec thunk calls vtable slot 95, impl 0x1447c6820)

	USandboxEngine();

	// USubsystem / UWorldSubsystem
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	virtual void BeginDestroy() override;

	FDelegateHandle NetVarsReadyHandle; // shipping +0x240 (handle returned by the UNetVarsManager delegate registration in OnWorldBeginPlay)
	FTimerHandle RecompileTimerHandle; // shipping +0xC0
	bool bEngineStarted = false; // shipping +0x302
	// shipping +0x303: zeroed by the ctor 0x1447a4ef0 and read only by AModuleSlot::BeginPlay (0x1446cbf0f[22284]: a slot also loads on start while it
	// is set). A byte-pattern search of the binary for stores to +0x303 finds only two unrelated classes, so it keeps its zero. Name unknown.
	bool bUnknown303 = false;
	bool bLocalSpectatorMode = false; // shipping +0x305; name reconstructed. Zeroed by the ctor 0x1447a4ef0, set true by AVRPlayerController::EnableSpectatorMode (0x14550f77c[22284]), read at 0x1446cbf28[22284] (with UGamemodesManager), 0x145142abd[22284] and 0x145145018[22284].
	bool bPrefabTypesSetUp = false; // shipping +0x2F0 (SetupPrefabTypes 0x144725100[22284] runs once)
	bool bHasContentErrors = false; // shipping +0x50 (duplicate prefab UniqueIDs, or no prefab collection)

	/** shipping global map 0x149581180[22284]: ULuauBehavior subclasses by their CDO's ComponentName (filled by SetupPrefabTypes). */
	static TMap<FName, UClass*> LuauBehaviorClassesByName;
	/** CL 31419 global map 0x149693010: every ULuauBehavior class -> its CDO's ComponentFName (RegisterLuauBehaviorClasses; read by 0x1447bf760). */
	static TMap<UClass*, FName> LuauBehaviorComponentNames;
	/** CL 31419 0x1447c7170 (called from BeginPlay 0x1447afd60 after the subsystems are cached): for every ULuauBehavior class's CDO, caches
	 *  ComponentFName, records the class in LuauBehaviorComponentNames and runs the CDO's slot 192 on the class's
	 *  PrefabTypeManager->NetworkedPropertiesByComponent entry (engine pointer set first). Name INFERRED. */
	void RegisterLuauBehaviorClasses();

	/** CL 31419 shipping +0xC0: SandboxEngine/PropertyMappings.json (read by BeginPlay 0x1447afd60). */
	FPropertyMappings PropertyMappings;
	/** Stand-in for the CL 31419 prefab registry (shipping +0x380, keyed by FPrefabComponentID, plus the 0x168-byte native runtime at +0x378):
	 *  this tree keeps the prefab data's idx as the string it decodes (CODE_DEVIATIONS D-31419-SANDBOX-PIPELINE). */
	TMap<FString, TObjectPtr<UPrefabComponent>> objectMap;

	FMigrationHistoryFullState MigrationHistory; // shipping +0x58 (SandboxMigrations.json; +0xA8 version, +0xB0 changes)
	/** shipping +0x338: error reports (title, message, details) raised while loading content (listener array at its +0x38, notify 0x14470e370[22284]). */
	FSandboxContentErrorEvent OnContentError;

protected:
	/** shipping 0x14472c6f0[22284]: every concrete ULuauBehavior class's CDO migrations (slot 191) become the latest per-component state, keyed by
	 *  ComponentName; components whose version changed are collected (the editor-only save of that change list is stripped). */
	void UpdateMigrationState();
	/** shipping 0x144726f80[22284]: the PrefabsRoot collection, every UObjectPrefabDefinition under /Game/A2/Prefabs/ (RawPrefabs, filed into the
	 *  RootFolder tree by path) and a transient definition for each prefab blueprint there without one. */
	void LoadPrefabCollections();
	/** shipping 0x144725100[22284]: one-time setup: collection tree parents, prefabTypes by UniqueID, ULuauBehavior CDOs and their ComponentName registry. */
	void SetupPrefabTypes();
	/** shipping 0x14472d020[22284]: logs prefabs that share a UniqueID and flags bHasContentErrors. */
	void ValidateUniquePrefabIDs();

public:
	/** shipping 0x14472a980[22284]: spawns the actor of a prefab (class from prefabTypes[Data.PrefabType]) under Gamemode, wires its UPrefabComponent,
	 *  behaviors and script component, registers it in objectMap / the LOD system and subscribes it to its node. Null when not spawned. */
	/** Net event "Recompile_Script" (0x144710ff0[22284]): every loaded prefab script is reloaded from disk and started again. */
	void HandleRecompileScript();
	AActor* SpawnPrefab(const FNetworkedObjectPrefabData& Data, const FNetVarRef& Ref, ULoadedGameMode* Gamemode);
	/** shipping 0x1446efa50[22284] (body): the prefab Idx leaves objectMap, its LOD entry is cleared and its actors are destroyed. */
	void DespawnPrefab(const FString& Idx, ULoadedGameMode* Gamemode);
};
