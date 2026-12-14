// @reconstructed (CL 31419)
// NOTE: CL 31419 changes against CL 22284 (re-derived from the 31419 binary):
// NOTE:   - layout: USceneComponent is 0x240 (CODE_DEVIATIONS D-31419-ENGINE); the 22284 +0x230 owner back pointer and the per-instance
// NOTE:     NetworkedProperties array are gone; FName ComponentFName (+0x378) is new. Ctor 0x144748860, dtor 0x144720980.
// NOTE:   - game virtual slot 192 is new (RegisterNetworkedProperties): networked properties are registered once per class into
// NOTE:     UPrefabTypeManager::NetworkedPropertiesByComponent (USandboxEngine::RegisterLuauBehaviorClasses 0x1447c7170); the 22284 slots 192..208
// NOTE:     are 193..209. Slots 193 / 197 / 204 read that registry; 193 gets the engine as a 4th argument, 204 reads the global engine pointer
// NOTE:     GLuauLoadingSandboxEngine (0x149d25750) that the project loader 0x144782660 sets around its calls.
// NOTE:   - slots 198 / 200 name their subscriptions ("%s::OnServerDataChanged" / "%s::OnDataChanged" with the class name, 0x144741f50).
// NOTE: Not reconstructed (as in CL 22284): the Luau value serialization behind the property default writer 0x1447c6070 (slots 193 / 204) and the
// NOTE:   property read-back 0x1447c5160 (slot 197); the loops run and the calls are left out, see the slot bodies.
#include "ULuauBehavior.h"
#include "NetVarStore.h"
#include "GameFramework/Actor.h"
#include "NetVarSubscriptionRegistry.h"
#include "NetworkedVariable.h"
#include "ULuauScriptComponent.h"
#include "UNetVarSystem.h"
#include "UNetVarsManager.h"
#include "UPrefabComponent.h"
#include "UPrefabTypeManager.h"
#include "USandboxEngine.h"
#include "U_Interface_NetVarSystem.h"
#include "Engine/World.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(USceneComponent) == 0x240, "USceneComponent shipping size 0x240 (CL 31419)");
static_assert(STRUCT_OFFSET(ULuauBehavior, Unknown240) == 0x240, "shipping +0x240");
static_assert(STRUCT_OFFSET(ULuauBehavior, RootRef) == 0x248, "shipping +0x248 (ctor 0x14471f050 on +0x248)");
static_assert(STRUCT_OFFSET(ULuauBehavior, RootRef) + STRUCT_OFFSET(FNetVarRef, Holder) == 0x280, "IsNetworkReady 0x144765dd0 reads +0x280");
static_assert(STRUCT_OFFSET(ULuauBehavior, GameDataRef) == 0x290, "shipping +0x290");
static_assert(STRUCT_OFFSET(ULuauBehavior, ServerDataRef) == 0x2D8, "shipping +0x2D8");
static_assert(STRUCT_OFFSET(ULuauBehavior, GameDataSubscription) == 0x320, "shipping +0x320 (name FString +0x330)");
static_assert(STRUCT_OFFSET(ULuauBehavior, ServerDataSubscription) == 0x340, "shipping +0x340 (name FString +0x350)");
static_assert(STRUCT_OFFSET(ULuauBehavior, bServerDataBound) == 0x360, "shipping +0x360");
static_assert(STRUCT_OFFSET(ULuauBehavior, Unknown361) == 0x361, "shipping +0x361");
static_assert(STRUCT_OFFSET(ULuauBehavior, ComponentName) == 0x368, "shipping +0x368");
static_assert(STRUCT_OFFSET(ULuauBehavior, ComponentFName) == 0x378, "shipping +0x378");
static_assert(STRUCT_OFFSET(ULuauBehavior, DefaultNetVarNames) == 0x380, "shipping +0x380");
static_assert(STRUCT_OFFSET(ULuauBehavior, Unknown3D0) == 0x3D0, "shipping +0x3D0");
static_assert(STRUCT_OFFSET(ULuauBehavior, Unknown3D8) == 0x3D8, "shipping +0x3D8");
static_assert(STRUCT_OFFSET(ULuauBehavior, Unknown428) == 0x428, "shipping +0x428");
static_assert(STRUCT_OFFSET(ULuauBehavior, LuauComp) == 0x430, "shipping 0x430");
static_assert(STRUCT_OFFSET(ULuauBehavior, ObjectPrefabComponent) == 0x438, "shipping 0x438");
static_assert(STRUCT_OFFSET(ULuauBehavior, LoadedGameMode) == 0x440, "shipping 0x440");
static_assert(STRUCT_OFFSET(ULuauBehavior, ModuleSlot) == 0x448, "shipping 0x448");
static_assert(sizeof(ULuauBehavior) == 0x450, "ULuauBehavior shipping size 0x450");
static_assert(sizeof(FLuauBehaviorMigrations) == 0x58, "slot 191 return, shipping sizeof 0x58");
static_assert(sizeof(FLuauBehaviorTypeDefinitions) == 0x90, "slot 205 return, shipping sizeof 0x90");
static_assert(sizeof(FLuauNetworkedProperty) == 0x18, "0x1447d5f50: 24-byte elements");
static_assert(sizeof(FLuauBehaviorNetworkedProperties) == 0x18 && STRUCT_OFFSET(FLuauBehaviorNetworkedProperties, Properties) == 0x08,
	"0x1447c7170: map value {engine, TArray} (pair stride 40 with the FName key and hash links)");
