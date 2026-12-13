// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// (gm helper #1, Theo-approved "NetVars server endpoint") Native NetVars network endpoints and per-player connections.
// Type names are INFERRED (no RTTI / shipping strings name them). Layouts are pedis-verified; offsets are asserted in NetVarEndpoint.cpp.
#pragma once

#include "CoreMinimal.h"
#include "Templates/UniquePtr.h"
#include "Delegates/Delegate.h"
#include "NetVarStore.h" // FNetVarValueUpdate (bin0 helper #13), FNetworkedVariable

class APlayerController;
class UNetVarSystem;
class FNetVarConnection;

// (bin0 helper #14) One NetVars change operation inside a batch (FNetVarBatch::Ops). Polymorphic (deleted through vtable slot 0, flag 1, by the
// batch teardown 0x1446500a0[22284]). Kind selects the derived layout; UNetVarSystem::ApplyMessages 0x144654780[22284] sorts the ops by Kind. Names INFERRED.
struct NETVARS_API FNetVarOp
{
	virtual ~FNetVarOp() {}

	uint8 Kind = 0;         // +0x08 0 = value updates, 1 = node adds, 2 = node removals (0x144654843[22284])
	uint8 Pad09 = 0;        // +0x09
	uint16 InstanceId = 0;  // +0x0A key of UNetVarSystem::InstancesById (0x14465495a[22284])
};

// Kind 0: value updates for one store instance (applied by NetVarApplyValueUpdates 0x14467c580[22284]: array at op +0x18, stride 40).
// (mc helper #48) Built by UNetVarSystem::CollectValueUpdates 0x1446719e0[22284] (Malloc 0x28, vtable 0x148021048[22284], Kind 0, +0x10 word 0, array empty).
struct NETVARS_API FNetVarValueUpdateOp : public FNetVarOp
{
	// 0x1446de440 (this, &Ar): writes InstanceId, StoreNextFreeIndex, the update count (bool Num < 7, then SerializeBits 4 or 16), then per update
	// Index, Name, the data length (bool Len < 8 -> 3 bits, else bool Len < 64 -> 6 bits, else int32) and the bytes one by one. Save-only shape
	// (counts are copies; nothing is resized). Called by both SendBatch for kind 0 (and kind 3 on the client). Name INFERRED.
	void Serialize(FArchive& Ar);
	// (mc helper #52) 0x1446d6d30 (this, &Ar): the load mirror of Serialize (receive handler 9 0x144655360[22284]): Kind = 0, InstanceId,
	// StoreNextFreeIndex, the bit-packed counts, then per update {Name, Index, Data} appended to Updates. Name INFERRED.
	void Deserialize(FArchive& Ar);

	uint16 StoreNextFreeIndex = 0;        // +0x10 the store's NextFreeIndex1 (data +0x190) when the op was built (0x144671ad3[22284]). Not read by the apply. Name INFERRED.
	uint8 Pad12[0x06] = {};               // +0x12
	TArray<FNetVarValueUpdate> Updates;   // +0x18
};

// Kind 1 element (stride 72, read by 0x144654780[22284] and FNetVarStoreInstance::ApplyAdds 0x144652890[22284]). Names INFERRED.
struct NETVARS_API FNetVarAddEntry
{
	// Move-only (owns Node). Needed because NETVARS_API would otherwise instantiate the implicit copy.
	FNetVarAddEntry() = default;
	FNetVarAddEntry(FNetVarAddEntry&&) = default;
	FNetVarAddEntry& operator=(FNetVarAddEntry&&) = default;
	FNetVarAddEntry(const FNetVarAddEntry&) = delete;
	FNetVarAddEntry& operator=(const FNetVarAddEntry&) = delete;

