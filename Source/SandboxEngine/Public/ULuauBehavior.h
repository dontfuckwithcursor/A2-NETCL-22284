// @reconstructed (CL 31419)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
// Non-reflected members +0x240..+0x42F and the 20 game virtuals (vtable slots 190..209) added; layout asserted in the .cpp.
#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "NetVarRef.h"
#include "SandboxEngineTypes.h"
#include "ULuauBehavior.generated.h"

class AModuleSlot;
class FNetworkedObject;
class FProperty;
class ULoadedGameMode;
class USandboxEngine;
class ULuauScriptComponent;
class UPrefabComponent;

// Element of ULuauBehavior::Unknown3D8 (see there): layout-exact stand-in (string at +0, 24 trivially destructible bytes).
struct FLuauUnknownStringKeyedSetElement
{
	FString Key;          // +0x00 (the only member the dtor frees)
	uint64 Value[3] = {}; // +0x10

	bool operator==(const FLuauUnknownStringKeyedSetElement& Other) const { return Key == Other.Key; }
	friend uint32 GetTypeHash(const FLuauUnknownStringKeyedSetElement& Element) { return GetTypeHash(Element.Key); }
};
static_assert(sizeof(FLuauUnknownStringKeyedSetElement) == 40, "40-byte value (48-byte sparse element)");


// CL 31419: one networked property of a ULuauBehavior class (24-byte element of FLuauBehaviorNetworkedProperties::Properties).
struct FLuauNetworkedProperty
{
	FName Name;                    // +0x00 the net var name (the "Properties" child key)
	FProperty* Property = nullptr; // +0x08 Class->FindPropertyByName(PropertyName)
	bool bUnknown10 = false;       // +0x10 last argument of AddNetworkedProperty; every 31419 caller passes false
};

// CL 31419: value of UPrefabTypeManager::NetworkedPropertiesByComponent (0x18 bytes), one per ULuauBehavior class, keyed by the CDO's
// ComponentFName. Filled once by USandboxEngine::RegisterLuauBehaviorClasses 0x1447c7170, which sets SandboxEngine and then runs the CDO's
// game virtual slot 192 on it. Replaces the CL 22284 per-instance ULuauBehavior::NetworkedProperties array. Type name INFERRED.
struct SANDBOXENGINE_API FLuauBehaviorNetworkedProperties
{
	USandboxEngine* SandboxEngine = nullptr;      // +0x00
	TArray<FLuauNetworkedProperty> Properties;    // +0x08

	// 0x1447d5f50 (called from the slot 192 overrides as (&Out, Class, PropertyName, NetVarName, false)): FName(NetVarName) is built first,
	// then Class->FindPropertyByName(FName(PropertyName)) (0x14130c100); {Name, Property, bUnknown10} is appended. ANSI FName ctor
	// 0x141149d20 (FNAME_Add) for both. CL 22284 had it as the static ULuauBehavior::AddNetworkedProperty 0x14472a150[22284].
	void AddNetworkedProperty(UClass* Class, const char* PropertyName, const char* NetVarName, bool bUnknown10);
};

// 0x149d25750: the USandboxEngine the project loader 0x144782660 is loading for, set around its slot 193 / 204 calls (null otherwise);
// slot 204 reads it. Name INFERRED.
extern SANDBOXENGINE_API USandboxEngine* GLuauLoadingSandboxEngine;

// Return value of game virtual slot 191 (hidden return pointer, shipping sizeof 0x58). Read from every ULuauBehavior CDO by the
// "SandboxMigrations.json" pass 0x14472c6f0[22284], keyed by the CDO's ComponentName (+0x360). Type name INFERRED.
struct FLuauBehaviorMigrations
{
	int32 Version = 1; // +0x00 base default 1 (0x14475fee0); URockWallQuestComponent returns 2 with one entry
	// +0x08 version -> upgrade step applied to a component's object data. Element layout from URockWallQuestComponent slot 191
	// (0x1454f87e0, builds the element in place): uint16 key at +0, TFunction at +0x10 (Callable +0x10, heap allocation +0x20, 32-byte
	// 16-aligned inline storage +0x30; UE 5.4 TFunction with NUM_TFUNCTION_INLINE_BYTES 32), hash links at +0x50 -> 96-byte set elements,
	// key hashed from the uint16. The callable is invoked as (storage, &ObjectData) (RockWall's thunk 0x14545e090[22284] -> 0x145458c10[22284]).
	// 0x14472c6f0[22284] copies the map into its migration state (0x1446fc140[22284]) after reading Version.
	TMap<uint16, TFunction<void(FNetworkedObject*)>> Migrations;
};