#endif

// 0x149d25750: set by the project loader 0x144782660 to the loading USandboxEngine around its slot 193 / 204 calls, null otherwise.
USandboxEngine* GLuauLoadingSandboxEngine = nullptr;

namespace
{
	// Inlined in slots 193 / 197 / 204: Engine->PrefabTypeManager (+0x160) -> NetworkedPropertiesByComponent (+0x28) lookup by key.
	// Shipping probes the hash twice (a contains check, then the find); one Find is the same lookup.
	const FLuauBehaviorNetworkedProperties* FindNetworkedProperties(const USandboxEngine* Engine, FName Key)
	{
		return Engine->PrefabTypeManager->NetworkedPropertiesByComponent.Find(Key);
	}
}

// 0x1447d5f50
void FLuauBehaviorNetworkedProperties::AddNetworkedProperty(UClass* Class, const char* PropertyName, const char* NetVarName, bool bUnknown10)
{
	FLuauNetworkedProperty Entry;
	Entry.Name = FName(NetVarName);                                     // 0x141149d20 (FNAME_Add), built first
	Entry.Property = Class->FindPropertyByName(FName(PropertyName));    // 0x14130c100
	Entry.bUnknown10 = bUnknown10;
	Properties.Add(Entry);
}

// ctor 0x144748860: default constructor (FObjectInitializer::Get()). The three refs (FNetVarRef() 0x14471f050), the two subscription handles'
// FStrings (FString("")), word +0x360 = 0 and the containers are all member initializers (see the header).
ULuauBehavior::ULuauBehavior()
{
}

// native thunk 0x144724670
// impl 0x144765dd0: cmp qword [this+0x280], 0
bool ULuauBehavior::IsNetworkReady()
{
	return RootRef.Holder != nullptr;
}

// slot 118 (0x144752a70, shared jump thunk with UPrefabComponent)
void ULuauBehavior::BeginPlay()
{
	Super::BeginPlay();
}

// slot 119 (0x142f70c10, jump thunk)
void ULuauBehavior::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

// slot 190, shared empty body 0x140faad80. Called on every ULuauBehavior of a spawned prefab right before ComponentName is read;
// ULuauBlueprintComponent 0x144773040 copies CustomComponentName into ComponentName here.
void ULuauBehavior::LuauSlot190_InitComponentName()
{
}

// slot 191, 0x14475fee0: {Version = 1, empty set}. Called on every ULuauBehavior CDO by the "SandboxMigrations.json" pass.
FLuauBehaviorMigrations ULuauBehavior::LuauSlot191_GetMigrations()
{
	return FLuauBehaviorMigrations();
}

// slot 192, shared empty body 0x140faad80 (new in CL 31419). Run once on every ULuauBehavior CDO by USandboxEngine::RegisterLuauBehaviorClasses
// 0x1447c7170 with the class's registry entry. Overrides call Out.AddNetworkedProperty (0x1447d5f50) per networked UPROPERTY
// (USubModuleBehaviour 0x144760600, UTextComponent 0x1454f8fa0, ...).
void ULuauBehavior::LuauSlot192_RegisterNetworkedProperties(FLuauBehaviorNetworkedProperties& Out)
{
}