	FString InstanceName;                // +0x00 the PARENT's instance (UNetVarSystem::InstancesByName lookup, 0x144654b9c[22284] / 0x144652920[22284])
	// +0x10 0x144652890[22284] stops at the first entry whose Num (+0x18) is not 0. (mc helper #48) Element type = FString: the op writer 0x1446de280
	// serializes it with 0x140fe4910 (TArray<FString> operator<<: 16-byte elements, each through operator<<(FString) 0x140fcf180). Role unknown
	// (CollectChanges 0x144657620[22284] leaves it empty).
	TArray<FString> Unknown10;
	uint16 ParentIndex = 0;               // +0x20 the parent's record index (pool 1) in the parent instance's store
	uint8 Pad22[0x06] = {};               // +0x22
	// +0x28 the node to add, owned: CollectChanges 0x144657620[22284] moves a clone in and its temp entry releases a leftover node through
	// GNetVarDestroyFns (the FNetVarNodeDeleter inline). ApplyAdds 0x144652890[22284] only clones from it. (mc helper #39)
	FNetVarNodePtr Node;
	bool bUseParentFactory = false;       // +0x30 true: the parent node's vslot 2 (+0x10) builds the child from the clone (0x144652977[22284])
	uint8 Pad31[0x07] = {};               // +0x31
	FString ParentPath;                   // +0x38 logged by 0x144654780[22284] ("ParentPath: %s")
};

// Kind 1: nodes to add (0x144652890[22284]).
struct NETVARS_API FNetVarAddOp : public FNetVarOp
{
	// Move-only entries (owning nodes); NETVARS_API would otherwise instantiate the implicit copy.
	FNetVarAddOp() = default;
	FNetVarAddOp(const FNetVarAddOp&) = delete;
	FNetVarAddOp& operator=(const FNetVarAddOp&) = delete;

	// (mc helper #48) 0x1446de280 (this, &Ar): InstanceId, the entry count (int32 copy), then per entry InstanceName, Unknown10, ParentIndex
	// (copied before the strings are written), bUseParentFactory (bool, by reference) and the node (NetVarSerializeNode 0x1446deba0). ParentPath
	// is not sent. Name INFERRED.
	void Serialize(FArchive& Ar);
	// (mc helper #52) 0x1446d6760 (this, &Ar): the load mirror of Serialize (receive handler 9 0x144655360[22284]): Kind = 1, InstanceId, the count,
	// then per entry InstanceName, Unknown10, ParentIndex, bUseParentFactory and the node (a name-table context: Ar << Names, type byte,
	// GNetVarDeserializeFns entry); ParentPath stays empty. Name INFERRED.
	void Deserialize(FArchive& Ar);

	TArray<FNetVarAddEntry> Entries;      // +0x10
};

// Kind 2: record indices (pool 1) of nodes to remove from the instance's store (0x144654e04[22284]).
struct NETVARS_API FNetVarRemoveOp : public FNetVarOp
{
	// (mc helper #48) Inlined in both SendBatch functions (0x144678870[22284] / 0x1446784e0[22284]): Kind = 2, Ar << InstanceId, Ar << Indices (TArray<uint16>
	// bulk operator<< 0x142f51c20). Name INFERRED.
	void Serialize(FArchive& Ar)
	{
		Kind = 2;
		Ar << InstanceId;
		Ar << Indices;
	}

	TArray<uint16> Indices;               // +0x10
};

// (bin0 helper #14) A batch of operations: shipping sizeof 0x40 (sized Free 0x40 in its teardown 0x1446500a0[22284], which is the implicit member
// teardown below: the ops (kinds 0..2 first, through a switch the compiler emitted for the TUniquePtr element dtor), the TOptional reset, +0x20,
// then the op array). Built by UNetVarSystem::BeginBatch 0x144638ca0 (Malloc 0x40: +0x00, +0x08 set, +0x10..+0x28 zeroed, +0x38 = 0; +0x30 left).
// Received batches go through UNetVarSystem::PendingBatches (+0x1B0) or the endpoint's vslot 13 (ApplyBatch). Names INFERRED.
struct NETVARS_API FNetVarBatch
{
	FNetVarBatch() = default;
	FNetVarBatch(uint64 InUnknown00, uint64 InBatchId) : Unknown00(InUnknown00), BatchId(InBatchId) {}
	FNetVarBatch(const FNetVarBatch&) = delete;
	FNetVarBatch& operator=(const FNetVarBatch&) = delete;

