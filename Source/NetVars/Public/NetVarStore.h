// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// NetVars node store (bin0 helper #8). Plain native C++ (no reflection). Offsets are shipping offsets; type names are INFERRED (no RTTI),
// except where a shipping string is cited. Only what the reconstructed functions read is modelled; the rest is padding (each block says what is known about it).
// Moved here from NetVarRef.h (bin0 helpers #6/#7 modelled ChildCache/ParentIndices/ParentOverrides/the record pools; #8 added the pending maps,
// the record classes, FNetVarIndex and FNetVarStoreSet).
#pragma once

#include "CoreMinimal.h"
#include "Misc/Optional.h"
#include "NetVarRef.h"

struct FNetVarMessage3Entry; // NetVarEndpoint.h (mc helper #52)

class FNetVarRefTracker;
class FNetworkedObject;
class FNetVarStoreInstance;
class UNetVarSystem;

// Type ids with children (object, array). TArray<bool> 0x149d23998, indexed by Type - 1 (ids start at 1). Every type registrar pushes one entry:
// Object 0x1447106e9[22284] = 1, Array 0x1447102a9[22284] = 1, Bool 0x14470fe69[22284] / Number 0x14470f1a9[22284] / String 0x14470fa29[22284] / Type6 0x14470f5e9[22284] / Vector3 0x144710f69[22284] /
// Rotation 0x144710b29[22284] = 0 (and 1 from the two registrars ending 0x14470e917[22284] / 0x14470ed67[22284]). Read by the store insert 0x1446ee760 / 0x1446ee930.
// (bin0 helper #10) Defined in NetworkedVariable.cpp, ahead of the registration object (same TU, so the static-init order is safe); the 8 registrars push it.
extern NETVARS_API TArray<bool> GNetVarTypeHasChildren;

// 2-byte record index returned by the store functions. Returned through a hidden pointer in shipping (0x1446ccbc0, 0x1446cbd60, 0x1446ee760,
// 0x14466d450[22284] all write *rdx and return rdx), which MSVC x64 only does for a class with a user-provided constructor; hence a class, not uint16.
struct FNetVarIndex
{
	explicit FNetVarIndex(uint16 InValue = 0) : Value(InValue) {}

	uint16 Value;
};

// Per-node record in the store (shipping stats name "DataNode", 0x14801CBF0[22284], passed by the allocator 0x1446bbca0). Shipping sizeof 0x10,
// vtable 0x1480df498 (3 slots). Allocated for value nodes; base of FNetVarObjectRecord (whose dtor 0x1446caf90 restores this vtable).
class NETVARS_API FNetVarRecord
{
public:
	// slot 0, 0x1446caf60 (scalar deleting dtor, sized delete 0x10)
	virtual ~FNetVarRecord() {}
	// slot 1, 0x140faae90 (`xor eax,eax; ret`): the record kind (0 value, 1 object, 2 State); NetVarDeleteRecord 0x14463d3e0[22284] selects the
	// allocation-stats untrack with it. Name kept for the existing callers.
	virtual int32 UnknownSlot1() const { return 0; }
	// slot 2, 0x140faaeb0 (`xor al,al; ret`). Called before every child access (0x1446e0e80, 0x14466d450[22284], 0x1446e7d90), mostly with the result unused.
	virtual bool IsObject() const { return false; }

	FNetworkedVariable* Node = nullptr;  // +0x08 the node this record describes (owned elsewhere: PendingNodes, then the parent's Children)
};

// Record of a node with children (shipping stats name "DataTree", 0x14801CBE0[22284], passed together with "DataNode" by the allocator 0x1446bbd20).
// Shipping sizeof 0x70, vtable 0x1480df4b0 (4 slots).
class NETVARS_API FNetVarObjectRecord : public FNetVarRecord
{
public:
	// slot 0, 0x1446caf90: member dtors, then the base vtable, sized delete 0x70.
	virtual ~FNetVarObjectRecord() override {}
	// slot 1, 0x140fb5fe0 (`mov eax,1; ret`)
	virtual int32 UnknownSlot1() const override { return 1; }
	// slot 2, 0x140b9c1f0 (`mov al,1; ret`)
	virtual bool IsObject() const override { return true; }
	// slot 3 (new), 0x140faaeb0 (`xor al,al; ret`): "is a State record" (true only in FNetVarStateRecord; CollectChanges 0x144657620[22284] /
	// UnlinkNode 0x14466de50[22284] branch on it). Called with the result unused in 0x14466d450[22284] / 0x1446e7d90. Name kept for the existing callers.
	virtual bool UnknownSlot3() const { return false; }

	TArray<uint16> ChildIds;             // +0x10 child record indices in insertion order
	TMap<FName, uint16> ChildIndices;    // +0x20 child name -> child record index (TSet stride 20; 0x1446e0e80 reads the value as a word)
};

// (bin0 helper #10) The store's ROOT record (shipping stats name "State", 0x147380104[22284], passed by its allocator 0x1446bbfb0). Shipping sizeof 0x100
// (operator new 0x100), vtable 0x1480df4d0 (4 slots). Created by the store data ctor 0x1446c4ad0 for the "root" node; pool 1 index 0.
class NETVARS_API FNetVarStateRecord : public FNetVarObjectRecord
{
public:
	// slot 0, 0x1446cb010: frees the +0xB0 set, the four arrays +0xA0..+0x70, then the object record members; sized delete 0x100.
	virtual ~FNetVarStateRecord() override {}
	// slot 1, 0x14102c390 (`mov eax,2; ret`)
	virtual int32 UnknownSlot1() const override { return 2; }
	// slot 2 = 0x140b9c1f0 (IsObject, true; same entry as FNetVarObjectRecord). slot 3, 0x140b9c1f0 (`mov al,1; ret`)
	virtual bool UnknownSlot3() const override { return true; }

	// 0x1446bbfb0's path (the root record): every member default-initialized (= the allocator's zeroed arrays and empty set).
	FNetVarStateRecord() = default;
	// (mc helper #29) 0x1446c30e0: promotes an object record to a State record. Takes over Source's node, child list and child map, then
	// deletes Source (vslot 0, flag 1). Called by MakeStateRecord 0x1446e6800 only.
	explicit FNetVarStateRecord(FNetVarObjectRecord* Source);

	// (mc helper #56) 0x144081320 (this, Name by value, &OutPendingIndex): PendingAddsByName lookup; true (and OutPendingIndex set) only when the
	// found pending index is also in PendingAddIds. Caller: FNetVarStoreData::ReplaceNode 0x1446f9fa0. Name INFERRED.
	bool FindPendingAdd(FName Name, uint16& OutPendingIndex) const;

	// +0x70..+0xA0 four TArrays (only their storage is freed by 0x1446cb010). Names INFERRED.
	TArray<uint16> StateChildIds;          // +0x70 linked children promoted to State records (MakeStateRecord 0x1446e6800: word Add)
	TArray<uint16> PendingRemoveIds;       // +0x80 linked children queued for removal (read by 0x144664330[22284] as words into the kind-2 op). (mc helper #39)
	TArray<uint16> PendingAddIds;          // +0x90 pending indices queued as new children (QueuePendingAdd 0x1446f8ca0: word Add)
	TArray<uint16> PendingReplacementIds;  // +0xA0 pending replacements (QueueReplacement 0x1446cbe60: word Add at +0xA0)
	// +0xB0 pending child name -> pending index (QueuePendingAdd: Add 0x1446b8b80, the same TMap<FName, uint16> Add as ChildIndices). Its
	// default ctor is exactly the allocator's state (MaxBits 128 at +0xDC, FirstFree -1 at +0xE0, 0x1446bbfb0 / 0x1446c30e0).
	TMap<FName, uint16> PendingAddsByName; // +0xB0
};

