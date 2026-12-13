#include "UA2PawnNetInputComponent.h"
#include "Net/UnrealNetwork.h"

void UA2PawnNetInputComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UA2PawnNetInputComponent, LatestInput);
}

// native thunk 0x145329290
void UA2PawnNetInputComponent::Client_NewSendOtherPlayerInputs_Implementation(uint8 PlayerIndex, const FFastRollbackPlayerInputs& FastInputs)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453293a0
void UA2PawnNetInputComponent::Client_ReportMissedInputs_Implementation(uint32 CommandFrame, uint32 ServerFrame, uint64 MissedInputs, uint64 MissedInputsInBuffer)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453294f0
void UA2PawnNetInputComponent::Client_ReportRollbackAvgWorstRemainingTime_Implementation(double AvgWorstRemainingTime)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145329580
void UA2PawnNetInputComponent::Client_SendOtherPlayerInputs_Implementation(uint8 PlayerIndex, const FBallSimPlayerInputs& Inputs)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145329a80
void UA2PawnNetInputComponent::OnRep_LatestInput()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532a150
void UA2PawnNetInputComponent::Server_NewSubmitInputs_Implementation(const TArray<FRollbackPlayerInputs>& Inputs)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14532a860
void UA2PawnNetInputComponent::Server_SubmitInputs_Implementation(const TArray<FBallSimPlayerInputs>& Inputs)
{
	// TODO: reconstruct from IDA
}

