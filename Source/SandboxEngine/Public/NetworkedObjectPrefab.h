// @wip (CL 31419 delta)
// NOTE: (mc helper #44) Prefab net var node "NetworkedObjectPrefab" (shipping name: the ImGui view 0x144727ec0[22284] titles it so, ANSI 0x1480500b0[22284])
// NOTE:   and its lazily decoded data. Native, non-reflected. Offsets are shipping offsets; member names are the node's child keys (shipping
// NOTE:   strings, bound by 0x14471cc50[22284]) or the ImGui labels where those exist, otherwise INFERRED.
// NOTE: Done: the node / data layouts, GetData 0x1447236c0[22284], the scalar part of DecodeData 0x1447c1f80, the record -> node lookup every
// NOTE:   caller inlines (GetPrefabNode).
// NOTE: Left: the Components / OutgoingConnections / References / +0x110 container types (and so the data copy 0x1446bebc0[22284] and dtor
// NOTE:   0x1447498a0), the factory 0x144709620[22284], ctor 0x144716fe0[22284], dtor 0x1447ae8e0, the binders 0x14471cc50[22284] / 0x1447b4ac0.
#pragma once

#include "CoreMinimal.h"
#include "NetVarRef.h"
#include "NetVarStore.h"
#include "NetworkedVariable.h"

// The rotation node (FNetworkedRotation, type 8) is declared in NetVars NetworkedVariable.h (moved there by mc helper #48).

// The "__metadata" child's decoded values (= FNetworkedObjectPrefabData +0x80, copied as one struct by 0x1447c1f80; passed to the
// metadata node ctor 0x1447a34a0 by the prefab ctor). Shipping sizeof 0x20. Defaults from the data ctor 0x1447474b0.
struct FNetworkedObjectPrefabMetadata
{
	bool bIsInteractable;     // +0x00 "isInteractable" (data ctor: 1)
	FString FolderName;       // +0x08 "folderName" (data ctor: TEXT(""))
	int32 OrderPriority;      // +0x18 "orderPriority" (number child, truncated with cvttss2si; data ctor: 0)
};

// "__metadata" child node (INFERRED class name). Shipping sizeof 0xE0 (Malloc 0xE0 in 0x144716fe0[22284], ctor 0x1447a34a0, stats 0x14479ef20).
// Decoded in place by DecodeData (no +0x19 flag check there).
class FNetworkedObjectPrefabMetadataNode : public FNetworkedObjectBase
{
public:
	// 0x1447a34a0 (Malloc 0xE0, base ctor with the "ObjectMetaData" type id)
	SANDBOXENGINE_API explicit FNetworkedObjectPrefabMetadataNode(const FName& InName);
	// 0x1447b4ab0: caches the three children (creating defaults when missing) and decodes them into Data.
	SANDBOXENGINE_API void BindChildren();

	uint64 UnknownA0 = 0;                     // +0xA0 not written by the metadata ctor 0x1447a34a0 (only zeroed by the allocation)
	FNetworkedObjectPrefabMetadata Data;      // +0xA8
	FNetworkedBool* IsInteractableChild;           // +0xC8 child "isInteractable"
	FNetworkedNumber* OrderPriorityChild;          // +0xD0 child "orderPriority"
	FNetworkedString* FolderNameChild;             // +0xD8 child "folderName"
};

// One "props" entry of a script component ({"key": ..., "_value": ...}). Value points at the "_value" node of the prefab's net var tree.
struct FNetworkedObjectPrefabComponentProp
{
	FString Key;
	FNetworkedVariable* Value = nullptr;
};

// One "components" entry: a Luau script component of the prefab (0x30-byte element: key + {props, script, serverOnly}).
struct FNetworkedObjectPrefabComponent
{
	FName Key;                                          // the component child's name (e.g. "gamemode.luau")
	TArray<FNetworkedObjectPrefabComponentProp> Props;  // "props"
	FString Script;                                     // "script" (file under the project's Scripts folder)
	bool bServerOnly = false;                           // "serverOnly"
};