// slot 193, 0x14476d8e0. Called by the project loader 0x144782660 for every ULuauBehavior of an object's prefab, once per file-version step
// (NewVersion = old version + 1), with the object's net var data node and the loading engine.
bool ULuauBehavior::LuauSlot193_UpgradeObjectData(int32 NewVersion, FNetworkedObject* ObjectData, USandboxEngine* SandboxEngine)
{
	if (NewVersion != 8)
	{
		return true;
	}
	const FLuauBehaviorNetworkedProperties* Registered = FindNetworkedProperties(SandboxEngine, ComponentFName); // key +0x378
	if (Registered == nullptr || Registered->Properties.Num() == 0)
	{
		return true;
	}
	// PropertiesNode = ObjectData's "Properties" child (0x144745a90: ChildIndices probe, then FindChildByName 0x144781440; shipping looks it up
	// twice), created when missing (Malloc 0xA0 + 0x1446c5500, NetVarTrackObjectAllocation 0x1446c1bf0, added by 0x144736f70 =
	// Children.Add + ChildIndices.Add).
	const FName PropertiesName(TEXT("Properties"));
	FNetworkedObject* PropertiesNode = nullptr;
	if (const int32* Index = ObjectData->ChildIndices.Find(PropertiesName))
	{
		PropertiesNode = static_cast<FNetworkedObject*>(ObjectData->Children[*Index].Get());
	}
	if (PropertiesNode == nullptr)
	{
		PropertiesNode = new FNetworkedObject(PropertiesName);
		NetVarTrackObjectAllocation(PropertiesNode);
		const int32 NewIndex = ObjectData->Children.Add(FNetVarNodePtr(PropertiesNode));
		ObjectData->ChildIndices.Add(PropertiesName, NewIndex);
	}
	for (const FLuauNetworkedProperty& Property : Registered->Properties)
	{
		if (PropertiesNode->ChildIndices.Find(Property.Name) != nullptr && PropertiesNode->FindChildByName(Property.Name) != nullptr)
		{
			continue;
		}
		// NOTE: shipping writes the missing property here with 0x1447c6070 (Registered, this, PropertiesNode, Property.Property, Property.Name):
		// a typed default Luau value (by the property's cast flags: string / int / bool / float / array / ULuauBehavior object) is serialized
		// into a FMemoryWriter and stored as a bytes node (type 6) named Property.Name. That Luau value serialization family (factory 0x1447c4840)
		// is not reconstructed, so no child is written.
	}
	return true;
}

// slot 194, 0x144762c90. Called by the prefab spawn on every ULuauBehavior (after 190 and the component tables).
void ULuauBehavior::LuauSlot194_BindPrefab()
{
	// Owner +0x98 read directly; FindComponentByClass is AActor vtable +0x6F0, no Cast (FindComponentByClass<T> is a C-style cast).
	LuauComp = GetOwner()->FindComponentByClass<ULuauScriptComponent>();          // +0x430
	ObjectPrefabComponent = GetOwner()->FindComponentByClass<UPrefabComponent>(); // +0x438
	// AddUObject (0x141fc1410) on the prefab's four native delegates, no null check; the member pointers are the vcall thunks 0x14474e8c0 (slot 199) /
	// 0x14474e8cc (slot 200) / 0x14474e8d8 (slot 201) / 0x14474e8b4 (slot 198), i.e. the virtual slots (overrides included).
	ObjectPrefabComponent->OnPrefabEvent.AddUObject(this, &ULuauBehavior::LuauSlot199_OnPrefabEvent);       // prefab +0x108
	ObjectPrefabComponent->OnBindGameData.AddUObject(this, &ULuauBehavior::LuauSlot200_BindGameData);       // prefab +0x120
	ObjectPrefabComponent->OnUnbindNetVars.AddUObject(this, &ULuauBehavior::LuauSlot201_UnbindNetVars);     // prefab +0x138
	ObjectPrefabComponent->OnBindServerData.AddUObject(this, &ULuauBehavior::LuauSlot198_BindServerData);   // prefab +0x150
	// RootRef = the prefab's RootRef (prefab +0x218): inlined FNetVarRef::operator= (release the old registration, copy, RegisterRef 0x1446cca10).
	// ServerDataRef = RootRef.FindChild("serverData") (0x14473a600 is the cached child lookup; the value is moved without an IsSet check, 0x14474a580).
	RootRef = FNetVarRef(ObjectPrefabComponent->RootRef);
	if (TOptional<FNetVarRef> ServerData = RootRef.FindChild(FName(TEXT("serverData")), false))
	{
		ServerDataRef = MoveTemp(ServerData.GetValue());
	}
	ServerDataRef.Unknown41 = 1; // +0x319, written unconditionally
}

