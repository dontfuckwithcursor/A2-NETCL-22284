// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14460cd40); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14477d6c0): cited-game function CHANGED since CL 22284 (0x1446cb640); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1447236c0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145371770): owned function CHANGED since CL 22284 (0x14531e4f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145383720); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145384750); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145392290); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453e9970): owned function CHANGED since CL 22284 (0x145398290); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453f8110): cited-game function CHANGED since CL 22284 (0x14539ef70); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453a4110); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453ff970): owned function CHANGED since CL 22284 (0x1453a7280); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453a9130); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453b0630); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453b0bc0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453b0d70); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14541fbd0): cited-game function CHANGED since CL 22284 (0x1453ca0e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14541fde0): cited-game function CHANGED since CL 22284 (0x1453ca2c0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14541ff10): cited-game function CHANGED since CL 22284 (0x1453ca3c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453e1ec0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453e2110); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453e4400); re-reconstruct from the 31419 binary
// NOTE: Done: control flow of TriggerEventWithInt (0x14541fde0) and EventCompleteWithDiscArgument (0x1453f8110).
// NOTE: (mc helper #44) the event-name source is the prefab node's Idx (NetworkedObjectPrefab.h: GetPrefabNode(RootRef.Id)->GetData()
// NOTE:   0x1447236C0[22284], data +0x10) + "_EventComponent_OnServer" / "_EventComponent_Multicast"; TriggerEventWithInt is real (SendEvent<int32>).
// NOTE: Slot 199 0x145392290[22284] registers the four listeners; *_Data payloads are Lua values serialized by LuauBinding::SerializeValue.
#include "UEventComponent.h"
#include "UNetEventsManager.h"
#include "NetworkedObjectPrefab.h"
#include "Engine/World.h"
#include "Engine/NetDriver.h"
#include "GameFramework/Actor.h"
#include "ADiscEntity.h"
#include "LuauBinding.h"
#include "ULuauVM.h"
#include "EngineUtils.h"
#include "UPrefabComponent.h"
#include "ULoadedGameMode.h"
#include "AModuleSlot.h"
#include "Engine/PackageMapClient.h"
#include "Net/Iris/ReplicationSystem/ActorReplicationBridge.h"
#include "Net/Iris/ReplicationSystem/ReplicationSystemUtil.h"
#include "Iris/ReplicationSystem/ObjectReplicationBridge.h"
#include "Iris/ReplicationSystem/ReplicationSystem.h"
THIRD_PARTY_INCLUDES_START
#include "lua.h"
THIRD_PARTY_INCLUDES_END

// native thunk 0x145371610, impl 0x1453f8110
void UEventComponent::EventCompleteWithDiscArgument(ADiscEntity* Disc)
{
	UWorld* World = GetWorld();
	UNetEventsManager* NetEventsManager = World->GetSubsystem<UNetEventsManager>();
	UNetDriver* NetDriver = World->GetNetDriver();
	if (NetDriver != nullptr && NetDriver->IsUsingIrisReplication()) // NetDriver +0x841
	{
#if UE_WITH_IRIS
		// the disc's replicated handle (ReplicationBridge +0x4B0, 0x143eddfc0[22284]), masked to 60 bits, to "<idx>_EventComponent_Multicast"
		UActorReplicationBridge* Bridge = UE::Net::FReplicationSystemUtil::GetActorReplicationBridge(Disc);
		const uint64 Handle = Bridge != nullptr ? Bridge->GetReplicatedRefHandle(Disc).GetId() & 0x0FFFFFFFFFFFFFFFull : 0;
		NetEventsManager->SendEvent(GetPrefabNode(RootRef.Id)->GetData()->Idx.ToString(EGuidFormats::DigitsWithHyphens) + FString("_EventComponent_Multicast"), Handle); // 0x145384750[22284]
#endif
	}
	else if (NetDriver != nullptr && NetDriver->GuidCache.IsValid())
	{
		NetDriver->GuidCache->GetOrAssignNetGUID(Disc); // 0x143c0abe0 on NetDriver +0x190 (shipping sends nothing on this path)
	}
}