// (mc helper #39) One queued add as collected by FNetVarStoreData::CollectPendingChanges 0x144664330[22284] (4-byte element: low word = linked parent
// index, high word = pending index; 0x1419b35a0 growth). Names INFERRED.
struct FNetVarPendingAdd
{
	uint16 ParentIndex = 0; // +0x00
	uint16 PendingIndex = 0; // +0x02
};

// (mc helper #48) One queued value replacement as collected by FNetVarStoreData::CollectPendingReplacements 0x144664570[22284] (4-byte element: low
// word = linked index (PendingReplacementTargets value), high word = pending index; 0x1419b35a0 growth). Names INFERRED.
struct FNetVarPendingReplacement
{
	uint16 Index = 0;        // +0x00
	uint16 PendingIndex = 0; // +0x02
};

// (mc helper #39) Value of FNetVarStoreData::Unknown4F8 (pair stride 40 with a uint16 key: 24 value bytes at +0x08). NOTE: the
// value type is not identified: the only reader found is the inlined Contains on the key in UNetVarSystem::CollectChanges 0x144657620[22284],
// and no reconstructed function writes +0x4F8 (its writer was not identified); the 24 value bytes are kept opaque.
struct FNetVarUnknown4F8Value
{
	uint64 Unknown[3] = {};
};

// Cached child entry (value of FNetVarStoreData::ChildCache's inner map). Pair stride 56 in 0x1446401d0[22284]: FName +0x00, this struct +0x08..+0x2F.
// Copy ctor 0x1446495b0[22284] (Id = 24 bytes, then a TArray copy of 24-byte elements).
// (bin0 helper #12) A name can resolve to nodes in several stores: Id is the candidate whose store has the highest FNetVarStore::Unknown00
// (store priority; the tracker's store has -1), Unknown18 holds the others (0x144652150[22284]).
struct FNetVarChildCacheEntry
{
	// 0x144652150[22284] (this, &NewId) -> bool. False if NewId is already in Unknown18 (== of NetVarRef.h). If NewId's store priority is higher
	// than Id's, the old Id goes into Unknown18 and NewId becomes Id (true); otherwise NewId is appended (false). Name INFERRED.
	bool AddCandidate(const FNetVarId& NewId);

	FNetVarId Id;                          // +0x00 the active candidate (copied into the ref's Id by FindChild)
	TArray<FNetVarId> Unknown18;           // +0x18 the shadowed candidates (0x144652150[22284]); name kept for layout #1's asserts
};

// (mc helper #52) Value of FNetVarStoreObserver::Values (pair stride 56 with a uint16 key and the hash links: value at element +0x08). Emplaced
// by 0x1446b81e0 (TSet Emplace: Original copied only when set, OriginalValue moved only when set = TOptional copy/move). Names INFERRED.
struct FNetVarObservedValue
{
	TOptional<FNetVarLocalId> Original;      // +0x00 [+0x08] (+0x04 is-set) {1, Index} from QueueReplacement 0x1446cbe60
	TOptional<TArray<uint8>> OriginalValue;  // +0x08 [+0x10] (+0x18 is-set) the value written by NetVarWriteValue 0x1446def30
	FNetVarLocalId Current;                  // +0x20 [+0x28] the record that holds the value now ({0, PendingIndex} or {1, Index})
};

// (mc helper #52) Element of FNetVarStoreObserver::AddedChildren (4 bytes; compared field by field in 0x1446f1e40 and 0x1446f8ca0's AddUnique).
struct FNetVarObservedAdd
{
	uint16 ParentIndex = 0;  // +0x00
	uint16 PendingIndex = 0; // +0x02

	friend bool operator==(const FNetVarObservedAdd& A, const FNetVarObservedAdd& B)
	{
		return A.ParentIndex == B.ParentIndex && A.PendingIndex == B.PendingIndex;
	}
};

// (mc helper #52) Key of FNetVarStoreObserver::RemovedChildren: {uint16 +0x00, FName +0x04} (pair stride 40 with a TArray<uint8> value at
// +0x10). Hash = HashCombineFast(ParentIndex, GetTypeHash(Name)) (0x1446f1e40: GetTypeHash_FName + Number, then x ^ (h + 0x9E3779B9 +
// (x << 6) + (x >> 2))); equality = the word and the FName's 8 bytes. Names INFERRED.
struct FNetVarObservedChildKey
{
	uint16 ParentIndex = 0; // +0x00
	FName Name;             // +0x04

	friend bool operator==(const FNetVarObservedChildKey& A, const FNetVarObservedChildKey& B)
	{
		return A.ParentIndex == B.ParentIndex && A.Name == B.Name;
	}
	friend uint32 GetTypeHash(const FNetVarObservedChildKey& Key)
	{
		return HashCombineFast((uint32)Key.ParentIndex, GetTypeHash(Key.Name));
	}
};

// (mc helper #52) The observer at FNetVarStoreData +0x3B0: while one is attached, the store reports value replacements and child adds/removes
// to it, keeping each changed value's original (serialized with NetVarWriteValue). Layout from its users: QueueReplacement 0x1446cbe60,
// the value setters (0x1446cca20), UnqueueReplacement (0x1446f0b10), QueuePendingAdd 0x1446f8ca0 (+0x58 AddUnique), UnqueuePendingAdd
// (0x1446f1e40). NOTE: the store ctors (0x1446c3f20 / 0x1446c4ad0) leave
// FNetVarStoreData +0x3B0 null and no reconstructed function writes it (the writer was not identified), so the observer is never attached
// here; its owner, its size beyond 0xC8 and the reader of the recorded changes are unknown for the same reason. Names INFERRED.
class NETVARS_API FNetVarStoreObserver
{
public:
	FNetVarStoreObserver(const FNetVarStoreObserver&) = delete;
	FNetVarStoreObserver& operator=(const FNetVarStoreObserver&) = delete;

	// 0x1446cca20 (this, Index, Node, PendingIndex): a value set on linked node Index that already has the pending replacement PendingIndex
	// (NetVarSetBool / Number / String, the vector setter, 0x1446f9fa0; Node = the pending node, before the write). First report only.
	void OnPendingValueSet(uint16 Index, FNetworkedVariable* Node, uint16 PendingIndex);
	// 0x1446f0b10 (this, Key, PendingIndex): called by UnqueueReplacement 0x1446f0ed0 with (ParentIndex, PendingIndex) (shipping passes the
	// parent index here, while QueueReplacement keys the entry by the replaced index).
	void OnReplacementUnqueued(uint16 Key, uint16 PendingIndex);
	// 0x1446f1e40 (this, ParentIndex, PendingIndex): called by UnqueuePendingAdd 0x1446f0130. Drops a recorded add, else records the removal.
	void OnPendingAddUnqueued(uint16 ParentIndex, uint16 PendingIndex);