	uint64 Unknown00 = 0;                       // +0x00 = UNetVarSystem +0x1D0 at creation (0x1446566f0[22284]); sent in FNetVarBatchBeginMessage. NOTE: the source field has no identified writer (stays 0)
	uint64 BatchId = 0;                         // +0x08 removed (by value) from FNetVarEndpoint::PendingBatchIds by ApplyBatch 0x144671050[22284] / 0x1446710a0[22284]
	TArray<TUniquePtr<FNetVarOp>> Ops;          // +0x10
	// NOTE: element type not recoverable: the teardown 0x1446500a0[22284] only frees the storage and no reconstructed function touches +0x20; kept
	// as a bytes-element TArray so the teardown matches.
	TArray<uint8> Unknown20;                    // +0x20
	// +0x30 value / +0x38 is-set byte (BeginBatch clears only +0x38). (mc helper #48) The server SendBatch 0x144678870[22284] sends the batch to this
	// single connection when set, else to every connection in FNetVarServerEndpoint::Unknown0D0. Writer not identified. Name INFERRED.
	TOptional<FNetVarConnection*> TargetConnection; // +0x30
};

// (bin0 helper #14) The first 16 bytes of a batch, returned by value by UNetVarSystem::Commit 0x1446716c0[22284] (movups from the batch). Name INFERRED.
struct FNetVarBatchKey
{
	uint64 Unknown00 = 0; // FNetVarBatch::Unknown00
	uint64 BatchId = 0;   // FNetVarBatch::BatchId
};

// (mc helper #52) A batch being received (value of FNetVarEndpoint::IncomingBatches; Malloc 8 in HandleMessage7 0x144656800[22284]). Name INFERRED.
struct FNetVarIncomingBatch
{
	// 0x14464bf80[22284] (this, &Key): Batch = TUniquePtr(new FNetVarBatch(Key)) (Malloc 0x40: the 16 key bytes copied, +0x10..+0x2F and +0x38 zeroed;
	// the move-assign self check is kept by MSVC).
	explicit FNetVarIncomingBatch(const FNetVarBatchKey& Key)
	{
		Batch = TUniquePtr<FNetVarBatch>(new FNetVarBatch(Key.Unknown00, Key.BatchId));
	}

	TUniquePtr<FNetVarBatch> Batch; // +0x00 (ops appended by HandleMessage9 0x144655360[22284], taken by HandleMessage8 0x144663600[22284])
};

// A NetVars network message: 0x10 bytes {vtable, uint8 at +0x08}. The connection's receive 0x144670150[22284] allocates them (instance vtable
// 0x14776b280 in cases 0/1, +0x08 = a per-case constant) and UNetVarsManager::TickDataChannel 0x144679c40[22284] builds one {0x14776b280, true}.
// Only the polymorphic delete (vtable slot 0, flag 1) is used by reconstructed code (0x14464d7f0[22284], 0x144672d40[22284]). Name INFERRED.
class NETVARS_API FNetVarMessage
{
public:
	virtual ~FNetVarMessage() {}

	uint8 Code = 0; // +0x08 the message type: the first byte on the wire (send 0x1446782d0[22284], receive 0x144670150[22284])
};

// (mc helper #48) The message types the send 0x1446782d0[22284] serializes (switch on Code: 3 -> 0x14464f660[22284], 4 -> 0x14464f490[22284], 5 -> one uint64,
// 6 -> 0x14464f560[22284]). Each has a one-slot vtable (the deleting dtor). Layouts from the allocation sites (SendBatch 0x144678870[22284] / 0x1446784e0[22284],
// receive 0x144670150[22284] cases 3..6) and the serializers. Names INFERRED.

// Element of FNetVarMessage3::Unknown20: 8 bytes, zeroed on read (0x144643920[22284]: per element Ar << uint16, Ar << int32 through the byte-swap
// helper 0x1411340d0). (mc helper #52) Built by the gap walk 0x144648490[22284]: a run of Count unused linked record indices starting at Start
// (NetVarCollectIndexGaps, UNetVarSystem.cpp). Names INFERRED.
struct FNetVarMessage3Entry
{
	uint16 Unknown00 = 0; // +0x00 first skipped index (Start)
	int32 Unknown04 = 0;  // +0x04 number of skipped indices (Count)

	friend FArchive& operator<<(FArchive& Ar, FNetVarMessage3Entry& Entry)
	{
		Ar << Entry.Unknown00;
		Ar << Entry.Unknown04;
		return Ar;
	}
};

