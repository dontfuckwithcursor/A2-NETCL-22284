// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Async/Future.h"
#include "Misc/Guid.h"
#include "NetVarsTypes.h"
#include "Serialization/MemoryWriter.h"
#include "Subsystems/WorldSubsystem.h"
#include "UNetEventsBridge.h"
#include "UNetEventsManager.generated.h"

class UActorReplicationBridge;
class UReplicationSystem;

// Common base of every heap delegate the events hold (TDelegate<void(...)> is a TDelegateBase; shipping sizeof 0x10, deleted with
// sized delete 0x10 after Unbind).
using FNetEventDelegateBase = FDefaultDelegateUserPolicy::FDelegateExtras;

// (mc helper #38) Payload (de)serialization used by the event templates. Shipping instantiations take a context object first and do not
// read it: the send side passes the manager (0x1453811d0[22284] / 0x14473e030.. called with rcx = UNetEventsManager*), the receive side passes
// the world (TNetEvent::HandleServerEvent 0x1453b1bc0[22284] calls 0x1453810f0[22284] with rcx = World). Each value goes through the stock inline
// FArchive operator<< (fast-path buffer first): 0x14473e370 = int32/float (ICF-shared), 0x14473e3d0 = bool, 0x14473e2c0 = FName (vt +0x160),
// 0x14473e2d0 = FString (0x140fcf180).
struct FNetEventArgs
{
	template<typename T>
	static void SerializeArg(UObject* Context, FArchive& Ar, T& Value)
	{
		Ar << Value;
	}

	// Object pointers (A2 0x145381850[22284], e.g. the goal event's disc). In a standalone world (GetNetMode() == NM_Standalone) shipping writes the
	// raw pointer bits. Networked worlds use the object's net GUID (and record the object in PendingSendContext until it replicates);
	// that path belongs to the replication layer and is approximated here by the raw pointer as well (valid for local dispatch only).
	template<typename T>
	static void SerializeArg(UObject* Context, FArchive& Ar, T*& Value)
	{
		static_assert(TIsDerivedFrom<T, UObject>::Value, "net event pointers must be UObjects");
		UPTRINT Bits = reinterpret_cast<UPTRINT>(Value);
		Ar << Bits;
		Value = reinterpret_cast<T*>(Bits);
	}

	// Last value: by value, then SerializeArg on the copy (0x1453811d0[22284] int32, 0x14473e180 bool, 0x14473dfa0 float, 0x14473e150 FString).
	template<typename T>
	static void SerializeArgs(UObject* Context, FArchive& Ar, T Value)
	{
		SerializeArg(Context, Ar, Value);
	}

	// Every value by value; the first is serialized, then the rest is passed on by value (0x14473e100 FName+bool, 0x14473e050 FName+float,
	// 0x14473e0a0 FName+FString: the FString copy is made after the FName write).
	template<typename T, typename TNext, typename... TRest>
	static void SerializeArgs(UObject* Context, FArchive& Ar, T Value, TNext Next, TRest... Rest)
	{
		SerializeArg(Context, Ar, Value);
		SerializeArgs(Context, Ar, Next, Rest...);
	}
};

// Handler of an event without payload, stored in UNetEventsManager::Events (shipping +0x128). Shipping sizeof 0x28, vtable 0x1480df7b0
// (2 slots), created by UNetEventsManager::FindOrAddEvent 0x1446e23a0. The typed handlers (TNetEvent) derive from it and keep these arrays.
class FNetEvent
{
public:
	// slot 0, 0x1446f7f20: called with each (event, delegate) pair of an object by UNetEventsManager::RemoveObjectListeners 0x14467c440[22284].
	virtual void RemoveListener(FNetEventDelegateBase* Delegate)
	{
		FSimpleDelegate* Listener = static_cast<FSimpleDelegate*>(Delegate);
		Listener->Unbind();
		ServerListeners.Remove(Listener); // 0x141207070
		Listeners.Remove(Listener);
		delete Listener;
	}
	// slot 1, 0x1426ba170 (scalar deleting dtor, sized delete 0x28; ICF-shared). Frees the arrays only: the listeners are not deleted here.
	virtual ~FNetEvent() = default;