	FNetVarStoreData* Data;                                          // +0x00 (records read at +0x198 / +0x1B0)
	TMap<uint16, FNetVarObservedValue> Values;                       // +0x08 (Emplace 0x1446b81e0, Remove 0x1446f0860)
	TArray<FNetVarObservedAdd> AddedChildren;                        // +0x58 (AddUnique in 0x1446f8ca0, Add 0x1419b35a0)
	TMap<FNetVarObservedChildKey, TArray<uint8>> RemovedChildren;    // +0x68 (Emplace 0x1446b7fe0)
	// (mc helper #56) +0xB8 linked indices queued for removal: Add in QueuePendingRemove 0x14467ce40[22284] (0x1419aecb0[22284] growth), every copy dropped
	// by UnqueuePendingRemove 0x1446f7d40 (inlined RemoveAll). Name INFERRED.
	TArray<uint16> QueuedRemoves;                                     // +0xB8
};

// The store's data block = FNetVarStore +0x08 (store offset in brackets). `this` of 0x1446ee760 / 0x14466d450[22284]. Never instantiated here (store ctor 0x1446c3f20).
class NETVARS_API FNetVarStoreData
{
public:
	// 0x1446c4ad0 (bin0 helper #10): both record pools start as {nullptr}; the "root" FNetworkedObject and its "State" record (0x1446bbfb0) are
	// created, the record goes to pool 1 (index 0), into NodeRecords, and its index into Unknown1D0. Shipping splits the member inits between
	// 0x1446c4ad0 (data +0x000..+0x4F8) and the store ctor 0x1446c3f20 (+0x4F8..+0x668); here they are all default member initializers.
	// Non-copyable (owns nodes through PendingNodes); needed because NETVARS_API would otherwise instantiate the implicit copy of
	// TMap<uint16, FNetVarNodePtr> (as for FNetworkedObjectBase).
	FNetVarStoreData();
	FNetVarStoreData(const FNetVarStoreData&) = delete;
	FNetVarStoreData& operator=(const FNetVarStoreData&) = delete;

