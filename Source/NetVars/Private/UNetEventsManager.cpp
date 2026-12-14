// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1446bb330): owned function CHANGED since CL 22284 (0x144641c30); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1446d95f0): cited-game function CHANGED since CL 22284 (0x14465d5d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14466a240); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x144673f00); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14467c440); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1446ff5a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453803d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145380b70); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453810f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453811d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145381850); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145381ec0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145382360); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145382670); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453828c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145383720); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14538cc20); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145390230); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453b1970); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453b1bc0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453e0510); re-reconstruct from the 31419 binary
// NOTE: Done: SendEvent 0x14541f9d0 (inline in shipping), BroadcastEvent 0x1446d94f0 / 0x1446d95f0, OnWorldBeginPlay, TriggerEvent(EventID) 0x1446e4ee0,
// NOTE:   TriggerEvent(EventID, Data) 0x14466a240[22284], FindOrAddEvent 0x1446e23a0, RemoveObjectListeners 0x14467c440[22284].
// NOTE: (mc helper #38) Event model: FNetEvent (void events, vtable 0x1480df7b0: slot 0 RemoveListener, slot 1 dtor; listener arrays +0x08 server /
// NOTE:   +0x18) and TNetEvent<T> (vtable 0x148554638[22284] for int32: + slots 2..4 HandleServerEvent / HandleEvent / HandlePromise, typed arrays
// NOTE:   +0x28 server / +0x38). Header templates (instantiated in the caller modules): typed SendEvent (0x145383720[22284] int32; 0x144744a90 / 0x144745430 /
// NOTE:   0x144744dc0 / 0x144745100 for UModuleStateLuaAPI), FindOrAddTypedEvent<int32> 0x1453803d0[22284], AddServerListener 0x145382670[22284], AddListener<int32>
// NOTE:   0x145381ec0[22284], FNetEventArgs (0x14473e370 / 0x14473e3d0 / 0x14473e2c0 / 0x14473e2d0 = inline FArchive operator<<).
// NOTE: Layout (mc helper #38): non-reflected members re-ordered to their shipping offsets (+0xA8 PendingSendContext, +0xB8 second promise map,
// NOTE:   +0x108 bHasAuthority, +0x128 Events, +0x178 ObjectListeners, +0x1C8 QueuedSends), asserted below (shipping config).
// NOTE: The ctor (0x1446bb330) only default-initializes members (FRWLock +0x40, maps +0x48 / +0xB8 / +0x128 / +0x178, arrays +0xA8 / +0x1C8),
// NOTE:   so no explicit ctor is declared. The dtor 0x1446c7ca0 is implicit (member dtors only).
// NOTE: Slots: only OnWorldBeginPlay (91) differs from UTickableWorldSubsystem besides the dtor; slots 88/89 are the shared empty
// NOTE:   Initialize/Deinitialize bodies (0x14142a1d0 / 0x143f698a0) of the parent.
#include "UNetEventsManager.h"
#include "UNetEventsBridge.h"
#include "Engine/World.h"
#include "Serialization/MemoryReader.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UNetEventsManager, PendingPromisesLock) == 0x40, "UNetEventsManager::PendingPromisesLock shipping +0x40");
static_assert(STRUCT_OFFSET(UNetEventsManager, PendingPromises) == 0x48, "UNetEventsManager::PendingPromises shipping +0x48");
static_assert(STRUCT_OFFSET(UNetEventsManager, PendingSendContext) == 0xA8, "UNetEventsManager::PendingSendContext shipping +0xA8");
static_assert(STRUCT_OFFSET(UNetEventsManager, PendingPromises0B8) == 0xB8, "UNetEventsManager::PendingPromises0B8 shipping +0xB8");
static_assert(STRUCT_OFFSET(UNetEventsManager, bHasAuthority) == 0x108, "UNetEventsManager::bHasAuthority shipping +0x108");
static_assert(STRUCT_OFFSET(UNetEventsManager, myBridge) == 0x110, "UNetEventsManager::myBridge shipping +0x110");
static_assert(STRUCT_OFFSET(UNetEventsManager, Events) == 0x128, "UNetEventsManager::Events shipping +0x128");
static_assert(STRUCT_OFFSET(UNetEventsManager, ObjectListeners) == 0x178, "UNetEventsManager::ObjectListeners shipping +0x178");
static_assert(STRUCT_OFFSET(UNetEventsManager, QueuedSends) == 0x1C8, "UNetEventsManager::QueuedSends shipping +0x1C8");
static_assert(sizeof(UNetEventsManager) == 0x1D8, "UNetEventsManager shipping size 0x1D8");
static_assert(sizeof(FNetEvent) == 0x28, "FNetEvent shipping size 0x28 (Malloc 0x28 in 0x1446e23a0)");
static_assert(sizeof(TNetEvent<int32>) == 0x48, "TNetEvent<int32> shipping size 0x48 (Malloc 0x48 in 0x1453803d0[22284])");
static_assert(sizeof(FQueuedNetEventSend) == 0x38, "FQueuedNetEventSend shipping stride 0x38");
#endif