// slot 195, 0x144756fc0
void ULuauBehavior::LuauSlot195_ReleaseGameData()
{
	if (GameDataRef.Holder != nullptr)
	{
		if (GameDataRef.Holder != nullptr)
		{
			GameDataRef.Holder->ReleaseRef(GameDataRef.ParentId, GameDataRef); // 0x1446f1700
		}
		GameDataRef.Holder = nullptr;
	}
}

// slot 196, shared empty body 0x140faad80. GameDataRef change callback (subscribed by slot 200 through the vcall thunk 0x14474e89c).
void ULuauBehavior::LuauSlot196_OnGameDataChanged()
{
}

// slot 197, 0x1447718a0. ServerDataRef change callback (subscribed by slot 198 through the vcall thunk 0x14474e8a8).
void ULuauBehavior::LuauSlot197_OnServerDataChanged()
{
	// GetWorld (WorldPrivate +0xA0, else 0x14370bda0) -> World->GetSubsystem<USandboxEngine>() (0x14473bd00), no null checks.
	const USandboxEngine* SandboxEngine = GetWorld()->GetSubsystem<USandboxEngine>();
	const FLuauBehaviorNetworkedProperties* Registered = FindNetworkedProperties(SandboxEngine, ComponentFName); // key +0x378
	if (Registered == nullptr)
	{
		return;
	}
	for (const FLuauNetworkedProperty& Property : Registered->Properties)
	{
		// NOTE: shipping runs 0x1447c5160(Registered, Property.Property, this, Property.Name) here: when ServerDataRef has a holder, the
		// "Properties" child and its Property.Name leaf (0x14473aa40) are read; the leaf's bytes (type-6 node +0x38) go through a FMemoryReader
		// into a Luau value (factory 0x1447c4840 by the leading type tag) that is applied to the property (0x1447c9550). That Luau value
		// serialization is not reconstructed (see slot 193), so the property is not updated.
		(void)Property;
	}
}

// slot 198, 0x14477d6c0. Bound to the prefab native delegate +0x150 by slot 194.
void ULuauBehavior::LuauSlot198_BindServerData()
{
	ComponentFName = FName(ComponentName.Len(), *ComponentName); // 0x141149ae0 (Len, Str, FNAME_Add) -> +0x378
	const FString DebugName = FString::Printf(TEXT("%s::OnServerDataChanged"), *GetClass()->GetFName().ToString()); // 0x140fd9340
	// 0x144741f50 = FNetVarSubscriptionManager::Subscribe<ULuauBehavior> on ServerDataRef.Holder +0x30, no null checks.
	FNetVarSubscriptionHandle Handle = ServerDataRef.Holder->SubscriptionManager->Subscribe(ServerDataRef, this, FString(*DebugName),
		&ULuauBehavior::LuauSlot197_OnServerDataChanged);
	LuauSlot197_OnServerDataChanged(); // vcall thunk 0x14474e8a8
	ServerDataSubscription = MoveTemp(Handle);
	bServerDataBound = true;
}

// slot 199, shared empty body 0x140faad80. Bound to the prefab native delegate +0x108 by slot 194 (role INFERRED from that only;
// UArenaSignUpComponent / UTeamChangeComponent override it).
void ULuauBehavior::LuauSlot199_OnPrefabEvent()
{
}