	// 0x1446ee760 (this, ret, &Node): records Node and its whole subtree as PENDING records (pool 0); ownership of Node moves into PendingNodes.
	FNetVarIndex AddPendingNode(FNetVarNodePtr& Node);
	// 0x1446ee930 (this, ret, Node): the recursive part for children (the parent node keeps owning them).
	FNetVarIndex AddPendingChild(FNetworkedVariable* Node);
	// 0x14466d450[22284] (this, ret, ParentIndex, PendingIndex): moves the pending record to pool 1 under ParentIndex and the node into the parent node's Children.
	FNetVarIndex LinkPendingNode(uint16 ParentIndex, uint16 PendingIndex);
	// 0x1446e7d90 (this, ret, ParentIndex, PendingIndex): the recursive part for children (no node move).
	FNetVarIndex LinkPendingChild(uint16 ParentIndex, uint16 PendingIndex);
	// 0x1446ccbc0: Records0[NextFreeIndex0] = Record, returns that index and advances to the next null slot (Add(nullptr) at the end).
	FNetVarIndex AddPendingRecord(FNetVarRecord* Record);
	// 0x1446cbd60: same on pool 1.
	FNetVarIndex AddRecord(FNetVarRecord* Record);
	// 0x14467cab0[22284]: shipping body is an empty iteration over ParentIndices; Index is not read.
	void VisitParentIndices(uint16 Index);
	// (bin0 helper #13) 0x1446e3c30 (this, Index): PendingReplacements.Contains(Index). Name INFERRED.
	bool HasPendingReplacement(uint16 Index) const;
	// (bin0 helper #13) 0x1446cbe60 (this, Index, PendingIndex): records PendingIndex (a pending node from AddPendingNode) as the replacement of
	// linked node Index, then reports it to the Observer (+0x3B0) when set (mc helper #52). Name INFERRED.
	void QueueReplacement(uint16 Index, uint16 PendingIndex);
	// (mc helper #29) 0x1446e5350 (this, Index): Unknown1D0.Contains(Index), i.e. Index already has a State record. Name INFERRED.
	bool IsStateRecord(uint16 Index) const;
	// (mc helper #29) 0x1446e6800 (this, Index): replaces linked record Index by a State record (parents first). Name INFERRED.
	void MakeStateRecord(uint16 Index);
	// (mc helper #29) 0x1446f8ca0 (this, ParentIndex, PendingIndex): queues pending node PendingIndex (from AddPendingNode) as a new child of
	// linked node ParentIndex. Callers: UNetVarSystem::LoadJsonFileIntoRef 0x1446e5630 and 9 more. Name INFERRED.
	void QueuePendingAdd(uint16 ParentIndex, uint16 PendingIndex);
	// (mc helper #39) 0x1446e5400 (this, Index): PendingAddIndices.Contains(Index). Name INFERRED.
	bool IsPendingAdd(uint16 Index) const;
	// (mc helper #39) 0x1446f0130 (this, ParentIndex, PendingIndex): undoes QueuePendingAdd once the add was collected (only when PendingIndex is
	// still a pending add): PendingParentLinks / State lists / name map entries dropped, the subtree unmarked, then ReleaseIdleState(ParentIndex).
	void UnqueuePendingAdd(uint16 ParentIndex, uint16 PendingIndex);
	// (mc helper #39) 0x1446ebee0 (this, Index): for a non-root State record whose four State lists are all empty, 0x1446f7b40. Name INFERRED.
	void ReleaseIdleState(uint16 Index);
	// (mc helper #39) 0x1446f7b40 (this, Index): drops Index from Unknown1D0 and from its parent State record's StateChildIds, then replaces the
	// State record by an object record (0x1446bbde0). The inverse of MakeStateRecord. Name INFERRED.
	void DemoteStateRecord(uint16 Index);
	// (mc helper #39) 0x144664330[22284] (this, Index, Record, &OutAdds, &OutRemoves): collects the State record's queued adds ({Index, pending}, each
	// unqueued right away via 0x1446f0130) and removals, then recurses into its State children (+0x70). Name INFERRED.
	void CollectPendingChanges(uint16 Index, FNetVarRecord* Record, TArray<FNetVarPendingAdd>& OutAdds, TArray<uint16>& OutRemoves);
	// (mc helper #39) 0x1446e1fa0 (this, ret, &LocalId): the node names from LocalId up to (excluding) the root, root first. Pool 1 climbs
	// ParentIndices; pool 0 climbs PendingParents, or PendingParentLinks (switching to pool 1) when it has no pending parent. Name INFERRED.
	TArray<FString> GetLocalPath(const FNetVarLocalId& LocalId);
	// (mc helper #48) 0x144664570[22284] (this, Record, &Out, bUnqueue): over a copy of the State record's PendingReplacementIds (+0xA0) appends
	// {PendingReplacementTargets[Pending], Pending}, recurses into a copy of its StateChildIds (+0x70, pool 1 records), then with bUnqueue
	// unqueues each of its own replacements (0x1446f0ed0). Callers: UNetVarSystem::CollectValueUpdates 0x1446719e0[22284] and 2 more. Name INFERRED.
	void CollectPendingReplacements(FNetVarRecord* Record, TArray<FNetVarPendingReplacement>& Out, bool bUnqueue);
	// (mc helper #48) 0x1446f0ed0 (this, PendingIndex): undoes QueueReplacement for a queued replacement (no-op otherwise): the three pending
	// replacement maps and the parent State record's PendingReplacementIds drop it, then ReleaseIdleState(parent). Name INFERRED.
	void UnqueueReplacement(uint16 PendingIndex);
	// (mc helper #39) 0x1446e84e0 (this, PendingIndex): frees a pending record and its pending children's records (PendingParents entries
	// dropped), lowering NextFreeIndex0; the nodes are not touched. Name INFERRED.
	void FreePendingRecord(uint16 PendingIndex);
	// (mc helper #52) 0x1446b56d0 (this, Gaps by value, &Root): the client snapshot load (FNetVarStoreInstance::ApplySnapshot 0x144672820[22284]).
	// Deletes the linked root record (0x14463d3e0[22284]) and empties Records1 to one null slot (NextFreeIndex1 = 0), makes Root the RootNode (the
	// old one released), relinks the tree through 0x144668f70[22284] skipping the sender's unused index runs (Gaps), then moves NextFreeIndex1 to
	// the next null slot. Other old records and NodeRecords entries are not touched (as shipping). Name INFERRED.
	void LoadSnapshot(TArray<FNetVarMessage3Entry> Gaps, FNetVarNodePtr& Root);
	// (mc helper #39) 0x1446e87e0 (this, ret, PendingIndex): FreePendingRecord, then takes the node out of PendingNodes (entry removed
	// 0x1446f09b0). Name INFERRED.
	FNetVarNodePtr TakePendingNode(uint16 PendingIndex);
	// (mc helper #56) 0x1446f9fa0 (this, &NewNode, Index, bRemoveMissing, &Exclude; NewNode and Exclude are by-value parameters the callee
	// destroys): the store-level "replace node at linked index Index". The new node must have the linked node's type (else it is dropped).
	// Value node: compared with the current value (the pending replacement's node when there is one; equality table 0x14957CD20[22284]); if different,
	// the pending node is overwritten in place (observer report 0x1446cca20 first, assignment table 0x14957CD30[22284]), or a new pending replacement is
	// queued. Object: its children are taken out; each one not named in Exclude replaces the linked child of the same name (recursion), replaces
	// a queued pending add of that name (ReplacePendingNode), or is queued as a new child (MakeStateRecord + QueuePendingAdd); with
	// bRemoveMissing, linked children and queued adds whose names are in neither the new children nor Exclude are queued for removal /
	// unqueued. Callers (15): TNetVarMapView::SetValues (UpdateTeamSizes 0x1447dadd0, GenerateTeamDisplayStrings 0x1447c0b90), UModuleStateLuaAPI
	// Set*Variable, ... Name INFERRED.
	void ReplaceNode(FNetVarNodePtr NewNode, uint16 Index, bool bRemoveMissing, TSet<FName> Exclude);
	// (mc helper #56) 0x14467dd90[22284] (same parameters, PendingIndex = a pool-0 index): ReplaceNode for a node that is still pending. Value node:
	// assignment table only (no compare, no observer). Object (non-State record only): children matched by name are replaced recursively, the
	// others added as pending children (0x14466d9c0[22284]); with bRemoveMissing, while PendingIndex is a pending add, its unmatched children are dropped
	// from the record (ChildIds / ChildIndices) and unmarked (0x1446c1ed0). Name INFERRED.
	void ReplacePendingNode(FNetVarNodePtr NewNode, uint16 PendingIndex, bool bRemoveMissing, TSet<FName> Exclude);
	// (mc helper #56) 0x144665c00[22284] (this, ret, Index): PendingReplacements.FindChecked(Index) (no miss handling in shipping). Name INFERRED.
	FNetVarIndex GetPendingReplacement(uint16 Index) const;
	// (mc helper #56) 0x14466a4c0[22284] (this, Index): PendingRemoveIndices.Contains(Index). Name INFERRED.
	bool IsPendingRemove(uint16 Index) const;
	// (mc helper #56) 0x14467ce40[22284] (this, ParentIndex, ChildIndex): queues linked child ChildIndex of ParentIndex for removal (unless already
	// queued): its own State subtree's queued adds are dropped first (0x144674740[22284]), ParentIndex becomes a State record, the child goes into
	// PendingRemoveIndices, the observer's QueuedRemoves and the parent's PendingRemoveIds. Name INFERRED.
	void QueuePendingRemove(uint16 ParentIndex, uint16 ChildIndex);
	// (mc helper #56) 0x1446f7d40 (this, ParentIndex, ChildIndex): the inverse of QueuePendingRemove, then ReleaseIdleState(ParentIndex).
	// Name INFERRED.
	void UnqueuePendingRemove(uint16 ParentIndex, uint16 ChildIndex);
	// (mc helper #56) 0x144674740[22284] (this, Index): for a State record, recurses into a copy of StateChildIds, then (State record again) unqueues
	// every queued add of a copy of PendingAddIds (0x1446f0130). Callers: QueuePendingRemove 0x14467ce40[22284] and 1 more. Name INFERRED.
	void UnqueueSubtreeAdds(uint16 Index);
	// (mc helper #56) 0x14466d9c0[22284] (this, ParentPendingIndex, ChildPendingIndex): when the pending parent is itself a queued add, the child and its
	// pending subtree are marked as pending adds (0x144648570[22284]); then the pending link 0x1446525f0[22284]. Caller: ReplacePendingNode. Name INFERRED.
	void AddPendingChildToPending(uint16 ParentPendingIndex, uint16 ChildPendingIndex);
	// 0x14466de50[22284] (this, ParentIndex, Index): unlinks linked child Index from ParentIndex (FNetVarStoreSet::DetachChild 0x14466f70b[22284]): the parent
	// State record forgets it as a queued removal, PendingRemoveIndices / ParentIndices drop it, the parent record and node drop the child (the
	// node through 0x144675a70[22284]), its records move to the pending pool (0x144657d20[22284]) and are freed (0x1446e84e0), the parent State record is
	// released when idle, and the child node is destroyed. Name INFERRED.
	void UnlinkNode(uint16 ParentIndex, uint16 Index);
	// 0x144657d20[22284] (this, ret, Index): moves linked record Index and its subtree to the pending pool (Records1 slot nulled, NextFreeIndex1 lowered,
	// AddPendingRecord 0x1446ccbc0); children are renumbered in ChildIds / ChildIndices and recorded in PendingParents. Name INFERRED.
	FNetVarIndex UnlinkToPending(uint16 Index);