	TArray<FSimpleDelegate*> ServerListeners; // +0x08: run only on authority (TriggerEvent 0x1446e4ee0)
	TArray<FSimpleDelegate*> Listeners;       // +0x18
};

// Interface of the payload handlers, called by TriggerEvent(EventID, Data) 0x14466a240[22284] and the TriggerServerPromise lambda 0x1446c9ea0.
// No own members, no own vtable in shipping (only the TNetEvent vtables carry slots 2..4).
class FNetEventWithPayload : public FNetEvent
{
public:
	virtual void HandleServerEvent(UWorld* World, FArchive& Ar) = 0;         // slot 2 (+0x10)
	virtual void HandleEvent(UWorld* World, FArchive& Ar) = 0;               // slot 3 (+0x18)
	virtual TArray<uint8> HandlePromise(UWorld* World, FArchive& Ar) = 0;    // slot 4 (+0x20)
};

// Handler of an event with one payload value. Shipping instantiation TNetEvent<int32>: sizeof 0x48, vtable 0x148554638[22284] (A2 module),
// created by UNetEventsManager::FindOrAddEvent<int32> 0x1453803d0[22284].
template<typename T>
class TNetEvent : public FNetEventWithPayload
{
public:
	using FListener = TDelegate<void(T)>;

	// slot 0, 0x1446ff5a0[22284] (ICF-shared): the typed arrays only.
	virtual void RemoveListener(FNetEventDelegateBase* Delegate) override
	{
		FListener* Listener = static_cast<FListener*>(Delegate);
		Listener->Unbind();
		TypedServerListeners.Remove(Listener); // 0x141207070
		TypedListeners.Remove(Listener);
		delete Listener;
	}

	// slot 1, 0x145390230[22284] -> 0x14538cc20[22284]: deletes every typed listener, then the member dtors.
	virtual ~TNetEvent() override
	{
		for (FListener* Listener : TypedServerListeners)
		{
			delete Listener;
		}
		for (FListener* Listener : TypedListeners)
		{
			delete Listener;
		}
	}

	// slot 2, 0x1453b1bc0[22284]: read the value (0x1453810f0[22284] -> 0x14473e370, context = World), then every typed server listener (loop inlined).
	virtual void HandleServerEvent(UWorld* World, FArchive& Ar) override
	{
		T Value = T();
		FNetEventArgs::SerializeArg(World, Ar, Value);
		for (FListener* Listener : TypedServerListeners)
		{
			Listener->ExecuteIfBound(Value); // IsSafeToExecute (vt +0x30), then Execute (vt +0x60)
		}
	}

	// slot 3, 0x1453b1970[22284]: read the value, then BroadcastToListeners 0x145380b70[22284] (shipping also passes a constant 0 in r8 that the callee
	// never reads).
	virtual void HandleEvent(UWorld* World, FArchive& Ar) override
	{
		T Value = T();
		FNetEventArgs::SerializeArg(World, Ar, Value);
		BroadcastToListeners(Value);
	}

	// slot 4, 0x140ff2980 (ICF-shared): empty reply.
	virtual TArray<uint8> HandlePromise(UWorld* World, FArchive& Ar) override
	{
		return TArray<uint8>();
	}

	// 0x145380b70[22284]
	void BroadcastToListeners(const T& Value)
	{
		for (FListener* Listener : TypedListeners)
		{
			Listener->ExecuteIfBound(Value);
		}
	}

	TArray<FListener*> TypedServerListeners; // +0x28
	TArray<FListener*> TypedListeners;       // +0x38: AddListener<T> (0x145381ec0[22284]) adds here
};

// Handler of an event with two payload values (A2: <FGoalInfo, ADiscEntity*> created by 0x1453e0510[22284] for UGoalComponent's
// "_GoalComponent_PostGoalWithDisc"). Same slot layout as TNetEvent<T>; the values are read in order.
template<typename T1, typename T2>
class TNetEvent2 : public FNetEventWithPayload
{
public:
	using FListener = TDelegate<void(T1, T2)>;