// native thunk 0x145371770 (inline)
FVector UEventComponent::GetLocalPosition()
{
	// ObjectPrefabComponent's ISelectableTransform (+0x230) slot 9: the prefab's position relative to its slot
	if (ObjectPrefabComponent == nullptr || ObjectPrefabComponent->actor == nullptr || ObjectPrefabComponent->actor->GetRootComponent() == nullptr)
	{
		return FVector::ZeroVector;
	}
	return ObjectPrefabComponent->actor->GetRootComponent()->GetRelativeLocation();
}

// native thunk 0x1453726a0
void UEventComponent::TriggerEventWithData(const FLuaRef& Ref)
{
	// impl 0x14541fbd0: the value is serialized (0x14460cd40[22284]) and sent to "<idx>_EventComponent_OnServer_Data"
	SendLuaData(Ref, TEXT("_EventComponent_OnServer_Data"));
}

// native thunk 0x1453727b0, impl 0x14541fde0
void UEventComponent::TriggerEventWithInt(int32 IntegerArg)
{
	AActor* Owner = GetOwner();
	if (Owner != nullptr && Owner->GetLocalRole() == ROLE_Authority)
	{
		UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
		const FString EventSuffix = FString("_EventComponent_OnServer"); // FString_Ansi
		// <prefab Idx> (GetData 0x1447236c0[22284], data +0x10) + suffix (operator+ 0x140fd30a0); SendEvent<int32> 0x145383720[22284].
		NetEventsManager->SendEvent(GetPrefabNode(RootRef.Id)->GetData()->Idx.ToString(EGuidFormats::DigitsWithHyphens) + EventSuffix, IntegerArg);
	}
}

// native thunk 0x145372840
void UEventComponent::TriggerMulticastEventWithData(const FLuaRef& Ref)
{
	// impl 0x14541ff10: as TriggerEventWithData, to "<idx>_EventComponent_Multicast_Data"
	SendLuaData(Ref, TEXT("_EventComponent_Multicast_Data"));
}

void UEventComponent::SendLuaData(const FLuaRef& Ref, const TCHAR* Suffix)
{
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	if (NetEventsManager == nullptr || Ref.L == nullptr || RootRef.Id.Store == nullptr)
	{
		return;
	}
	TArray<uint8> Data;
	Ref.Push();
	LuauBinding::SerializeValue(Ref.L, -1, Data); // 0x14460cd40[22284] into a memory writer
	lua_pop(Ref.L, 1);
	NetEventsManager->SendEvent(GetPrefabNode(RootRef.Id)->GetData()->Idx.ToString(EGuidFormats::DigitsWithHyphens) + FString(Suffix), Data); // 0x1453e4400[22284]
}

namespace
{
	// the payload becomes a Lua value in the world's VM (ULuauVM +0x458), referenced by an FLuaRef
	FLuaRef EventDataToLuaRef(UWorld* World, const TArray<uint8>& Data)
	{
		ULuauVM* VM = World != nullptr ? World->GetSubsystem<ULuauVM>() : nullptr;
		lua_State* L = VM != nullptr ? VM->GetLuaState() : nullptr;
		if (L == nullptr)
		{
			return FLuaRef();
		}
		LuauBinding::DeserializeValue(L, Data);
		FLuaRef Ref = FLuaRef::FromStack(L, -1);
		lua_pop(L, 1);
		return Ref;
	}
}