	TMap<FNetworkedVariable*, FNetVarRecord*> NodeRecords;  // +0x000 [+0x008] node -> record (Add 0x143f95b20, PointerHash; pair stride 24)
	TMap<uint16, FNetVarNodePtr> PendingNodes;              // +0x050 [+0x058] pending index -> owned node (Emplace 0x1446b8910, Remove 0x1446f09b0; stride 24)
	TMap<uint16, uint16> ParentIndices;                     // +0x0A0 [+0x0A8] child index -> parent index (0x1446e24b0, Add 0x141e297c0; stride 12)
	TMap<uint16, uint16> PendingParents;                    // +0x0F0 [+0x0F8] pending child index -> pending parent index (Add 0x1446b73a0)
	TMap<uint16, uint16> PendingParentLinks;                // +0x140 [+0x148] pending index -> parent index; removed on link when the parent matches
	uint16 NextFreeIndex1 = 0;                              // +0x190 [+0x198] (0x1446cbd60)
	TArray<FNetVarRecord*> Records1;                        // +0x198 [+0x1A0] linked records (PoolSelect != 0)
	uint16 NextFreeIndex0 = 0;                              // +0x1A8 [+0x1B0] (0x1446ccbc0; lowered by the link when a slot is freed)
	TArray<FNetVarRecord*> Records0;                        // +0x1B0 [+0x1B8] pending records (PoolSelect == 0)
	// (bin0 helper #10) +0x1C0..+0x548, from 0x1446c4ad0. The ten unknown TSets/TMaps (ctor: MaxBits 128, FirstFree -1) are zeroed bytes:
	// NOTE: the remaining unknown sets (+0x3B8..+0x4F8, +0x618) are opaque bytes: no reconstructed function reads or writes them beyond
	// the ctor init and the dtor, so their element types are not recoverable from the known code (zeroed bytes, NOT the exact empty-set state).
	FNetworkedObject* RootNode = nullptr;                   // +0x1C0 [+0x1C8] FName "root" (ANSI 0x148023790[22284]), Malloc 0xA0
	FNetVarStateRecord* RootRecord = nullptr;               // +0x1C8 [+0x1D0] 0x1446bbfb0
	TSet<uint16> Unknown1D0;                                // +0x1D0 [+0x1D8] holds the root record index (Emplace 0x1446b7290, element stride 12): the linked indices that have a State record (IsStateRecord 0x1446e5350, MakeStateRecord / DemoteStateRecord)
	// (mc helper #29) pending indices whose subtree was queued as an add (0x1446c1fc0: Contains 0x1446e5400, then Add 0x1446b7290). Name INFERRED.
	TSet<uint16> PendingAddIndices;                         // +0x220 [+0x228]
	// (mc helper #56) linked child indices queued for removal (QueuePendingRemove 0x14467ce40[22284]: Add 0x1446b7290; IsPendingRemove 0x14466a4c0[22284];
	// UnqueuePendingRemove 0x1446f7d40: Remove 0x1411d7d50; element stride 12). Name INFERRED (was Unknown270).
	TSet<uint16> PendingRemoveIndices;                      // +0x270 [+0x278]
	// (bin0 helper #13) Pending value replacements, written by QueueReplacement 0x1446cbe60 (the value setter 0x1446bdc30's path). Names INFERRED.
	TSet<uint16> PendingReplacementIndices;                 // +0x2C0 [+0x2C8] pending record indices (Add 0x1446b7290, as Unknown1D0)
	TMap<uint16, uint16> PendingReplacements;               // +0x310 [+0x318] linked index -> pending index (Add 0x141e297c0; probe 0x1446e3c30)
	TMap<uint16, uint16> PendingReplacementTargets;         // +0x360 [+0x368] pending index -> linked index (Add 0x141e297c0)
	// (mc helper #52) +0x3B0 the change observer (null-tested before every report). NOTE: writer not identified (see FNetVarStoreObserver), so it stays null.
	FNetVarStoreObserver* Observer = nullptr;               // +0x3B0 [+0x3B8]
	uint8 Unknown3B8[0x4F8 - 0x3B8] = {};                   // +0x3B8 four TSets (+0x3B8/+0x408/+0x458/+0x4A8)
	// (mc helper #39) +0x4F8 [+0x500] a uint16-keyed map built by the store ctor 0x1446c3f20: CollectChanges 0x144657620[22284] skips a pending add
	// under the root (ParentIndex 0) whose pending index is a key here (inlined Contains, element stride 40). Name INFERRED.
	TMap<uint16, FNetVarUnknown4F8Value> Unknown4F8;        // +0x4F8 [+0x500]
	TMap<uint16, FNetVarId> ParentOverrides;                // +0x548 [+0x550] (0x1446e24b0; pair stride 40)
	FNetVarStoreInstance* Instance = nullptr;               // +0x598 [+0x5A0] the owning instance (UNetVarSystem's ctor 0x1446c59d0); null for the tracker's store
	FString Name;                                           // +0x5A0 [+0x5A8] owner name (ALocalNetworkedVaraibleConfig::BeginPlay 0x144656323[22284] = GetName()); freed by store dtor 0x1446cb2c0
	TArray<uint8> Unknown5B0;                               // +0x5B0 [+0x5B8] INFERRED container: dtor 0x1446cb2c0 frees only its allocation (trivially destructible elements; element type unknown)
	uint8 Unknown5C0 = 0;                                   // +0x5C0 [+0x5C8] set to 1 by ALocalNetworkedVaraibleConfig::BeginPlay 0x144656371[22284] (meaning unknown)
	uint8 Unknown5C1 = 0;                                   // +0x5C1 [+0x5C9] (0x1446c3f20 zeroes +0x5C0 as one uint16)
	uint8 bUnknown5C2 = 1;                                  // +0x5C2 [+0x5CA] 1 from 0x1446c3f20; UNetVarSystem's ctor sets it to 1 again. NOTE: no reader identified (no reconstructed function reads it)
	uint8 Pad5C3[0x05] = {};                                // +0x5C3
	TMap<uint16, TMap<FName, FNetVarChildCacheEntry>> ChildCache; // +0x5C8 [+0x5D0] node index -> cached children (0x1446401d0[22284]; pair stride 96)
	uint8 Unknown618[0x50] = {};                            // +0x618 [+0x620] a TSet (0x1446c3f20). NOTE: only built by the ctor and freed by the dtor; element type not recoverable
};

class NETVARS_API FNetVarStore
{
public:
	// 0x1446c3f20 (bin0 helper #10): Unknown00 = 0, then the data ctor 0x1446c4ad0 and the remaining member inits. Shipping sizeof 0x670 (Malloc 0x670).
	FNetVarStore();

	int32 Unknown00;                                      // +0x00 0 from the ctor; UNetVarSystem's ctor sets -1 on the tracker's store. Read as the store priority by AddCandidate 0x144652150[22284] and the ApplyMessages sort 0x14464f860[22284]
	uint8 Unknown04[0x04] = {};                           // +0x04
	FNetVarStoreData Data;                                // +0x08
};

// The net var system's store set: UNetVarSystem +0x78 (StoreSet). Shipping sizeof 0x60 (Malloc 0x60 in the ctor 0x1446c59d0, which sets
// +0x08 to the ref tracker and adds the system's stores to +0x10).
class NETVARS_API FNetVarStoreSet
{
public:
	// Inlined in 0x1446c59d0 (bin0 helper #10): System = the owner; Tracker = new FNetVarRefTracker (Malloc 0x60) with Entries built from a
	// 1-element list (TMap init-list ctor 0x1446c2b80: {FNetVarId(), {no refs, ParentId FNetVarId(), NumChildren 1}}), bUnknown50 = 0,
	// Store = new FNetVarStore (0x1446c3f20) with bUnknown5C2 = 1 and Unknown00 = -1.
	explicit FNetVarStoreSet(UNetVarSystem* InSystem);
	FNetVarStoreSet(const FNetVarStoreSet&) = delete;
	FNetVarStoreSet& operator=(const FNetVarStoreSet&) = delete;