// slot 200, 0x144751f70. Bound to the prefab native delegate +0x120 by slot 194.
void ULuauBehavior::LuauSlot200_BindGameData()
{
	// GameDataRef = RootRef.FindChild("gameData") (0x14473a600; the optional's value is move-assigned without an IsSet check, 0x14474a580)
	if (TOptional<FNetVarRef> GameData = RootRef.FindChild(FName(TEXT("gameData")), false))
	{
		GameDataRef = MoveTemp(GameData.GetValue());
	}
	GameDataRef.Unknown41 = 1; // +0x2D1
	if (RootRef.Holder != nullptr) // +0x280
	{
		const FString DebugName = FString::Printf(TEXT("%s::OnDataChanged"), *GetClass()->GetFName().ToString()); // 0x140fd9340
		FNetVarSubscriptionHandle Handle = GameDataRef.Holder->SubscriptionManager->Subscribe(GameDataRef, this, FString(*DebugName),
			&ULuauBehavior::LuauSlot196_OnGameDataChanged); // 0x144741f50
		LuauSlot196_OnGameDataChanged(); // vcall thunk 0x14474e89c
		GameDataSubscription = MoveTemp(Handle); // 0x14474b2e0
	}
}

// slot 201, 0x1447534f0. Bound to the prefab native delegate +0x138 by slot 194.
void ULuauBehavior::LuauSlot201_UnbindNetVars()
{
	if (GameDataSubscription.Registry != nullptr)
	{
		if (GameDataRef.Holder != nullptr)
		{
			GameDataRef.Holder->ReleaseRef(GameDataRef.ParentId, GameDataRef); // 0x1446f1700
		}
		GameDataRef.Holder = nullptr;
		NetVarReleaseSubscription(GameDataSubscription, this);   // 0x1446d2a90
		NetVarReleaseSubscription(ServerDataSubscription, this); // 0x1446d2a90
	}
	if (bServerDataBound)
	{
		if (GetWorld() != nullptr) // UObject vtable +0x188, called twice
		{
			UNetVarSystem* NetVarSystem = UNetVarsManager::Get(GetWorld())->netVarSystem; // 0x1446e0de0, +0x58
			if (NetVarSystem != nullptr)
			{
				NetVarSystem->SubscriptionRegistry->UnregisterAll(this); // 0x1446f7fe0 (+0x80)
			}
		}
		bServerDataBound = false;
	}
}

// slot 202, shared empty body 0x140faad80. Called on every component of every prefab's CComponentsIDTable after the gamemode's "objects" net var
// was bound.
void ULuauBehavior::LuauSlot202_OnGamemodeObjectsBound()
{
}

// slot 203, 0x144767990. Called with the module data's two net var objects. For every "default__X" child of Defaults that Properties lacks as "X",
// a clone named X is added to Properties.
void ULuauBehavior::LuauSlot203_ApplyDefaults(FNetworkedObject* Defaults, FNetworkedObject* Properties)
{
	for (const FNetVarNodePtr& Child : Defaults->Children)
	{
		FString Name = Child->Name.ToString();
		if (Name.Find(*FString("default__")) != INDEX_NONE) // 0x140fd5060 (strlen inlined: the TCHAR* overload)
		{
			Name.RemoveFromStart(FString("default__")); // 0x140fdace0
			const FName PropertyName(Name.Len(), *Name); // 0x141149ae0 (Len, Str, FNAME_Add)
			if (Properties->ChildIndices.Find(PropertyName) == nullptr)
			{
				// the per-type clone table 0x14968de90 (shipping has no null check of the clone)
				FNetVarNodePtr Clone = Child->Type < GNetVarCloneFns.Num() && GNetVarCloneFns[Child->Type] != nullptr ? GNetVarCloneFns[Child->Type](Child.Get()) : FNetVarNodePtr();
				if (Clone.IsValid())
				{
					Clone->bFlag1A = Child->bFlag1A;
					Clone->NameString = Name;
					Clone->Name = PropertyName;
					const int32 Index = Properties->Children.Add(MoveTemp(Clone));
					Properties->ChildIndices.Add(PropertyName, Index);
				}
			}
		}
	}
}