	virtual void RemoveListener(FNetEventDelegateBase* Delegate) override
	{
		FListener* Listener = static_cast<FListener*>(Delegate);
		Listener->Unbind();
		TypedServerListeners.Remove(Listener);
		TypedListeners.Remove(Listener);
		delete Listener;
	}

	virtual ~TNetEvent2() override
	{
		for (FListener* Listener : TypedServerListeners)
		{
			delete Listener;
		}
		for (FListener* Listener : TypedListeners)
		{
			delete Listener;
		}
	}

	virtual void HandleServerEvent(UWorld* World, FArchive& Ar) override
	{
		T1 First = T1();
		T2 Second = T2();
		FNetEventArgs::SerializeArg(World, Ar, First);
		FNetEventArgs::SerializeArg(World, Ar, Second);
		for (FListener* Listener : TypedServerListeners)
		{
			Listener->ExecuteIfBound(First, Second);
		}
	}

	virtual void HandleEvent(UWorld* World, FArchive& Ar) override
	{
		T1 First = T1();
		T2 Second = T2();
		FNetEventArgs::SerializeArg(World, Ar, First);
		FNetEventArgs::SerializeArg(World, Ar, Second);
		for (FListener* Listener : TypedListeners)
		{
			Listener->ExecuteIfBound(First, Second);
		}
	}

	virtual TArray<uint8> HandlePromise(UWorld* World, FArchive& Ar) override
	{
		return TArray<uint8>();
	}

	TArray<FListener*> TypedServerListeners; // +0x28
	TArray<FListener*> TypedListeners;       // +0x38: AddListener<T1, T2> (0x145382360[22284]) adds here
};

// 16-byte element of UNetEventsManager::PendingSendContext (shipping +0xA8). Trivially copied (memcpy). Meaning and writer not identified
// (the senders 0x14541f9d0 / 0x145383720[22284] / 0x144744a90.. only copy and empty it).
struct FNetEventSendContextEntry
{
	uint64 Value0 = 0; // +0x00
	uint64 Value1 = 0; // +0x08
};

// 0x38-byte element of UNetEventsManager::QueuedSends (shipping +0x1C8), built by SendEvent 0x14541f9d0 and the typed SendEvent
// instantiations (0x145383720[22284], 0x144744a90, ...). Consumer not identified.
struct FQueuedNetEventSend
{
	TArray<FNetEventSendContextEntry> Context; // +0x00: copy of PendingSendContext at send time
	FString EventID;                           // +0x10
	TArray<uint8> Data;                        // +0x20: serialized payload (empty for SendEvent(EventID))
	uint64 Unknown30 = 0;                      // +0x30: always 0 at the senders
};

// shipping size 0x1D8
UCLASS(Blueprintable, BlueprintType)
class NETVARS_API UNetEventsManager : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual TStatId GetStatId() const override
	{
		RETURN_QUICK_DECLARE_CYCLE_STAT(UNetEventsManager, STATGROUP_Tickables);
	}