	// 0x144651640[22284] (this, &ParentId, &ChildId): after a child was added under a parent of ANOTHER store (FindOrAddObject / AddChild).
	void OnChildAdded(const FNetVarId& ParentId, const FNetVarId& ChildId);
	// 0x144663ed0[22284] (this, ret, &Id): maps Id onto the node with the same name path (root {1, 0} maps to itself).
	FNetVarId ResolveId(const FNetVarId& Id);
	// 0x144668820[22284] (this (unused), &ParentId, &ChildId) -> bool (bin0 helper #12; name INFERRED, was Unknown144668820). Records ChildId as a
	// candidate for its name under ParentId in ParentId's store ChildCache (AddCandidate 0x144652150[22284]) and ParentOverrides[ChildId] = ParentId
	// in ChildId's store. True when ChildId became the active candidate.
	bool UpdateChildCache(const FNetVarId& ParentId, const FNetVarId& ChildId);
	// 0x14466e740[22284] (this, &ParentA, &ParentB, &OldId, &NewId) (bin0 helper #12; name INFERRED, was Unknown14466E740). NewId replaces OldId as
	// the active node for a name: moves subscriptions/refs when NewId's store priority is higher, then for an object merges the children
	// recursively; for a value node it fires NotifyPropertyChanged. Shipping also passes TOptional<FNetVarId> storage as Old/New (value at +0).
	void SwitchActiveChild(const FNetVarId& ParentA, const FNetVarId& ParentB, const FNetVarId& OldId, const FNetVarId& NewId);
	// 0x14466e4a0[22284] (this, &NewParentId, &Id): for an object, recurses over Id's child ids (0x1446e33f0); then, if System is set, the
	// registry call 0x1446d8a20(NewParentId, Id). Name INFERRED.
	void NotifyChildAttached(const FNetVarId& NewParentId, const FNetVarId& Id);
	// 0x144665290[22284] (this, ret, &Id): name -> candidate ids of Id's children: the cached entries' active + shadowed ids, then Id's own children
	// (added when missing). (bin0 helper #13: real.)
	TMap<FName, TArray<FNetVarId>> CollectChildCandidates(const FNetVarId& Id);
	// 0x144669890[22284] (this, &ParentId, &Id) -> bool (bin0 helper #13: real). Drops Id as a candidate for its name in ParentId's ChildCache (the
	// highest-priority shadowed id takes over when Id was active), clears Id's ParentOverrides entry and re-parents its tracker entry
	// (0x144656970[22284]). True when the name's cache entry was removed. Name kept for the API (INFERRED role: RemoveChildCandidate).
	bool Unknown144669890(const FNetVarId& ParentId, const FNetVarId& Id);
	// 0x14466f740[22284] (this, &ParentA, &ParentB, &OldId, &NewId, bool) (bin0 helper #13). The counterpart of SwitchActiveChild when the active node
	// goes back to NewId (removal path 0x1446695a0[22284]): no priority check; registry/tracker moves, then for a value node NotifyPropertyChanged
	// 0x1446d9010 on NewId, for an object the candidate merge both ways and a recursion over OldId's children. Name INFERRED.
	void RestoreActiveChild(const FNetVarId& ParentA, const FNetVarId& ParentB, const FNetVarId& OldId, const FNetVarId& NewId, bool bFlag);
	// 0x14466eff0[22284] (this, &ParentId, &Id, bool bUnlink) (bin0 helper #13, pedis scratchpad\bin0h13\eff0.asm): Id leaves ParentId: registry
	// 0x1446d8cb0, children first (bUnlink true), its override parent and cached candidates dropped (0x144669890[22284]), tracker 0x14465bef0[22284], and with
	// bUnlink the store unlink 0x14466de50[22284](parent index, index). Name INFERRED.
	void DetachChild(const FNetVarId& ParentId, const FNetVarId& Id, bool bUnlink);
	// (bin0 helper #14 / mc helper #39) 0x1446695a0[22284] (this, &ParentId, &Id, bool bFlag): removes Id from its parent. When Id is the active
	// candidate for its name, it is dropped (0x144669890[22284]) and the next candidate takes over (RestoreActiveChild) or, with none, Id is detached
	// (DetachChild(.., bFlag)); otherwise only its candidate entry under ParentId is dropped (other store) or it is detached from its raw parent.
	// Callers: UNetVarSystem::ApplyMessages 0x144654e04[22284], CollectChanges 0x144657ca3[22284], 0x14467472e[22284]. Name INFERRED.
	void RemoveNode(const FNetVarId& ParentId, const FNetVarId& Id, bool bFlag);
	// (mc helper #39) 0x14466e5a0[22284] (this, &ParentId, &NewId): after NewId was linked under ParentId: resolves ParentId (0x144663ed0[22284]), updates the
	// name's child cache and switches the active candidate when it changed (SwitchActiveChild), else notifies the attach (NotifyChildAttached).
	// Callers: UNetVarSystem::CollectChanges 0x144657620[22284], FNetVarStoreInstance::ApplyAdds 0x144652890[22284], the snapshot apply 0x144672820[22284].
	// Decomp scratchpad\bin0h14\j3.c:402. Name INFERRED.
	void AttachChild(const FNetVarId& ParentId, const FNetVarId& NewId);

	UNetVarSystem* System;                  // +0x00 the owning system (0x1446c59d0)
	FNetVarRefTracker* Tracker;             // +0x08 (= U_Interface_NetVarSystem::RefTracker); Tracker->Store is the system's own store
	TSet<FNetVarStore*> Stores;             // +0x10 (Add 0x140fe1c30 in 0x1446c59d0)
};

static_assert(sizeof(FNetVarIndex) == 0x2, "shipping: word results");
static_assert(sizeof(FNetVarRecord) == 0x10, "shipping sizeof 0x10 (sized delete in 0x1446caf60)");
static_assert(sizeof(FNetVarObjectRecord) == 0x70 && STRUCT_OFFSET(FNetVarObjectRecord, ChildIds) == 0x10
	&& STRUCT_OFFSET(FNetVarObjectRecord, ChildIndices) == 0x20, "shipping object record layout (0x1446bbd20, 0x14466d450[22284])");
static_assert(sizeof(FNetVarChildCacheEntry) == 0x28, "shipping: pair stride 56 with an FName key (0x1446401d0[22284])");
static_assert(STRUCT_OFFSET(FNetVarStore, Data) == 0x08, "shipping: StoreData = Store + 8 (0x1446c58b0)");
static_assert(STRUCT_OFFSET(FNetVarStoreData, PendingNodes) == 0x050 && STRUCT_OFFSET(FNetVarStoreData, ParentIndices) == 0x0A0
	&& STRUCT_OFFSET(FNetVarStoreData, PendingParents) == 0x0F0 && STRUCT_OFFSET(FNetVarStoreData, PendingParentLinks) == 0x140
	&& STRUCT_OFFSET(FNetVarStoreData, NextFreeIndex1) == 0x190 && STRUCT_OFFSET(FNetVarStoreData, Records1) == 0x198
	&& STRUCT_OFFSET(FNetVarStoreData, NextFreeIndex0) == 0x1A8 && STRUCT_OFFSET(FNetVarStoreData, Records0) == 0x1B0
	&& STRUCT_OFFSET(FNetVarStoreData, ParentOverrides) == 0x548 && STRUCT_OFFSET(FNetVarStoreData, ChildCache) == 0x5C8,
	"shipping store data offsets (0x14466d450[22284], 0x1446ccbc0, 0x1446cbd60, 0x1446e24b0, 0x1446401d0[22284])");
static_assert(sizeof(TPair<uint16, FNetVarNodePtr>) == 0x10, "shipping: PendingNodes pair stride 24 with the hash links");
static_assert(sizeof(FNetVarStateRecord) == 0x100 && STRUCT_OFFSET(FNetVarStateRecord, StateChildIds) == 0x70
	&& STRUCT_OFFSET(FNetVarStateRecord, PendingAddsByName) == 0xB0 && STRUCT_OFFSET(FNetVarStateRecord, PendingAddIds) == 0x90
	&& STRUCT_OFFSET(FNetVarStateRecord, PendingReplacementIds) == 0xA0 && STRUCT_OFFSET(FNetVarStateRecord, PendingRemoveIds) == 0x80,
	"shipping: operator new 0x100 in 0x1446bbfb0, dtor 0x1446cb010, 0x1446ebee0 (+0x78/+0x88/+0x98/+0xA8 Num)");
