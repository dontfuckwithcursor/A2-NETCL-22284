// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Containers/Queue.h"
#include "NetVarsTypes.h"
#include "UNetEventsBridge.generated.h"

class UNetEventsManager;

// Non-reflected element of UNetEventsBridge's outgoing packet queue (0x28 bytes, queue node 0x30).
// Name is ours; layout from 0x1446f63b0 / queue node destructor 0x1446c6620.
struct FNetEventFracturedPacket
{
	TArray<uint8> Data;          // +0x00
	FString EventID;             // +0x10
	bool bIsLastPacket = false;  // +0x20
};

// shipping size 0xE0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class NETVARS_API UNetEventsBridge : public UActorComponent
{
	GENERATED_BODY()

public:
	UNetEventsBridge();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY()
	TObjectPtr<UNetEventsManager> myManager; // 0x00A8

	// shipping +0xB0. Gates InvokeEventOnClient(_Param). Cleared in the ctor; the writer that sets it is not identified yet.
	bool bClientEventsEnabled = false;

	// shipping +0xC0 (Head) / +0xC8 (Tail): TQueue (Spsc) of outgoing packets, filled by TriggerEventOnServer_Param_API.
	TQueue<FNetEventFracturedPacket> FracturedPacketQueue;

	// shipping +0xD0: server-side reassembly buffer for TriggerEventOnServer_Param_Fractured.
	TArray<uint8> FracturedReceiveBuffer;

	UFUNCTION(Client, Reliable)
	void InvokeEventOnClient(const FString& eventID); // thunk 0x1446fba00
	UFUNCTION(Client, Reliable)
	void InvokeEventOnClient_Param(const FString& eventID, const TArray<uint8>& Data); // thunk 0x1446fbaa0
	UFUNCTION(Client, Reliable)
	void RecieveServerPromise(const FString& eventID, const TArray<uint8>& Data); // thunk 0x1446fc290
	UFUNCTION(Server, Reliable)
	void TriggerEventOnServer(const FString& eventID); // thunk 0x1446fcc50
	UFUNCTION(Server, Reliable)
	void TriggerEventOnServer_Param(const FString& eventID, const TArray<uint8>& Data); // thunk 0x1446fccf0
	UFUNCTION()
	void TriggerEventOnServer_Param_API(const FString& eventID, const TArray<uint8>& Data); // thunk 0x1446fcdf0
	UFUNCTION(Server, Reliable)
	void TriggerEventOnServer_Param_Fractured(const FString& eventID, const TArray<uint8>& Data, bool IsLastPacket); // thunk 0x1446fcef0
	UFUNCTION(Server, Reliable)
	void TriggerServerEventOnServer_Param(const FString& eventID, const TArray<uint8>& Data); // thunk 0x1446fd030
	UFUNCTION(Server, Reliable)
	void TriggerServerPromise(UNetEventsBridge* FromBridge, const FString& eventID, const TArray<uint8>& Data); // thunk 0x1446fd130

private:
	// 0x1446d0c00: drains FracturedPacketQueue (sends each packet through the TriggerEventOnServer_Param_Fractured RPC).
	void SendQueuedFracturedPackets();
};