// (mc helper #52) One entry of a snapshot's parent overrides (FNetVarStoreData::ParentOverrides): stride 32, serialized by the TArray operator<<
// 0x144643be0[22284] (both directions; element = uint16, FString, uint16). Built by FNetVarStoreInstance::MakeSnapshotMessage 0x144666b70[22284], read by
// ApplySnapshot 0x144672820[22284]. Names INFERRED.
struct FNetVarSnapshotOverride
{
	uint16 ChildIndex = 0;     // +0x00 the override map key (a linked record index of this store)
	FString InstanceName;      // +0x08 the name of the instance that owns the override target's store
	uint16 TargetIndex = 0;    // +0x18 the target's linked record index (FNetVarId::Local.Index)

	friend FArchive& operator<<(FArchive& Ar, FNetVarSnapshotOverride& Entry)
	{
		Ar << Entry.ChildIndex;
		Ar << Entry.InstanceName; // 0x140fcf180
		Ar << Entry.TargetIndex;
		return Ar;
	}
};

// Code 3: Malloc 0x40, vtable 0x1480238A8[22284] (receive case 0x1446702fd[22284] zeroes +0x10..+0x3F). (mc helper #52) The instance SNAPSHOT: built by
// FNetVarStoreInstance::MakeSnapshotMessage 0x144666b70[22284] for each instance when the server endpoint gets message 1 (HandleMessage10 0x1446776b0[22284]),
// applied on the client by FNetVarStoreInstance::ApplySnapshot 0x144672820[22284] (HandleMessage11 0x144672c90[22284]). Field names kept for the asserts.
class NETVARS_API FNetVarMessage3 : public FNetVarMessage
{
public:
	FNetVarMessage3() { Code = 3; }

	// 0x14464f660[22284]
	friend FArchive& operator<<(FArchive& Ar, FNetVarMessage3& Msg)
	{
		Ar << Msg.Unknown10;
		Ar << Msg.Unknown18;
		Ar << Msg.Unknown20; // 0x144643920[22284]
		Ar << Msg.Unknown30; // 0x14103e800 (TArray<uint8>)
		return Ar;
	}

	uint16 Unknown10 = 0;                     // +0x10 FNetVarStoreInstance::Id (key of UNetVarSystem::InstancesById on the client)
	uint64 Unknown18 = 0;                     // +0x18 FNetVarStoreInstance::Unknown2C, sign-extended (0x144666b70[22284]); not read by ApplySnapshot
	TArray<FNetVarMessage3Entry> Unknown20;   // +0x20 the unused linked index runs (0x144648490[22284])
	TArray<uint8> Unknown30;                  // +0x30 TArray<FNetVarSnapshotOverride>, then the root node (NetVarSerializeNode)
};

// Code 4: opens a batch. Malloc 0x20, vtable 0x14776b1e0 (dtor 0x140fab010, sized Free 0x20).
class NETVARS_API FNetVarBatchBeginMessage : public FNetVarMessage
{
public:
	FNetVarBatchBeginMessage() { Code = 4; } // (mc helper #52) receive case 4 0x144670358[22284]: +0x10 / +0x18 zeroed
	FNetVarBatchBeginMessage(uint64 InUnknown00, uint64 InBatchId) : Unknown00(InUnknown00), BatchId(InBatchId) { Code = 4; }

	// 0x14464f490[22284]
	friend FArchive& operator<<(FArchive& Ar, FNetVarBatchBeginMessage& Msg)
	{
		Ar << Msg.Unknown00;
		Ar << Msg.BatchId;
		return Ar;
	}

	uint64 Unknown00 = 0; // +0x10 FNetVarBatch::Unknown00
	uint64 BatchId = 0;   // +0x18 FNetVarBatch::BatchId
};

// Code 5: closes a batch. Malloc 0x18, vtable 0x1475531a8 (dtor 0x140faae60, sized Free 0x18). The send writes BatchId inline.
class NETVARS_API FNetVarBatchEndMessage : public FNetVarMessage
{
public:
	FNetVarBatchEndMessage() { Code = 5; } // (mc helper #52) receive case 5 0x1446703a3[22284]: +0x10 zeroed
	explicit FNetVarBatchEndMessage(uint64 InBatchId) : BatchId(InBatchId) { Code = 5; }

	uint64 BatchId = 0; // +0x10
};