// One "outgoingConnections" route (0x50-byte element, five FStrings in the shipping order of 0x1446c94f0[22284]):
// outgoingConnections.<SourceComponent>.<TargetIdx>.<TargetComponent>.<TargetFunction> = "<SourceEvent>".
struct FNetworkedObjectPrefabConnection
{
	FString TargetIdx;        // level-2 key (the target prefab's idx)
	FString TargetFunction;   // level-4 key
	FString SourceEvent;      // level-4 string value
	FString TargetComponent;  // level-3 key
	FString SourceComponent;  // level-1 key
};

// One "references" entry (0x1446bfd70[22284]: {node name, raw bytes, decoded flag, decoded objects}). The bytes are the serialized external definitions
// of a script component (NetworkedRawData), decoded by the Luau behavior that owns the script.
struct FNetworkedObjectPrefabReference
{
	FName Name;
	TArray<uint8> Bytes;
	bool bDecoded = false;
};

// Net var type ids of the two SandboxEngine node types (shipping 0x149C09DF0[22284] / 0x149C09FDA[22284], assigned by the registrars 0x14470e940[22284] /
// 0x14470e4f0[22284] that USandboxEngine::Initialize runs once).
extern SANDBOXENGINE_API uint8 GNetVarTypeId_ObjectPrefab;
extern SANDBOXENGINE_API uint8 GNetVarTypeId_ObjectMetaData;
// 0x14470e940[22284] + 0x14470e4f0[22284]: registers "ObjectPrefab" and "ObjectMetaData" (type tables and JSON decoders). Runs once.
SANDBOXENGINE_API void RegisterNetworkedObjectPrefabTypes();

// The prefab node's decoded data (node +0xA8). Shipping sizeof 0x160: copy ctor 0x1446bebc0[22284], default ctor 0x1447474b0, dtor 0x1447498a0.
// Read by 50 callers through GetData (UPrefabComponent transform, the net event name prefix Idx of the Luau components, ...).
// Non-copyable here until the container types below are known (shipping copies them member-wise in 0x1446bebc0[22284]).
struct FNetworkedObjectPrefabData
{
	// default ctor 0x1447474b0, copy ctor 0x1446bebc0[22284] (member-wise), dtor 0x1447498a0
	FNetworkedObjectPrefabData() = default;

	FName PrefabType;                          // +0x00 FName of the "prefabType" string child (FName(Len, Data, FNAME_Add) 0x141149ae0)
	uint64 Unknown08;                          // +0x08 copied by 0x1446bebc0[22284], zeroed by 0x1447474b0, not written by the decoder; use unknown
	// TODO(ida31419 0x1447c1f80): CL 31419 stores an FGuid here (FGuid::Parse 0x1410fbde0 of the "idx" child, zero on failure) and the Luau
	// components build their net event prefix as Guid.ToString(EGuidFormats::DigitsWithHyphens) (0x1410e9f00, e.g. UEventComponent slot 200
	// 0x1453e9170). Still the CL 22284 string here; client and server both use it, so the event names agree within this build.
	FString Idx;                               // +0x10 "idx" string: the prefab's id. Luau components prefix their net event names with it
	FString Name;                              // +0x20 "name" (ImGui "Name")
	FVector Position;                          // +0x30 "position" (ImGui "Position")
	FRotator Rotation;                         // +0x48 "rotation" (ImGui "Rotation", P/Y/R)
	FVector Scale;                             // +0x60 "scale" (ImGui "Scale"; UPrefabComponent::BP_SetEditorAbsoluteScale writes it)
	bool bServerOnly;                          // +0x78 "serverOnly" (ImGui "Server Only")
	uint8 Pad79[7];                            // +0x79
	FNetworkedObjectPrefabMetadata Metadata;   // +0x80 "__metadata"
	// "components" (ImGui "Components"): one entry per script component child, decoded by 0x1447c1af0 (0x30-byte elements: key + component data).
	TArray<FNetworkedObjectPrefabComponent> Components; // +0xA0
	// "outgoingConnections" (ImGui "Outgoing Connections"): rebuilt by the decoder from the 4-level object (+0x260), 0x50-byte elements
	// (five FStrings, add 0x1446c94f0[22284]).
	TArray<FNetworkedObjectPrefabConnection> OutgoingConnections; // +0xB0
	// "references": every child of the references object (+0x268) by name, value built by 0x1446bfd70[22284] (Reset 0x14471d180[22284], Emplace 0x14470ad90[22284]).
	TMap<FName, FNetworkedObjectPrefabReference> References; // +0xC0
	// +0x110 a TSet/TMap (copy 0x142faf1c0, dtor 0x14104bd60) that neither the decoder nor any binder writes; kept as its empty state.
	TMap<FName, int32> Unknown110;               // +0x110
};

