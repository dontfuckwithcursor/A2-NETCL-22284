// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Engine/Channel.h"
#include "NetVarsTypes.h"
#include "NetVarEndpoint.h"
#include "UNetVarDataChannel.generated.h"


// shipping size 0x90 (UChannel shipping size 0x68, so +0x68..+0x90 is native). vtable 0x1480215D8[22284]: overrides slot 0 (dtor 0x1446cba10),
// slot 91 ReceivedBunch 0x1446ec2c0, slot 94 Tick 0x1446f5ce0 (slot 95 is 0x140faaeb0, `return false`).
UCLASS(Blueprintable, BlueprintType, Transient)
class NETVARS_API UNetVarDataChannel : public UChannel
{
	GENERATED_BODY()

public:
	// InternalConstructor 0x144725e80: UChannel ctor 0x14349a0c0, PendingSends empty, IncomingData = new empty TArray (Malloc 0x10),
	// OnDataReceived unbound, ChName (+0x40) = FName("NetVarData").
	UNetVarDataChannel(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	// 0x1446cba10: unbinds OnDataReceived, deletes IncomingData, frees the PendingSends storage (the queued chunks themselves are not deleted).
	virtual ~UNetVarDataChannel() override;

	// 0x1446ec2c0: one received chunk: [bIsLastChunk byte][payload]. The payload is appended to IncomingData; on the last chunk the
	// assembled message is handed to OnDataReceived (no IsBound check) and a new buffer is started.
	virtual void ReceivedBunch( FInBunch& Bunch ) override;
	// 0x1446f5ce0: UChannel::Tick, then sends the queued chunks as reliable bunches while the connection is ready.
	virtual void Tick() override;
	/** vtable slot 95: the shared `xor al, al; ret` body 0x140faaeb0, so the channel never leaves the connection's tick list. */
	virtual bool CanStopTicking() const override { return false; }

	// (gm helper #1) 0x144678060[22284]: bound to FNetVarConnection::SendData (BindUObject 0x144c66940). Splits Data into 5000-byte chunks, each
	// prefixed with an "is last chunk" byte, queues them in PendingSends and deletes Data. Name inferred.
	void SendData(TArray<uint8>* Data);

	// Non-reflected native layout (gm helper #1; offsets asserted in UNetVarDataChannel.cpp).
	TArray<TArray<uint8>*> PendingSends;   // +0x68 chunks queued by SendData 0x144678060[22284], sent and dropped by Tick 0x1446f5ce0
	TArray<uint8>* IncomingData = nullptr; // +0x78 the message being reassembled by ReceivedBunch (heap TArray, Malloc 0x10)
	FNetVarDataDelegate OnDataReceived;    // +0x80 bound raw to FNetVarConnection::ReceiveData 0x144670150[22284] (0x14463ca90[22284])
};