// slot 204, 0x144768600. Called by the project loader 0x144782660 with a "TemporaryVariableHolder" object (GLuauLoadingSandboxEngine set).
void ULuauBehavior::LuauSlot204_BuildDefaults(FNetworkedObject* Defaults)
{
	// "Properties" child of Defaults (0x144745a90), created when missing (Malloc 0xA0 + 0x1446c5500, 0x1446c1bf0, added by 0x144736f70).
	const FName PropertiesName(TEXT("Properties"));
	FNetworkedObject* PropertiesNode = nullptr;
	if (const int32* Index = Defaults->ChildIndices.Find(PropertiesName))
	{
		PropertiesNode = static_cast<FNetworkedObject*>(Defaults->Children[*Index].Get());
	}
	if (PropertiesNode == nullptr)
	{
		PropertiesNode = new FNetworkedObject(PropertiesName);
		NetVarTrackObjectAllocation(PropertiesNode);
		const int32 NewIndex = Defaults->Children.Add(FNetVarNodePtr(PropertiesNode));
		Defaults->ChildIndices.Add(PropertiesName, NewIndex);
	}
	// Key built from ComponentName here (0x141149ae0), not read from +0x378.
	const FLuauBehaviorNetworkedProperties* Registered = FindNetworkedProperties(GLuauLoadingSandboxEngine, FName(ComponentName.Len(), *ComponentName));
	if (Registered == nullptr)
	{
		return;
	}
	for (const FLuauNetworkedProperty& Property : Registered->Properties)
	{
		// NOTE: shipping writes each property's default here with 0x1447c6070 (see slot 193); not reconstructed, so Properties stays empty.
		(void)Property;
		(void)PropertiesNode;
	}
}

// slot 205, 0x1447234f0: zeroes the 0x90-byte return value.
FLuauBehaviorTypeDefinitions ULuauBehavior::LuauSlot205_GetLuauTypeDefinitions()
{
	return FLuauBehaviorTypeDefinitions();
}

// slot 206, 0x1447234e0: returns the empty wide literal. No overrides and no callers found (role unknown).
const TCHAR* ULuauBehavior::LuauSlot206_GetUnknownText()
{
	return TEXT("");
}

// slot 207, shared empty body 0x140faad80. Overrides draw ImGui debug panels (UBasicButtonComponent: "Press", "Text", ...).
void ULuauBehavior::LuauSlot207_DrawImGuiDebug()
{
}

// slot 208, shared empty body 0x140faad80. Quest overrides (URedCoinTimedQuestComponent, URockWallQuestComponent) show their quest objects
// (flag +0x2A1 = 1, unhide).
void ULuauBehavior::LuauSlot208_ShowQuestObjects()
{
}

// slot 209, shared empty body 0x140faad80. Quest overrides (0x145500790 / 0x145500800) hide them again (flag = 0, hide).
void ULuauBehavior::LuauSlot209_HideQuestObjects()
{
}

// Not shipping functions: helpers for the components' inlined game-data writes (see the header).
void ULuauBehavior::SetGameDataBool(FName Field, bool Value)
{
	if (GameDataRef.Holder == nullptr)
	{
		return;
	}
	const TOptional<FNetVarRef> Leaf = GameDataRef.FindLeaf(Field, false); // 0x1446b9ff0
	if (Leaf.IsSet())
	{
		NetVarSetBool(Leaf.GetValue(), Value); // 0x1446bdc30
	}
}

void ULuauBehavior::SetGameDataNumber(FName Field, float Value)
{
	if (GameDataRef.Holder == nullptr)
	{
		return;
	}
	const TOptional<FNetVarRef> Leaf = GameDataRef.FindLeaf(Field, false);
	if (Leaf.IsSet())
	{
		NetVarSetNumber(Leaf.GetValue(), Value); // 0x1446bd840
	}
}

void ULuauBehavior::SetGameDataBytes(FName Field, const TArray<uint8>& Value)
{
	if (GameDataRef.Holder == nullptr)
	{
		return;
	}
	const TOptional<FNetVarRef> Leaf = GameDataRef.FindLeaf(Field, false);
	if (Leaf.IsSet())
	{
		NetVarSetBytes(Leaf.GetValue(), Value); // 0x144799a10
	}
}

void ULuauBehavior::SetGameDataString(FName Field, const FString& Value)
{
	if (GameDataRef.Holder == nullptr)
	{
		return;
	}
	const TOptional<FNetVarRef> Leaf = GameDataRef.FindLeaf(Field, false);
	if (Leaf.IsSet())
	{
		NetVarSetString(Leaf.GetValue(), Value); // 0x1446bd9e0
	}
}