// "NetworkedObjectPrefab". Shipping sizeof 0x278 (factory 0x144709620[22284]: Malloc 0x278, ctor 0x144716fe0[22284](this, Name, InitialData) on the
// object base ctor 0x1446c5690 with type 9, vtable 0x14804fc30[22284] {dtor 0x1447ae8e0, 0x140faae90}, stats 0x1446bc8c0[22284], then the binder
// 0x14471cc50[22284](Context, Node), which caches the typed children below and tail-calls DecodeData).
class FNetworkedObjectPrefab : public FNetworkedObjectBase
{
public:
	// 0x144716fe0[22284] (Malloc 0x278; base ctor 0x1446c5690 with the type id registered by USandboxEngine::Initialize)
	SANDBOXENGINE_API explicit FNetworkedObjectPrefab(const FName& InName);
	// 0x1447b4ac0 (deserialize) / 0x14471cc50[22284] (JSON): makes sure every typed child exists (with its default when missing), caches them, then
	// DecodeData (0x1447c1f80 tail call).
	SANDBOXENGINE_API void BindChildren();

	// 0x1447236c0[22284]: decodes on first use (Flag19 is the "decoded" flag), then returns &Data. Out of line in shipping (50 callers).
	SANDBOXENGINE_API FNetworkedObjectPrefabData* GetData();
	// 0x1447c1f80: refreshes Data from the cached children (also called directly by the binders and 13 call sites).
	SANDBOXENGINE_API void DecodeData();

	uint64 UnknownA0 = 0;                      // +0xA0 not written by the ctor 0x144716fe0[22284] (only zeroed by the allocation)
	FNetworkedObjectPrefabData Data;           // +0xA8
	FNetworkedVector3* PositionChild;               // +0x208 child "position"
	FNetworkedRotation* RotationChild;              // +0x210 child "rotation"
	FNetworkedVector3* ScaleChild;                  // +0x218 child "scale"
	FNetworkedString* IdxChild;                     // +0x220 child "idx" (string, Unknown48 0x200)
	FNetworkedObject* ServerDataChild;              // +0x228 child "serverData"
	FNetworkedObject* GameDataChild;                // +0x230 child "gameData"
	FNetworkedString* NameChild;                    // +0x238 child "name" (the binder stores it twice)
	FNetworkedBool* ServerOnlyChild;                // +0x240 child "serverOnly"
	FNetworkedString* PrefabTypeChild;              // +0x248 child "prefabType" (string, Unknown48 0x64)
	// +0x250 child "components": an object node (type 1 Object; shipping gives it its own vtable 0x1480B0090[22284] and caches its decoded entries at
	// +0xA0, decoder 0x1447c1af0). Decoded here straight from its children, which also survives the type-1 clone.
	FNetworkedObjectBase* ComponentsChild;
	uint64 Unknown258;                         // +0x258 not written by the ctor or the binders; use unknown
	FNetworkedObject* OutgoingConnectionsChild;     // +0x260 child "outgoingConnections"
	FNetworkedObject* ReferencesChild;              // +0x268 child "references"
	FNetworkedObjectPrefabMetadataNode* MetadataChild; // +0x270 child "__metadata"
};