// Return value of game virtual slot 205 (hidden return pointer, shipping sizeof 0x90; the base 0x1447234f0 zeroes 18 qwords).
// UGamemodeLoaderComponent 0x144768600 / UTicketManagerSpawnerComponent 0x1454405b0 return four empty FStrings, then a Luau type
// declaration string (e.g. "local LoadGamemode: (path: string) -> ()"), then 0x40 zero bytes. Type and field names INFERRED.
struct FLuauBehaviorTypeDefinitions
{
	FString Unknown00;          // +0x00
	FString Unknown10;          // +0x10
	FString Unknown20;          // +0x20
	FString Unknown30;          // +0x30
	FString Declarations;       // +0x40 Luau declarations of the component's script API
	uint64 Unknown50[8] = {};   // +0x50..+0x8F zeroed by every implementation seen; use unknown
};

// shipping size 0x450
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API ULuauBehavior : public USceneComponent
{
	GENERATED_BODY()

public:
	// ---- Non-reflected members (from ctor 0x144748860, dtor 0x144720980 and the slot bodies). They precede the UPROPERTYs (+0x430). ----
	// Shipping offsets; USceneComponent is 0x240 in CL 31419 (CODE_DEVIATIONS D-31419-ENGINE), so this block starts at +0x240.
	// CL 31419 dropped the CL 22284 +0x230 owner back pointer (PropertyOwner) and the per-instance NetworkedProperties array (+0x3C0[22284]):
	// properties are registered per class (FLuauBehaviorNetworkedProperties, game virtual slot 192).
	uint8 Unknown240[0x08] = {};                 // +0x240 not written by the ctor or dtor; use unknown
	FNetVarRef RootRef;                          // +0x248 the prefab's net var ref (UPrefabComponent RootRef, copied by slot 194). Holder +0x280 = IsNetworkReady
	FNetVarRef GameDataRef;                      // +0x290 RootRef child "gameData" (slot 200); released by slots 195 / 201
	FNetVarRef ServerDataRef;                    // +0x2D8 RootRef child "serverData" (slot 194)
	FNetVarSubscriptionHandle GameDataSubscription;   // +0x320 GameDataRef -> slot 196 (slot 200)
	FNetVarSubscriptionHandle ServerDataSubscription; // +0x340 ServerDataRef -> slot 197 (slot 198)
	bool bServerDataBound = false;               // +0x360 set by slot 198, cleared by slot 201 (ctor zeroes +0x360 as a word)
	uint8 Unknown361 = 0;                        // +0x361 zeroed by the ctor; use unknown
	// +0x368 the Luau component type name (subclass ctors: "gameStateManager", "basicButton", ...).
	FString ComponentName;
	// +0x378 FName(ComponentName) (FName(Len, Str, FNAME_Add) 0x141149ae0), cached on the CDOs by USandboxEngine::RegisterLuauBehaviorClasses
	// 0x1447c7170 and on instances by slot 198: the key of UPrefabTypeManager::NetworkedPropertiesByComponent.
	FName ComponentFName;
	TSet<FName> DefaultNetVarNames;              // +0x380 subclass ctors fill it with their "default__*" net var names (e.g. UBasicButtonComponent)
	uint64 Unknown3D0 = 0;                       // +0x3D0 zeroed by the ctor; use unknown
	// +0x3D8: a default-constructed TSet whose 48-byte sparse elements (40-byte value + hash links) start with a heap string; the dtor
	// 0x144720980 empties it with the shared 0x1417db0b0 (frees only value +0). Same element as ATeamDisplay +0x320 / AWhitelistDisplay
	// +0x310 (A2 FA2UnknownStringKeyedSetElement). Only the ctor and dtor touch it, so key/value types beyond that are not recoverable.
	TSet<FLuauUnknownStringKeyedSetElement> Unknown3D8;
	bool Unknown428 = false;                     // +0x428 zeroed by the ctor; use unknown

public:
	UPROPERTY(Instanced)
	TObjectPtr<ULuauScriptComponent> LuauComp; // 0x0430
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UPrefabComponent> ObjectPrefabComponent; // 0x0438
	UPROPERTY()
	TObjectPtr<ULoadedGameMode> LoadedGameMode; // 0x0440
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AModuleSlot> ModuleSlot; // 0x0448

	UFUNCTION(BlueprintCallable, Category="A2")
	bool IsNetworkReady(); // thunk 0x144724670

	ULuauBehavior();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// ---- Game virtuals introduced by ULuauBehavior: primary vtable slots 190..209 (after USceneComponent's 190). ----
	// Real names are not recoverable (no strings, no RTTI); LuauSlotNNN_<inferred role>. Bodies and evidence: ULuauBehavior.cpp.
	// CL 31419 inserted slot 192; the CL 22284 slots 192..208 are 193..209 here (identified by body, not by the function map).
	virtual void LuauSlot190_InitComponentName();                                     // slot 190, empty 0x140faad80
	virtual FLuauBehaviorMigrations LuauSlot191_GetMigrations();                      // slot 191, 0x14475fee0
	virtual void LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out); // slot 192, empty 0x140faad80 (new in CL 31419)
	virtual bool LuauSlot193_UpgradeObjectData(int32 NewVersion, FNetworkedObject* ObjectData, USandboxEngine* SandboxEngine); // slot 193, 0x14476d8e0
	virtual void LuauSlot194_BindPrefab();                                            // slot 194, 0x144762c90
	virtual void LuauSlot195_ReleaseGameData();                                       // slot 195, 0x144756fc0
	virtual void LuauSlot196_OnGameDataChanged();                                     // slot 196, empty 0x140faad80
	virtual void LuauSlot197_OnServerDataChanged();                                   // slot 197, 0x1447718a0
	virtual void LuauSlot198_BindServerData();                                        // slot 198, 0x14477d6c0
	virtual void LuauSlot199_OnPrefabEvent();                                         // slot 199, empty 0x140faad80
	virtual void LuauSlot200_BindGameData();                                          // slot 200, 0x144751f70
	virtual void LuauSlot201_UnbindNetVars();                                         // slot 201, 0x1447534f0
	virtual void LuauSlot202_OnGamemodeObjectsBound();                                // slot 202, empty 0x140faad80
	virtual void LuauSlot203_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties); // slot 203, 0x144767990
	virtual void LuauSlot204_BuildDefaults(FNetworkedObject* Defaults);               // slot 204, 0x144768600
	virtual FLuauBehaviorTypeDefinitions LuauSlot205_GetLuauTypeDefinitions();        // slot 205, 0x1447234f0
	virtual const TCHAR* LuauSlot206_GetUnknownText();                                // slot 206, 0x1447234e0
	virtual void LuauSlot207_DrawImGuiDebug();                                        // slot 207, empty 0x140faad80
	virtual void LuauSlot208_ShowQuestObjects();                                      // slot 208, empty 0x140faad80
	virtual void LuauSlot209_HideQuestObjects();                                      // slot 209, empty 0x140faad80

	// Game-data field writes as the components inline them (GameDataRef +0x290 -> FindLeaf 0x1446b9ff0 -> bool 0x1446bdc30 / number
	// 0x1446bd840 / string 0x1446bd9e0). Shipping passes the optional straight to the setter; these skip an unbound ref or a missing
	// field instead (clone safety: level-placed components may never get their prefab refs bound).
	void SetGameDataBool(FName Field, bool Value);
	void SetGameDataNumber(FName Field, float Value);
	void SetGameDataString(FName Field, const FString& Value);
	// CL 31419: the byte-array form (FindLeaf 0x14473aa40 -> NetVarSetBytes 0x144799a10), as UGolfScoreManagerComponent inlines it.
	void SetGameDataBytes(FName Field, const TArray<uint8>& Value);
};