void UEventComponent::LuauSlot200_BindGameData()
{
	Super::LuauSlot200_BindGameData(); // 0x14477d6c0
	UNetEventsManager* NetEventsManager = GetWorld()->GetSubsystem<UNetEventsManager>();
	if (NetEventsManager == nullptr || RootRef.Id.Store == nullptr)
	{
		return;
	}
	const FString Prefix = GetPrefabNode(RootRef.Id)->GetData()->Idx.ToString(EGuidFormats::DigitsWithHyphens);
	NetEventsManager->AddServerListener<TArray<uint8>>(this, &UEventComponent::HandleServerData, Prefix + TEXT("_EventComponent_OnServer_Data")); // 0x1453e3070[22284]
	NetEventsManager->AddListener<TArray<uint8>>(this, &UEventComponent::HandleMulticastData, Prefix + TEXT("_EventComponent_Multicast_Data")); // 0x1453e2110[22284]
	NetEventsManager->AddServerListener<int32>(this, &UEventComponent::HandleServerEvent, Prefix + TEXT("_EventComponent_OnServer")); // 0x1454392b0
	NetEventsManager->AddListener<uint64>(this, &UEventComponent::HandleMulticast, Prefix + TEXT("_EventComponent_Multicast")); // 0x1453e1ec0[22284]
}

// slot 201, 0x1453efb60: the net event listeners bound by slot 200 are removed, then Super.
void UEventComponent::LuauSlot201_UnbindNetVars()
{
	GetWorld()->GetSubsystem<UNetEventsManager>()->RemoveObjectListeners(this); // +0xA0 / 0x14370bda0, 0x14473bc00, 0x1446f85d0
	Super::LuauSlot201_UnbindNetVars(); // 0x1447534f0
}

void UEventComponent::HandleServerData(TArray<uint8> Data)
{
	ServerEventData.Broadcast(EventDataToLuaRef(GetWorld(), Data)); // +0x460
}

void UEventComponent::HandleMulticastData(TArray<uint8> Data)
{
	On_MulticastEventData.Broadcast(EventDataToLuaRef(GetWorld(), Data)); // +0x470
}

void UEventComponent::HandleServerEvent(int32 IntegerArg)
{
	ServerEvent.Broadcast(IntegerArg); // +0x450
}

// the disc from its replicated handle (Iris) or net GUID, then EventCompleted (+0x480)
void UEventComponent::HandleMulticast(uint64 Handle)
{
	UNetDriver* NetDriver = GetWorld()->GetNetDriver();
	if (NetDriver == nullptr)
	{
		return;
	}
	UObject* Object = nullptr;
	if (NetDriver->IsUsingIrisReplication())
	{
#if UE_WITH_IRIS
		// shipping resolves the handle id through the bridge (0x143f02a70[22284] / 0x143eddf80[22284]); the id has no public constructor here, so the
		// world's discs are matched by their handle id
		for (TActorIterator<ADiscEntity> It(GetWorld()); It; ++It)
		{
			UActorReplicationBridge* Bridge = UE::Net::FReplicationSystemUtil::GetActorReplicationBridge(*It);
			if (Bridge != nullptr && (Bridge->GetReplicatedRefHandle(*It).GetId() & 0x0FFFFFFFFFFFFFFFull) == Handle)
			{
				Object = *It;
				break;
			}
		}
#endif
	}
	else if (NetDriver->GuidCache.IsValid())
	{
		Object = NetDriver->GuidCache->GetObjectFromNetGUID(FNetworkGUID((uint32)Handle), true); // 0x143c0b0d0
	}
	EventCompleted.Broadcast(Cast<ADiscEntity>(Object));
}

// slot 118, 0x1453ecb30: the base BeginPlay (0x144752a70); with an Iris net driver (+0x841) its replication system (+0x838) and that
// system's actor replication bridge (0x141e96520, cast checked) are cached (+0x4A8 / +0x4B0).
void UEventComponent::BeginPlay()
{
	Super::BeginPlay();
	UNetDriver* NetDriver = GetWorld()->GetNetDriver(); // world +0x38
	if (NetDriver != nullptr && NetDriver->IsUsingIrisReplication())
	{
#if UE_WITH_IRIS
		ReplicationSystem = NetDriver->GetReplicationSystem();
		ReplicationBridge = ReplicationSystem != nullptr ? Cast<UActorReplicationBridge>(ReplicationSystem->GetReplicationBridge()) : nullptr;
#endif
	}
}

// ctor 0x1453e3020 (shipping; ULuauBehavior() 0x144748860 first)
UEventComponent::UEventComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // byte +0x42 &= ~2
	ComponentName = FString("event"); // +0x360
}