// The lookup every caller inlines before GetData (e.g. 0x145432a10, 0x144751610, 0x14540de30): the record of Id in the pool its PoolSelect
// names (Records1 if non-zero, else Records0; no bounds check), then the record's node, used as the prefab node without a type check.
FORCEINLINE FNetworkedObjectPrefab* GetPrefabNode(const FNetVarId& Id)
{
	FNetVarRecord* Record = (Id.Local.PoolSelect != 0 ? Id.StoreData->Records1 : Id.StoreData->Records0).GetData()[Id.Local.Index];
	return static_cast<FNetworkedObjectPrefab*>(Record->Node);
}

#if !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(FNetworkedObjectPrefabMetadata) == 0x20, "shipping sizeof 0x20");
static_assert(STRUCT_OFFSET(FNetworkedObjectPrefabMetadata, FolderName) == 0x08 && STRUCT_OFFSET(FNetworkedObjectPrefabMetadata, OrderPriority) == 0x18,
	"FNetworkedObjectPrefabMetadata layout");
static_assert(sizeof(FNetworkedObjectPrefabMetadataNode) == 0xE0, "shipping sizeof 0xE0");
static_assert(STRUCT_OFFSET(FNetworkedObjectPrefabMetadataNode, Data) == 0xA8 && STRUCT_OFFSET(FNetworkedObjectPrefabMetadataNode, IsInteractableChild) == 0xC8
	&& STRUCT_OFFSET(FNetworkedObjectPrefabMetadataNode, FolderNameChild) == 0xD8, "FNetworkedObjectPrefabMetadataNode layout");
static_assert(sizeof(FNetworkedObjectPrefabData) == 0x160, "shipping sizeof 0x160");
static_assert(STRUCT_OFFSET(FNetworkedObjectPrefabData, Idx) == 0x10 && STRUCT_OFFSET(FNetworkedObjectPrefabData, Name) == 0x20
	&& STRUCT_OFFSET(FNetworkedObjectPrefabData, Position) == 0x30 && STRUCT_OFFSET(FNetworkedObjectPrefabData, Rotation) == 0x48
	&& STRUCT_OFFSET(FNetworkedObjectPrefabData, Scale) == 0x60 && STRUCT_OFFSET(FNetworkedObjectPrefabData, bServerOnly) == 0x78
	&& STRUCT_OFFSET(FNetworkedObjectPrefabData, Metadata) == 0x80 && STRUCT_OFFSET(FNetworkedObjectPrefabData, Components) == 0xA0
	&& STRUCT_OFFSET(FNetworkedObjectPrefabData, OutgoingConnections) == 0xB0 && STRUCT_OFFSET(FNetworkedObjectPrefabData, References) == 0xC0
	&& STRUCT_OFFSET(FNetworkedObjectPrefabData, Unknown110) == 0x110, "FNetworkedObjectPrefabData layout");
static_assert(sizeof(FNetworkedObjectPrefab) == 0x278, "shipping sizeof 0x278");
static_assert(STRUCT_OFFSET(FNetworkedObjectPrefab, Data) == 0xA8 && STRUCT_OFFSET(FNetworkedObjectPrefab, PositionChild) == 0x208
	&& STRUCT_OFFSET(FNetworkedObjectPrefab, IdxChild) == 0x220 && STRUCT_OFFSET(FNetworkedObjectPrefab, NameChild) == 0x238
	&& STRUCT_OFFSET(FNetworkedObjectPrefab, PrefabTypeChild) == 0x248 && STRUCT_OFFSET(FNetworkedObjectPrefab, ComponentsChild) == 0x250
	&& STRUCT_OFFSET(FNetworkedObjectPrefab, OutgoingConnectionsChild) == 0x260 && STRUCT_OFFSET(FNetworkedObjectPrefab, MetadataChild) == 0x270,
	"FNetworkedObjectPrefab layout");
#endif
