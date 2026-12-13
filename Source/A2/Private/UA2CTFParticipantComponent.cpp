#include "UA2CTFParticipantComponent.h"
#include "Net/UnrealNetwork.h"

void UA2CTFParticipantComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UA2CTFParticipantComponent, CTFGame);
}

// native thunk 0x145314780
bool UA2CTFParticipantComponent::IsCarryingEnemyFlag() const
{
	// TODO: reconstruct from IDA
	return bool();
}

// native thunk 0x1453147b0
bool UA2CTFParticipantComponent::IsOnATeam() const
{
	return CTFGame != nullptr; // +0xB0 (read inline by the thunk)
}

// native thunk 0x1453153b0
void UA2CTFParticipantComponent::Server_JoinCTFTeam_Implementation(int32 TeamIndex, AA2CTFManager* Game)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14351aa20
void UA2CTFParticipantComponent::Server_LeaveCTFTeam_Implementation()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145315480
void UA2CTFParticipantComponent::Server_PlantFlag_Implementation(ACTFBall* Flag, const FVector& Location, const FVector& Normal)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453155d0
void UA2CTFParticipantComponent::Server_PlantFlagInSocket_Implementation(ACTFBall* Flag, const AA2CTFBaseSocket* Socket)
{
	// TODO: reconstruct from IDA
}