// slot 91 0x1446ea660
void UNetEventsManager::OnWorldBeginPlay(UWorld& InWorld)
{
	if (InWorld.GetNetMode() != NM_Client)
	{
		bHasAuthority = true;
	}
}

// 0x1446e4ee0
void UNetEventsManager::TriggerEvent(const FString& EventID)
{
	if (!Events.Contains(EventID))
	{
		return;
	}
	FNetEvent* Handler = Events[EventID];
	if (Handler)
	{
		if (bHasAuthority)
		{
			for (FSimpleDelegate* Listener : Handler->ServerListeners)
			{
				Listener->ExecuteIfBound();
			}
		}
		for (FSimpleDelegate* Listener : Handler->Listeners)
		{
			Listener->ExecuteIfBound();
		}
	}
}

// 0x14466a240[22284]
void UNetEventsManager::TriggerEvent(const FString& EventID, const TArray<uint8>& Data)
{
	// 0x1446e1aa0 (key by value); the handler is used through its payload slots without a type check, as in shipping.
	FNetEventWithPayload* Handler = static_cast<FNetEventWithPayload*>(Events.FindRef(EventID));
	if (Handler)
	{
		if (bHasAuthority)
		{
			FMemoryReader ServerReader(Data);
			Handler->HandleServerEvent(GetWorld(), ServerReader);
		}
		FMemoryReader Reader(Data);
		Handler->HandleEvent(GetWorld(), Reader);
	}
}

// 0x14541f9d0 (inline in shipping)
void UNetEventsManager::SendEvent(const FString& EventID)
{
	if (bHasAuthority)
	{
		BroadcastEvent(EventID); // 0x1446d94f0 (tail call)
	}
	else if (myBridge)
	{
		if (PendingSendContext.Num() != 0)
		{
			FQueuedNetEventSend& Queued = QueuedSends.AddDefaulted_GetRef(); // grow 0x140ffe630
			Queued.Context = PendingSendContext;
			Queued.EventID = EventID;
			PendingSendContext.Empty(); // Num = 0, then shrink 0x140fc5de0(.., 0)
		}
		else
		{
			myBridge->TriggerEventOnServer(EventID); // UHT caller 0x1446f62e0 (tail call)
		}
	}
}

// 0x1446d94f0
void UNetEventsManager::BroadcastEvent(const FString& EventID)
{
	for (UNetEventsBridge* Bridge : otherBridges)
	{
		if (Bridge)
		{
			Bridge->InvokeEventOnClient(EventID); // FName "InvokeEventOnClient" 0x149d23788, ProcessEvent
		}
	}
	TriggerEvent(EventID); // 0x1446e4ee0 (tail call)
}

// 0x1446d95f0
void UNetEventsManager::BroadcastEvent(const FString& EventID, const TArray<uint8>& Data)
{
	for (UNetEventsBridge* Bridge : otherBridges)
	{
		if (Bridge)
		{
			Bridge->InvokeEventOnClient_Param(EventID, Data); // UHT caller inlined: param copies, FindFunctionChecked, ProcessEvent (vt +0x268)
		}
	}
	TriggerEvent(EventID, Data); // 0x14466a240[22284] (tail call)
}

// 0x1446e23a0
FNetEvent* UNetEventsManager::FindOrAddEvent(FString EventID)
{
	if (!Events.Contains(EventID))
	{
		FNetEvent* Event = new FNetEvent(); // Malloc 0x28, vtable 0x1480df7b0
		Events.Add(EventID, Event);         // 0x14118e5a0 (key copied)
		return Event;
	}
	return Events[EventID];
}

// 0x14467c440[22284]
void UNetEventsManager::RemoveObjectListeners(UObject* Object)
{
	if (ObjectListeners.Contains(Object))
	{
		for (TPair<FNetEvent*, FNetEventDelegateBase*>& Listener : ObjectListeners[Object])
		{
			Listener.Key->RemoveListener(Listener.Value); // slot 0
		}
		ObjectListeners.Remove(Object); // 0x144673f00[22284]
	}
}

// 0x1446d1f60
void UNetEventsManager::AdoptLocalBridge(UNetEventsBridge* Bridge)
{
	if (bHasAuthority)
	{
		return;
	}
	if (myBridge)
	{
		myBridge->bClientEventsEnabled = false;
	}
	myBridge = Bridge;
	Bridge->bClientEventsEnabled = true;
}