// Code 6: one serialized op of a batch. Malloc 0x38, vtable 0x1480238B0[22284] (dtor 0x145dd1ff0 frees +0x18, sized Free 0x38).
class NETVARS_API FNetVarOpMessage : public FNetVarMessage
{
public:
	FNetVarOpMessage() { Code = 6; } // (mc helper #52) receive case 6 0x14467042d[22284]: +0x10 / +0x18..+0x2F / +0x30 zeroed
	FNetVarOpMessage(uint8 InKind, TArray<uint8>&& InData, uint64 InBatchId, uint16 InInstanceId)
		: Kind(InKind), Data(MoveTemp(InData)), BatchId(InBatchId), InstanceId(InInstanceId) { Code = 6; }

	// 0x14464f560[22284]
	friend FArchive& operator<<(FArchive& Ar, FNetVarOpMessage& Msg)
	{
		Ar << Msg.Kind;
		Ar << Msg.BatchId;
		Ar << Msg.InstanceId;
		Ar << Msg.Data; // 0x14103e800
		return Ar;
	}

	uint8 Kind = 0;        // +0x10 FNetVarOp::Kind
	TArray<uint8> Data;    // +0x18 the op as written by its Serialize
	uint64 BatchId = 0;    // +0x28
	uint16 InstanceId = 0; // +0x30 FNetVarOp::InstanceId
};

// Raw byte payloads travel as heap-allocated TArray<uint8>* and the callee deletes them (send 0x144678060[22284] and receive 0x144670150[22284] both end
// with Free(Data->GetData()) + Free(Data, 0x10)).
DECLARE_DELEGATE_OneParam(FNetVarDataDelegate, TArray<uint8>* /*Data, owned by the callee*/);
// Message delegates: one per received message type. Parameter INFERRED: an 8-byte trivially copyable value that the receive switch fills with
// a freshly allocated FNetVarMessage (0x144670258[22284]..0x144670479[22284]) and that the endpoint lambdas wrap for the handler (see FNetVarEndpoint).
DECLARE_DELEGATE_OneParam(FNetVarMessageDelegate, FNetVarMessage* /*Msg, inferred*/);

// The per-player connection (shipping sizeof 0xA0; operator new 0xA0 in AA2GameModeBase::PostLogin 0x1453f20b0[22284] and
// UNetVarsManager::TickDataChannel 0x144679c40[22284], deleted with Free 0xA0 after the dtor 0x14464d7f0[22284]). The dtor is the implicit member
// teardown: the eight delegates from +0x88 down to +0x18, then the owned message array at +0x00.
class NETVARS_API FNetVarConnection
{
public:
	// Non-copyable (owns its messages); needed because NETVARS_API instantiates every special member of an exported class.
	FNetVarConnection() = default;
	FNetVarConnection(const FNetVarConnection&) = delete;
	FNetVarConnection& operator=(const FNetVarConnection&) = delete;

	// 0x144670150[22284] (bound raw to UNetVarDataChannel::OnDataReceived): counts the bytes, reads the message-type byte and dispatches it.
	void ReceiveData(TArray<uint8>* Data);
	// (mc helper #48) 0x1446782d0[22284] (9 callers): new TArray<uint8> (Malloc 0x10), FMemoryWriter on it, the Code byte, then the message body by
	// Code (3/4/5/6; other codes send the code byte only), then SendData.Execute(Data) (no IsBound check). Msg is owned (deleted on return).
	// Name INFERRED.
	void SendMessage(TUniquePtr<FNetVarMessage> Msg);