static_assert(sizeof(FNetVarPendingAdd) == 4, "shipping: 4-byte elements (0x144664330[22284])");
static_assert(sizeof(FNetVarPendingReplacement) == 4, "shipping: 4-byte elements (0x144664570[22284])");
static_assert(sizeof(TSetElement<TPair<uint16, FNetVarUnknown4F8Value>>) == 40, "shipping: element stride 40 (0x144657620[22284])");
static_assert(STRUCT_OFFSET(FNetVarStoreData, RootNode) == 0x1C0 && STRUCT_OFFSET(FNetVarStoreData, RootRecord) == 0x1C8
	&& STRUCT_OFFSET(FNetVarStoreData, Unknown1D0) == 0x1D0 && STRUCT_OFFSET(FNetVarStoreData, PendingAddIndices) == 0x220
	&& STRUCT_OFFSET(FNetVarStoreData, PendingRemoveIndices) == 0x270 && STRUCT_OFFSET(FNetVarStoreData, Observer) == 0x3B0
	&& STRUCT_OFFSET(FNetVarStoreData, Unknown4F8) == 0x4F8
	&& STRUCT_OFFSET(FNetVarStoreData, Instance) == 0x598 && STRUCT_OFFSET(FNetVarStoreData, Name) == 0x5A0 && STRUCT_OFFSET(FNetVarStoreData, Unknown5B0) == 0x5B0 && STRUCT_OFFSET(FNetVarStoreData, Unknown5C0) == 0x5C0
	&& STRUCT_OFFSET(FNetVarStoreData, bUnknown5C2) == 0x5C2 && STRUCT_OFFSET(FNetVarStoreData, Unknown618) == 0x618,
	"shipping store data offsets (0x1446c4ad0, 0x1446c3f20, 0x1446c59d0)");
static_assert(sizeof(TSetElement<uint16>) == 12, "shipping: Unknown1D0 element stride 12 (0x1446b7290)");
// (mc helper #52) observer layout (0x1446cca20, 0x1446f0b10, 0x1446f1e40, 0x1446b81e0)
static_assert(STRUCT_OFFSET(FNetVarStoreObserver, Values) == 0x08 && STRUCT_OFFSET(FNetVarStoreObserver, AddedChildren) == 0x58
	&& STRUCT_OFFSET(FNetVarStoreObserver, RemovedChildren) == 0x68 && STRUCT_OFFSET(FNetVarStoreObserver, QueuedRemoves) == 0xB8,
	"shipping observer +0x08 / +0x58 / +0x68 / +0xB8 (0x14467ce40[22284])");
static_assert(STRUCT_OFFSET(FNetVarObservedValue, OriginalValue) == 0x08 && STRUCT_OFFSET(FNetVarObservedValue, Current) == 0x20
	&& sizeof(TSetElement<TPair<uint16, FNetVarObservedValue>>) == 56 && sizeof(FNetVarObservedAdd) == 4, "shipping observer value stride 56");
#if !WITH_CASE_PRESERVING_NAME
static_assert(sizeof(FNetVarObservedChildKey) == 12 && sizeof(TSetElement<TPair<FNetVarObservedChildKey, TArray<uint8>>>) == 40,
	"shipping observer removed-child stride 40 (0x1446f1e40)");
#endif
static_assert(STRUCT_OFFSET(FNetVarStoreData, PendingReplacementIndices) == 0x2C0 && STRUCT_OFFSET(FNetVarStoreData, PendingReplacements) == 0x310
	&& STRUCT_OFFSET(FNetVarStoreData, PendingReplacementTargets) == 0x360, "shipping pending replacement sets (0x1446cbe60, 0x1446e3c30)");

// (bin0 helper #13) 0x1446bdc30: the shared bool value setter (29 callers: UBoolNetVar::SetValue 0x1446fc422 and the A2 Luau net-field writes,
// e.g. UToggleableComponent "isEnabled", UShootingTrainingComponent "shootingTrainingEnabled", via the leaf lookup 0x1446b9ff0). Value by
// reference (byte read through rdx). Only a Bool node (Type == 2) is written. If the node already has a pending replacement, that pending node's
// value is written in place; otherwise, when the value differs, a new FNetworkedBool is parked as a pending record and queued as the replacement.
// Name INFERRED. No notification happens here (see QueueReplacement).
NETVARS_API void NetVarSetBool(const FNetVarRef& Ref, const bool& Value);
// (mc helper #1) 0x1446bd840: number setter, same shape as NetVarSetBool (type literal 3, node +0x38 float, new node Malloc 0x48).
NETVARS_API void NetVarSetNumber(const FNetVarRef& Ref, const float& Value);
// (mc helper #1) 0x1446bd9e0: string setter, same shape (type literal 4, node +0x38 FString, new node Malloc 0x50). Equality = FString == (Stricmp 0x141004a60).
NETVARS_API void NetVarSetString(const FNetVarRef& Ref, const FString& Value);
// (mc helper #56) 0x1446bddd0 (IDA had named it UVectorNetVar::SetValue: the native UVectorNetVar::SetValue thunk 0x1446fc660 calls it with
// this = the UNetVar's FNetVarRef at +0x28): vector setter, same shape as NetVarSetNumber but WITHOUT the type check: a pending replacement
// gets the observer report (call site 0x144644659[22284] -> 0x1446cca20) and an in-place write; otherwise, when any of the three doubles differs, a
// new FNetworkedVector3 (Malloc 0x50, tracker 0x1446c1cb0) is queued as the pending replacement. Name INFERRED.
NETVARS_API void NetVarSetVector(const FNetVarRef& Ref, const FVector& Value);
// CL 31419 0x144799a10: byte-array (FNetworkedBytes) setter, same shape as NetVarSetString without the type check.
NETVARS_API void NetVarSetBytes(const FNetVarRef& Ref, const TArray<uint8>& Value);
// (mc helper #1) 0x1446ba440 / 0x14473ae70 / 0x14473af60: value getters. The pending replacement's node wins over the linked node (as in the
// setters); no type check, no null checks (PendingReplacements lookup unchecked, as in NetVarSetBool).
NETVARS_API bool NetVarGetBool(const FNetVarRef& Ref);
NETVARS_API float NetVarGetNumber(const FNetVarRef& Ref);
NETVARS_API FString NetVarGetString(const FNetVarRef& Ref);
static_assert(sizeof(FNetVarStore) == 0x670, "shipping: Malloc 0x670 (0x1446c59d0)");
static_assert(sizeof(FNetVarStoreSet) == 0x60 && STRUCT_OFFSET(FNetVarStoreSet, System) == 0x00 && STRUCT_OFFSET(FNetVarStoreSet, Tracker) == 0x08
	&& STRUCT_OFFSET(FNetVarStoreSet, Stores) == 0x10, "shipping sizeof 0x60 (0x1446c59d0)");

// (bin0 helper #13) One received value update: element of the value-update message's array (message +0x18; element stride 40, read by
// 0x14467c580[22284]). Names INFERRED.
struct FNetVarValueUpdate
{
	FString Name;                 // +0x00 the node's name (mc helper #48: CollectValueUpdates 0x1446719e0[22284] = FName::ToString; written by 0x1446de440). Not read by the apply
	uint16 Index = 0;             // +0x10 linked record index (pool 1) of the node to update
	TArray<uint8> Data;           // +0x18 the serialized value (read with an FMemoryReader)
};