public:
	// slot 91 (0x1446ea660)
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;

	// 0x1446d1f60 (name INFERRED; caller AVRPawn::BeginPlay for the local pawn): a non-authority manager adopts Bridge as myBridge and moves
	// the client-events flag (+0xB4) from the old bridge to it.
	void AdoptLocalBridge(UNetEventsBridge* Bridge);

	// 0x1446e4ee0: runs the listeners registered for EventID (server listeners only when bHasAuthority).
	void TriggerEvent(const FString& EventID);
	// 0x14466a240[22284]: same, with a serialized payload (read through FMemoryReader).
	void TriggerEvent(const FString& EventID, const TArray<uint8>& Data);

	// 0x14541f9d0 (header-inline in shipping; instantiated in the A2 module, callers: GolfCup, Driftball, BallSpawner, button components).
	// Authority: BroadcastEvent(EventID). Client with a bridge: queue into QueuedSends if PendingSendContext is non-empty, else
	// myBridge->TriggerEventOnServer(EventID).
	void SendEvent(const FString& EventID);
	// 0x1446d94f0 (authority path): every registered bridge gets InvokeEventOnClient(EventID), then TriggerEvent(EventID) runs locally.
	void BroadcastEvent(const FString& EventID);
	// 0x1446d95f0 (authority path of the typed sends): every registered bridge gets InvokeEventOnClient_Param(EventID, Data), then
	// TriggerEvent(EventID, Data) runs locally.
	void BroadcastEvent(const FString& EventID, const TArray<uint8>& Data);

	// (mc helper #38) Typed send, header template. Shipping instantiations: <int32> 0x145383720[22284] (A2: GameStateManager, EventComponent,
	// PhysicalComponent, TeamChange...), <FName> 0x144744a90, <FName, bool> 0x144745430, <FName, float> 0x144744dc0, <FName, FString>
	// 0x144745100 (SandboxEngine: UModuleStateLuaAPI). Values by value. Unlike SendEvent(EventID), the queue check comes first.
	template<typename TFirst, typename... TRest>
	void SendEvent(const FString& EventID, TFirst First, TRest... Rest)
	{
		TArray<uint8> Data;
		FMemoryWriter Writer(Data);
		FNetEventArgs::SerializeArgs(this, Writer, First, Rest...);
		if (PendingSendContext.Num() != 0)
		{
			QueuedSends.Add({ PendingSendContext, EventID, Data, 0 }); // grow 0x140ffe630, copies moved in
			PendingSendContext.Empty();                               // Num = 0, then shrink 0x140fc5de0(.., 0)
		}
		else if (bHasAuthority)
		{
			BroadcastEvent(EventID, Data); // 0x1446d95f0
		}
		else if (myBridge)
		{
			myBridge->TriggerEventOnServer_Param_API(EventID, Data); // 0x1446f63b0
		}
	}

	// 0x1446e23a0: the event without payload for EventID, created on first use (Malloc 0x28, null-checked new; Events.Emplace copies the key).
	FNetEvent* FindOrAddEvent(FString EventID);

	// (mc helper #38) Header template: the typed event for EventID, created on first use. Shipping <int32> 0x1453803d0[22284] (Malloc 0x48).
	// The found handler is not type-checked (static cast, as in shipping).
	template<typename T>
	TNetEvent<T>* FindOrAddTypedEvent(FString EventID)
	{
		if (!Events.Contains(EventID))
		{
			TNetEvent<T>* Event = new TNetEvent<T>();
			Events.Add(EventID, Event); // 0x14118e5a0
			return Event;
		}
		return static_cast<TNetEvent<T>*>(Events[EventID]);
	}

	// (mc helper #38) Header template 0x145382670[22284] (A2: UBasicButtonComponent slot 199): a UObject method listener that runs on authority
	// only. The heap delegate is recorded in ObjectListeners (removed by RemoveObjectListeners) and returned.
	template<typename UserClass>
	FSimpleDelegate* AddServerListener(UserClass* Object, void (UserClass::*Method)(), FString EventID)
	{
		FSimpleDelegate* Listener = new FSimpleDelegate(FSimpleDelegate::CreateUObject(Object, Method)); // vtable 0x1477342c0, move 0x140fe50e0
		FNetEvent* Event = FindOrAddEvent(EventID);                                                    // 0x1446e23a0
		ObjectListeners.FindOrAdd(Object).Add(TPair<FNetEvent*, FNetEventDelegateBase*>(Event, Listener)); // 0x14198fe60
		Event->ServerListeners.Add(Listener);
		return Listener;
	}

	// (mc helper #38) Header template 0x145381ec0[22284] (A2: UGameStateManagerComponent slot 199, <int32>): a UObject method listener with a
	// payload that runs everywhere the event is triggered (TNetEvent::TypedListeners).
	template<typename T, typename UserClass>
	TDelegate<void(T)>* AddListener(UserClass* Object, void (UserClass::*Method)(T), FString EventID)
	{
		TDelegate<void(T)>* Listener = new TDelegate<void(T)>(TDelegate<void(T)>::CreateUObject(Object, Method)); // vtable 0x147b5c9f8
		TNetEvent<T>* Event = FindOrAddTypedEvent<T>(EventID);                                              // 0x1453803d0[22284]
		ObjectListeners.FindOrAdd(Object).Add(TPair<FNetEvent*, FNetEventDelegateBase*>(Event, Listener));
		Event->TypedListeners.Add(Listener);
		return Listener;
	}

	// Typed server-only listener (A2 0x1453828c0[22284], UPhysicalComponent slot 199, <int32>): same bookkeeping, TypedServerListeners (+0x28).
	template<typename T, typename UserClass>
	TDelegate<void(T)>* AddServerListener(UserClass* Object, void (UserClass::*Method)(T), FString EventID)
	{
		TDelegate<void(T)>* Listener = new TDelegate<void(T)>(TDelegate<void(T)>::CreateUObject(Object, Method));
		TNetEvent<T>* Event = FindOrAddTypedEvent<T>(EventID);
		ObjectListeners.FindOrAdd(Object).Add(TPair<FNetEvent*, FNetEventDelegateBase*>(Event, Listener));
		Event->TypedServerListeners.Add(Listener);
		return Listener;
	}

	// Two-value variant (A2 0x145382360[22284], UGoalComponent slot 199): same bookkeeping as AddListener<T>, typed listeners (run everywhere).
	template<typename T1, typename T2, typename UserClass>
	TDelegate<void(T1, T2)>* AddListener(UserClass* Object, void (UserClass::*Method)(T1, T2), FString EventID)
	{
		using FEvent = TNetEvent2<T1, T2>;
		TDelegate<void(T1, T2)>* Listener = new TDelegate<void(T1, T2)>(TDelegate<void(T1, T2)>::CreateUObject(Object, Method));
		FEvent* Event = nullptr;
		if (!Events.Contains(EventID))
		{
			Event = new FEvent(); // 0x1453e0510[22284]
			Events.Add(EventID, Event);
		}
		else
		{
			Event = static_cast<FEvent*>(Events[EventID]);
		}
		ObjectListeners.FindOrAdd(Object).Add(TPair<FNetEvent*, FNetEventDelegateBase*>(Event, Listener));
		Event->TypedListeners.Add(Listener);
		return Listener;
	}

	// 0x14467c440[22284]: every listener Object registered is removed from its event (slot 0) and deleted, then the object's record is removed
	// (0x144673f00[22284]). Name INFERRED.
	void RemoveObjectListeners(UObject* Object);

	// shipping +0x40: guards PendingPromises (UNetEventsBridge::RecieveServerPromise takes it SHARED, see there).
	FRWLock PendingPromisesLock;
	// shipping +0x48 (0x30-byte set elements: FGuid key, 16-byte TPromise value). Filled elsewhere (not reconstructed yet).
	TMap<FGuid, TPromise<TArray<uint8>>> PendingPromises;

	UPROPERTY()
	TObjectPtr<UReplicationSystem> ReplicationSystem; // 0x0098
	UPROPERTY()
	TObjectPtr<UActorReplicationBridge> ReplicationBridge; // 0x00A0

	// shipping +0xA8 (non-reflected). See FNetEventSendContextEntry. The senders copy it into the queued entry and empty it.
	TArray<FNetEventSendContextEntry> PendingSendContext;
	// shipping +0xB8 (non-reflected): same map type as PendingPromises (the dtor 0x1446c7ca0 destroys both with 0x1446dc120). Use not identified.
	TMap<FGuid, TPromise<TArray<uint8>>> PendingPromises0B8;

	// shipping +0x108: set in OnWorldBeginPlay when the world is not a client (NM_Client).
	bool bHasAuthority = false;

	UPROPERTY(Instanced)
	TObjectPtr<UNetEventsBridge> myBridge; // 0x0110
	UPROPERTY()
	TArray<TObjectPtr<UNetEventsBridge>> otherBridges; // 0x0118

	// shipping +0x128 (non-reflected): event handlers by event ID (0x20-byte set elements; FindRef helper 0x1446e1aa0).
	TMap<FString, FNetEvent*> Events;
	// shipping +0x178 (non-reflected): per registering object, its (event, heap delegate) pairs (0x20-byte set elements, pointer hash).
	TMap<UObject*, TArray<TPair<FNetEvent*, FNetEventDelegateBase*>>> ObjectListeners;
	// shipping +0x1C8 (non-reflected): client sends deferred while PendingSendContext was non-empty.
	TArray<FQueuedNetEventSend> QueuedSends;
};