	TArray<TUniquePtr<FNetVarMessage>> Unknown00; // +0x00 owned messages (deleted through vtable slot 0 in 0x14464d7f0[22284]). NOTE: no writer identified (empty in this reconstruction)
	APlayerController* PlayerController = nullptr; // +0x10 the owning player (PostLogin 0x1453f2281[22284]; key of FNetVarServerEndpoint::ConnectionsByController)
	// +0x18..+0x78: one delegate per received message type (receive 0x144670150[22284]: case N executes the delegate at +0x18 + 0x10 * N).
	FNetVarMessageDelegate OnMessage0;            // +0x18 (case 0; not bound by the server endpoint)
	FNetVarMessageDelegate OnMessage1;            // +0x28 (case 1; server lambda -> slot 10)
	FNetVarMessageDelegate OnMessage2;            // +0x38 (case 2; server lambda -> slot 12)
	FNetVarMessageDelegate OnMessage3;            // +0x48 (case 3; server lambda -> slot 11)
	FNetVarMessageDelegate OnMessage4;            // +0x58 (case 4; server lambda -> slot 7)
	FNetVarMessageDelegate OnMessage5;            // +0x68 (case 5; server lambda -> slot 8)
	FNetVarMessageDelegate OnMessage6;            // +0x78 (case 6; server lambda -> slot 9)
	FNetVarDataDelegate SendData;                 // +0x88 bound to UNetVarDataChannel::SendData 0x144678060[22284] (BindUObject 0x144c66940)
	int32 BytesReceived = 0;                      // +0x98 (0x144670176[22284]: += Data->Num())
};

// Common base of the two endpoints (shipping vtable layout: 15 slots; base size 0x70). UNetVarSystem +0x198 points at the endpoint of either kind
// (0x144668680[22284]). Slots 1..6 are the shared empty body 0x140faad80 in both vtables (signatures unknown; slot 1 is called every frame by
// UNetVarsManager::TickDataChannel 0x144679df0[22284]). Slots 7..12 are the message handlers the server lambdas call with (Connection, &Msg).
class NETVARS_API FNetVarEndpoint
{
public:
	// Non-copyable (owns IncomingBatches); needed because NETVARS_API instantiates every special member of an exported class.
	FNetVarEndpoint() = default;
	FNetVarEndpoint(const FNetVarEndpoint&) = delete;
	FNetVarEndpoint& operator=(const FNetVarEndpoint&) = delete;
	virtual ~FNetVarEndpoint() {}
	virtual void UnknownVirtual1() {} // slot 1, 0x140faad80 (empty)
	virtual void UnknownVirtual2() {} // slot 2, 0x140faad80 (empty)
	virtual void UnknownVirtual3() {} // slot 3, 0x140faad80 (empty)
	virtual void UnknownVirtual4() {} // slot 4, 0x140faad80 (empty)
	virtual void UnknownVirtual5() {} // slot 5, 0x140faad80 (empty)
	virtual void UnknownVirtual6() {} // slot 6, 0x140faad80 (empty)
	// Handler parameters INFERRED: the lambdas pass the address of their by-value 8-byte argument, and the default body 0x144672d40[22284] deletes
	// *Msg through its vtable (flag 1), which is what destroying a by-value TUniquePtr parameter does in the callee (MSVC).
	virtual void HandleMessage7(FNetVarConnection* Connection, TUniquePtr<FNetVarMessage> Msg);  // slot 7, 0x144656800[22284] (shared by both endpoints)
	virtual void HandleMessage8(FNetVarConnection* Connection, TUniquePtr<FNetVarMessage> Msg);  // slot 8, 0x144663600[22284] (shared)
	virtual void HandleMessage9(FNetVarConnection* Connection, TUniquePtr<FNetVarMessage> Msg);  // slot 9, 0x144655360[22284] (shared)
	virtual void HandleMessage10(FNetVarConnection* Connection, TUniquePtr<FNetVarMessage> Msg) {} // slot 10, default 0x144672d40[22284] (Msg destroyed)
	virtual void HandleMessage11(FNetVarConnection* Connection, TUniquePtr<FNetVarMessage> Msg) {} // slot 11, default 0x144672d40[22284]
	virtual void HandleMessage12(FNetVarConnection* Connection, TUniquePtr<FNetVarMessage> Msg) {} // slot 12, default 0x144672d40[22284]
	// (bin0 helper #14) slot 13: applies a received batch: PendingBatchIds.Remove(Batch->BatchId), System->ApplyMessages(Batch); the server then
	// forwards it (slot 14). Batch by value (the callee destroys it: tail jmp 0x1446500a0[22284]). Called through vtable +0x68 by HandleMessage8 0x144663600[22284].
	virtual void ApplyBatch(TUniquePtr<FNetVarBatch> Batch) = 0;
	// (bin0 helper #14) slot 14: sends a batch (client 0x1446784e0[22284] records Batch->BatchId in PendingBatchIds first; server 0x144678870[22284]): per target
	// connection a FNetVarBatchBeginMessage, one FNetVarOpMessage per op, a FNetVarBatchEndMessage (mc helper #48). Name INFERRED.
	virtual void SendBatch(TUniquePtr<FNetVarBatch> Batch) = 0;

