// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UImGuiDebuggable.h"
#include "NetVarRef.h"
#include "UGamemodesManager.generated.h"

class FNetVarStoreInstance;
struct FNetVarRef;

class AModuleSlot;
class ULoadedGameMode;
class UModuleStateExternalLuaAPI;
class UNetVarSystem;
class UObject;
class USandboxEngine;
class UWorld;

// shipping size 0x470
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API UGamemodesManager : public UTickableWorldSubsystem, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	virtual TStatId GetStatId() const override
	{
		RETURN_QUICK_DECLARE_CYCLE_STAT(UGamemodesManager, STATGROUP_Tickables);
	}

public:
	UPROPERTY()
	TObjectPtr<USandboxEngine> SandboxEngine; // 0x0060
	UPROPERTY()
	TMap<FString, TObjectPtr<AModuleSlot>> knownSlots; // 0x0068
	UPROPERTY()
	TMap<FString, TObjectPtr<ULoadedGameMode>> gamemodesWaitingForSlots; // 0x0270
	UPROPERTY()
	TArray<TObjectPtr<AModuleSlot>> GamemodeSlotsToInitializeImmediately; // 0x02C0
	UPROPERTY()
	TMap<FString, TObjectPtr<AModuleSlot>> loadedSlots; // 0x02D0
	UPROPERTY()
	TArray<TObjectPtr<ULoadedGameMode>> loadedGamemodes; // 0x0328
	UPROPERTY()
	TArray<TObjectPtr<ULoadedGameMode>> LoadingGameModes; // 0x0338
	UPROPERTY()
	TMap<FString, TObjectPtr<ULoadedGameMode>> loadedGamemodesMap; // 0x0348
	UPROPERTY()
	TObjectPtr<UNetVarSystem> NetVarSystem; // 0x0398

	UFUNCTION(BlueprintCallable, Category="A2")
	void AddSlot(AModuleSlot* gamemodeSlot); // thunk 0x144723bb0
	UFUNCTION()
	static UModuleStateExternalLuaAPI* GetGamemode(UWorld* World, const FString& SlotID); // thunk 0x144723f00
	UFUNCTION(BlueprintCallable, Category="A2")
	AModuleSlot* GetModuleSlotFromID(const UObject* WorldContextObject, const FString& ID); // thunk 0x144724330

	virtual void BeginDestroy() override;
	// 0x144777950 (caller AModuleSlot::EndPlay 0x144758050; name INFERRED): the slot leaves knownSlots; a slot that had loaded leaves its
	// location bucket and loadedSlots, and its gamemode is unloaded and parked in gamemodesWaitingForSlots for the slot's return.
	void RemoveSlot(AModuleSlot* Slot);
	// 0x1447773a0 (name INFERRED): unloads Gamemode (0x144772950) and drops it from loadedGamemodes / loadedGamemodesMap.
	void UnloadSlotGamemode(ULoadedGameMode* Gamemode);
	// Loads at most one queued default gamemode per tick (spreads the prefab spawns of a district over frames).
	virtual void Tick(float DeltaTime) override;
	TArray<TWeakObjectPtr<AModuleSlot>> PendingDefaultLoads;

	bool bGamemodesInitialized = false;                          // shipping +0xB9 (until set, AddSlot only queues into GamemodeSlotsToInitializeImmediately)
	// shipping +0xC8 (name inferred): true while any player is in the level editor. Written by ULevelEditorMinimalSubsystem
	// RegisterPlayer 0x1452d6b90[22284] / UnregisterPawn 0x1452d6c40[22284] / UnregisterLevelEditorPawn 0x145309250 (= !PlayersInLevelEditor.IsEmpty());
	// read only by 0x1446fafd0[22284] (called from 0x1454cab20[22284]), which skips its work while it is set.
	bool bPlayersInLevelEditor = false;
	TMap<FVector, TArray<TObjectPtr<AModuleSlot>>> SlotsByLocation; // shipping +0xD0 (keyed by the slot's root location)

	// shipping +0xC0: the "Gamemodes" net var store instance (Id 1; created by Init). Its root holds "loadedGamemodes".
	FNetVarStoreInstance* GamemodesInstance = nullptr;

	// 0x1446e1af0[22284]: creates and registers the "Gamemodes" store instance, binds OnGamemodesReady to its ready delegate, creates
	// "loadedGamemodes" on the authority (then commits and marks the instance ready), and binds the project net events.
	void Init(USandboxEngine* InSandboxEngine, UNetVarSystem* InNetVarSystem);
	// 0x1446c5ed0[22284]: the store is ready: follow the "loadedGamemodes" children, then add the slots queued until now.
	void OnGamemodesReady();
	// 0x1446eee90[22284] / 0x1446ec3b0[22284]: a gamemode entry appeared / disappeared under "loadedGamemodes".
	void OnGamemodeAdded(const FNetVarRef& Entry);
	void OnGamemodeRemoved(const FNetVarRef& Entry);
	// 0x1446d3c40[22284] + continuation 0x1446c8870[22284]: loads Slot's DefaultGamemodePath on the authority and publishes it as the slot's entry.
	void LoadDefaultGamemode(AModuleSlot* Slot);
	// Publishes a parsed level ({"value": {...}}) as the gamemode entry of SlotID under "loadedGamemodes" (authority only).
	void ApplyPrefabDefaults(class FNetworkedVariable* EntryNode);
	// The migrations pass of the project loader 0x144700210[22284] (0x144701741[22284]..0x144701fd0[22284]): for every SandboxEngine migration step after the
	// project's SandboxMigrationVersion (MigrationChanges[FileVersion + 1 .. CurrentMigrationVersion]), every (component name, new version) of
	// the step whose migration exists in LuaBlueprintMigrationStates[name].Migrations runs on the server data (+0x228) of every "objects" entry
	// whose prefab carries a ULuauBehavior with that ComponentName.
	void ApplyMigrations(class FNetworkedVariable* EntryNode, int32 FileMigrationVersion);
	// The object-upgrade loop of the project loader 0x144700210[22284]: for every file version step from the project's MetaProjectVersion up
	// to the current one (9, global 0x14b5e0e24[22284]), every ULuauBehavior template of every object's prefab gets slot 192
	// UpgradeObjectData(NewVersion, server data) (e.g. UDataTableComponent re-encodes its pre-versioning byte blobs).
	void ApplyObjectUpgrades(class FNetworkedVariable* EntryNode, int32 FileVersion);
	bool PublishGamemode(const FString& SlotID, const TSharedPtr<class FJsonObject>& Level, const FString& ProjectFolder);
	// 0x1446ebe70[22284]: attaches Gamemode to Slot (project folder, slot +0x440, ULoadedGameMode::AttachToSlot).
	void AttachGamemode(AModuleSlot* Slot, ULoadedGameMode* Gamemode);
	// The "loadedGamemodes" object of the store.
	TOptional<FNetVarRef> GetLoadedGamemodesRef() const;
	// Net event handlers bound by Init (0x144647dc0 / 0x1446eb860[22284]): a level editor upload request and a project load into a slot.
	void HandleRequestUploadProject(FString SlotID);
	void HandleLoadProject(FString SlotID, FString ProjectPath);

	// project folders by slot, recorded when a gamemode is published (shipping keeps the USandboxProject per slot)
	TMap<FString, FString> ProjectFoldersBySlot;

	// ---- native delegates (non-reflected; ctor 0x14469a930[22284] zeroes them, CompactionThreshold 2) ----
	// Per-slot gamemode events. AddSlot 0x14474f4a0 binds two lambdas [this, Slot] on the slot's UModuleState (OnGameStartedNative +0x650,
	// functor vtable 0x14804f6a0[22284], Execute 0x1446d2e90[22284]; OnGameStoppedNative +0x668, vtable 0x14804f708[22284], Execute 0x1446d2ee0[22284]) that broadcast
	// these with the slot (TMulticastDelegate::Broadcast 0x143035fd0). Bound by UA2StationDashboardSubsystem 0x1454c93c0[22284]. Names INFERRED.
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnGamemodeSlotEvent, AModuleSlot* /*Slot*/);
	FOnGamemodeSlotEvent OnGamemodeStarted; // shipping +0x3E8
	FOnGamemodeSlotEvent OnGamemodeStopped; // shipping +0x400
	// shipping +0x418: single-cast (Key, Value) delegate bound by UA2StationDashboardSubsystem::Initialize 0x1454b13d0[22284] (lambda 0x145490e90[22284]:
	// posts {Key: Value} to the deployment config). Name INFERRED. No ExecuteIfBound site was found in the SandboxEngine code
	// (0x144600000[22284]..0x144800000[22284] scanned for +0x418/+0x420 accesses: only the ctor 0x14469a930[22284] and the dtor 0x14469b680[22284] touch it).
	DECLARE_DELEGATE_TwoParams(FOnGamemodeConfigValue, FString /*Key*/, FString /*Value*/);
	FOnGamemodeConfigValue OnConfigValue;

	// 0x1446fafd0[22284] (caller UA2StationDashboardSubsystem 0x1454cab20[22284], the dashboard "custom gamemodes" poll): CustomGamemodes maps slot id ->
	// cloud project identifier. Skipped entirely while bPlayersInLevelEditor; otherwise each slot that is loaded and does not already run
	// that project gets it loaded. Taken by value (the callee destroys the map).
	void ApplyCustomGamemodes(TMap<FString, FString> CustomGamemodes);
};