// (bin0 helper #13) Serialization context passed to the per-type tables (stack object in 0x14467c580[22284], 0x1446def30, 0x1446deba0; all set Ar
// and bUseNameTable = 1). Shipping sizeof 0x78. (mc helper #48) The name table is decoded from its encoder 0x14471ee60[22284]. Names INFERRED.
struct FNetVarReadContext
{
	FArchive* Ar = nullptr;             // +0x00
	bool bUseNameTable = true;          // +0x08 0x14471ee60[22284]: false = names are written inline (operator<<(FString) 0x140fcf180)
	TArray<FString> Names;              // +0x10 the name table (0x14471ee60[22284] appends; 0x1446deba0 sends it ahead of the node bytes)
	TMap<FString, uint16> NameIndices;  // +0x20 name -> index in Names (pair stride 32: Find 0x140fcd460 + 0x141012b60, Add 0x14470af20[22284])
	int32 Unknown70 = 0;                // +0x70 zeroed (as one qword with +0x74). NOTE: neither the name encoder 0x14471ee60[22284] nor the readers touch it; no reader identified
	int32 NameHits = 0;                 // +0x74 incremented by 0x14471ee60[22284] when a name was already in the table. Name INFERRED.
};
using FNetVarReadFn = void (*)(FNetVarReadContext* Context, FNetworkedVariable* Node);
// (mc helper #48) 0x14968e780 (Num 0x14968e788): per-type "serialize with name" functions (each = NetVarSerializeName on the node's
// NameString, then the type's value function; the object entry 0x14470b280[22284] writes the children through this table again, 0x144660860[22284]).
// Indexed by FNetworkedVariable::Type ({ nullptr } first, like the other tables). Defined and filled in NetworkedVariable.cpp.
extern NETVARS_API TArray<FNetVarReadFn> GNetVarSerializeFns;
// (mc helper #48) 0x14968e7a0 (Num 0x14968e7a8): per-type value functions without the name (value nodes = the GNetVarReadFns entries;
// object/array = 0x14470b6f0[22284] -> 0x144660860[22284]). Used by NetVarWriteValue 0x1446def30. Defined and filled in NetworkedVariable.cpp.
extern NETVARS_API TArray<FNetVarReadFn> GNetVarValueFns;
// (mc helper #48) 0x14471ee60[22284] (Context, &Name): without the name table, Ar << Name; else the name's uint16 index in Context->Names (added on
// first use) is written. Name INFERRED.
NETVARS_API void NetVarSerializeName(FNetVarReadContext* Context, FString& Name);
// (mc helper #48) 0x144660860[22284] (Context, Node): object/array value: int32 child count, then per child its type byte and GNetVarSerializeFns
// entry. Save-only shape (the count is a copy). Name INFERRED.
NETVARS_API void NetVarSerializeObjectValue(FNetVarReadContext* Context, FNetworkedVariable* Node);
// (mc helper #48) 0x1446def30 (&Ar, Node): the value of one node for a kind-0 update: a fresh context on Ar, the type byte, then the
// GNetVarValueFns entry. Names collected in the context's table are dropped. Caller: UNetVarSystem::CollectValueUpdates 0x1446719e0[22284] (and 1
// more). Name INFERRED.
NETVARS_API void NetVarWriteValue(FArchive& Ar, FNetworkedVariable* Node);
// (mc helper #48) 0x1446deba0 (&Ar, Node): a whole node (kind-1 op entries, FNetVarAddOp::Serialize). Saving: the node (type byte +
// GNetVarSerializeFns entry) goes to a separate byte buffer through a name-table context; then Ar << the name table (0x140fe4910) and the raw
// bytes (Serialize, no length). Loading: Ar << name table, the type byte, the table entry on Node. Name INFERRED.
NETVARS_API void NetVarSerializeNode(FArchive& Ar, FNetworkedVariable* Node);
// 0x14957D600[22284] (Num 0x14957D608[22284]; dynamic initializer near 0x140e9e6b7[22284] builds { nullptr }, .data Num = 1): per-type value readers, indexed by
// FNetworkedVariable::Type. Defined and filled in NetworkedVariable.cpp (one push per registrar).
extern NETVARS_API TArray<FNetVarReadFn> GNetVarReadFns;
// (mc helper #52) 0x14968e770 (Num 0x14968e778): per-type deserializers (registrar matrix row D5E0): each reads the node's name through the
// context (NetVarReadName 0x1447b5120), makes the node (factory / inlined ctor + allocation tracker), then fills it with the type's value
// reader. Returned through a hidden pointer (rcx = &Result, rdx = Context). Callers test `Type < Num && Type != 0` and call Ar.SetError()
// otherwise (0x1446d53e0, 0x1446d6760). Defined and filled in NetworkedVariable.cpp. Name INFERRED.
using FNetVarDeserializeFn = FNetVarNodePtr (*)(FNetVarReadContext* Context);
extern NETVARS_API TArray<FNetVarDeserializeFn> GNetVarDeserializeFns;
// (mc helper #52) 0x1447b5120 (Context, &Name): the load side of NetVarSerializeName: with the name table, a uint16 index whose Names entry is
// assigned to Name (range assign 0x140fd16e0; an index past the table leaves Name unchanged); without it, Ar << Name. Name INFERRED.
NETVARS_API void NetVarReadName(FNetVarReadContext* Context, FString& Name);
// (mc helper #52) 0x14465b360[22284] (ret, &Ar): the read counterpart of NetVarSerializeNode that MAKES the node: a name-table context on Ar,
// Ar << Names (0x140fe4910), the type byte, then the GNetVarDeserializeFns entry (bad type: Ar.SetError(), null). 5 callers (snapshot apply
// 0x144672820[22284], ...). Name INFERRED.
NETVARS_API FNetVarNodePtr NetVarDeserializeNode(FArchive& Ar);

// (bin0 helper #13) 0x14467c580[22284] (Instance, &Message): applies received value updates to Instance's store: per update, the node's type byte is
// read (Ar << uint8), the type's reader fills the node, then NotifyPropertyChanged 0x1446d9010 fires. Stops at the first null record.
// Shipping is a member of FNetVarStoreInstance taking the owning message pointer (rdx = TUniquePtr<Msg>*, array at Msg +0x18); here a free
// function on the array, since that message type isn't modelled (NetVarEndpoint.h). Caller: UNetVarSystem::ApplyMessages 0x144654780[22284] (message
// kind 0). Name INFERRED.
NETVARS_API void NetVarApplyValueUpdates(FNetVarStoreInstance* Instance, const TArray<FNetVarValueUpdate>& Updates);

static_assert(sizeof(FNetVarValueUpdate) == 40 && STRUCT_OFFSET(FNetVarValueUpdate, Index) == 0x10 && STRUCT_OFFSET(FNetVarValueUpdate, Data) == 0x18,
	"shipping: element stride 40 (0x14467c580[22284])");
static_assert(sizeof(FNetVarReadContext) == 0x78 && STRUCT_OFFSET(FNetVarReadContext, Names) == 0x10 && STRUCT_OFFSET(FNetVarReadContext, NameIndices) == 0x20
	&& STRUCT_OFFSET(FNetVarReadContext, Unknown70) == 0x70 && STRUCT_OFFSET(FNetVarReadContext, NameHits) == 0x74, "shipping stack context (0x14467c580[22284], 0x14471ee60[22284])");
static_assert(sizeof(TSetElement<TPair<FString, uint16>>) == 32, "shipping: NameIndices pair stride 32 (0x14471ee60[22284])");