	UNetVarSystem* System = nullptr; // +0x08 set by UNetVarSystem::CreateEndpoint 0x144668680[22284] right after construction
	// +0x10 (mc helper #52) batches being received, by BatchId (pair stride 24: uint64 key, owning pointer, hash links; hash = GetTypeHash(uint64)).
	// HandleMessage7 adds, HandleMessage9 appends ops, HandleMessage8 takes and applies. The client dtor's 0x1446605c0[22284] is this map's dtor. Name INFERRED.
	TMap<uint64, TUniquePtr<FNetVarIncomingBatch>> IncomingBatches; // +0x10
	// +0x60 ids of batches sent and not yet applied back (client SendBatch 0x1446784e0[22284] adds at +0x68 Num; ApplyBatch removes, TArray<8-byte>::Remove
	// 0x141207070). Name INFERRED.
	TArray<uint64> PendingBatchIds; // +0x60
};

// The server endpoint (shipping sizeof 0xE0, vtable 0x148023930[22284]; UNetVarSystem +0x1A0).
class NETVARS_API FNetVarServerEndpoint : public FNetVarEndpoint
{
public:
	virtual ~FNetVarServerEndpoint() override; // 0x1446509a0[22284]
	virtual void HandleMessage10(FNetVarConnection* Connection, TUniquePtr<FNetVarMessage> Msg) override; // slot 10, 0x1446776b0[22284]
	virtual void ApplyBatch(TUniquePtr<FNetVarBatch> Batch) override; // slot 13, 0x1446710a0[22284]
	virtual void SendBatch(TUniquePtr<FNetVarBatch> Batch) override;  // slot 14, 0x144678870[22284]

	// 0x144652260[22284]: registers a player connection and binds its message delegates to this endpoint's handlers.
	void AddConnection(FNetVarConnection* Connection);
	// 0x144675540[22284]: removes and deletes the connection of a player that logged out.
	void RemoveConnection(APlayerController* PlayerController);

	TArray<FNetVarConnection*> Connections;                                 // +0x70 owned (deleted by the dtor 0x1446509a0[22284])
	TMap<APlayerController*, FNetVarConnection*> ConnectionsByController;   // +0x80
	// +0xD0 (mc helper #52) connections that were sent the snapshot (added at the end of HandleMessage10 0x1446776b0[22284]); SendBatch's default targets.
	TArray<FNetVarConnection*> Unknown0D0;                                  // +0xD0
};

// The client endpoint (shipping sizeof 0x78, vtable 0x1480238B8[22284]; UNetVarSystem +0x1A8).
class NETVARS_API FNetVarClientEndpoint : public FNetVarEndpoint
{
public:
	virtual ~FNetVarClientEndpoint() override; // 0x144650700[22284]
	virtual void HandleMessage11(FNetVarConnection* InConnection, TUniquePtr<FNetVarMessage> Msg) override; // slot 11, 0x144672c90[22284]
	virtual void ApplyBatch(TUniquePtr<FNetVarBatch> Batch) override; // slot 13, 0x144671050[22284]
	virtual void SendBatch(TUniquePtr<FNetVarBatch> Batch) override;  // slot 14, 0x1446784e0[22284]

	// 0x144678ca0[22284]: Connection = InConnection (the previous one is not deleted), then six lambdas capturing this are bound raw into its message
	// delegates; each calls the handler slot with (Connection (+0x70), Msg): OnMessage4 -> 7, 5 -> 8, 6 -> 9, 2 -> 12, 1 -> 10, 3 -> 11 (instance
	// vtables 0x1480e3b18 / 4C8 / 530 / 598 / 600 / 668, Execute 0x1446dfb50 / 38b0 / 3910 / 3a30 / 39d0 / 3970). Name INFERRED.
	void SetConnection(FNetVarConnection* InConnection);

	FNetVarConnection* Connection = nullptr; // +0x70 owned (deleted by the dtor 0x144650700[22284]); set by SetConnection 0x144678ca0[22284]
};
