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

// CL 31419 0x1454f9a80
void UA2PawnNetInputComponent::Init(AVRPawn* InPawn)
{
	Pawn = InPawn; // +0x2C0
	InputFrameBuffer.Reserve(100); // +0xE8 (shipping grows only when Max < 100)
}

// CL 31419 0x1454fc040
void UA2PawnNetInputComponent::TickInput(float DeltaSeconds)
{
	// TODO(ida31419 stub): reads CL 31419 ABallSimManager members (+0x2F0 command frame, +0x2F8 accumulator, +0x3D2, +0x440) that the
	// header does not model yet; helpers 0x1454f5650 (EnsureManagers), 0x1454f57e0, 0x1454eaa60, 0x14550adf0, 0x1454fcf60 are decoded
	// in A2_31419/work/dec/ni1.c. Ball-sim input submission only; local movement runs through AVRPawn::TickLocalRollback.
	// CODE_DEVIATIONS D-31419-STUBS.
}
