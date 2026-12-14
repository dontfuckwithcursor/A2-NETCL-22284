#include "UA2CTFParticipantComponent.h"
#include "AA2CTFBase.h"
#include "ACTFBall.h"
#include "AVRPawn.h"
#include "UA2PlayerTeamComponent.h"
#include "UGrabComponent.h"
#include "UGrabbableComponent.h"
#include "Net/UnrealNetwork.h"

void UA2CTFParticipantComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UA2CTFParticipantComponent, CTFGame);
}

// native thunk 0x145314780
bool UA2CTFParticipantComponent::IsCarryingEnemyFlag() const
{

	// impl 0x14547cbe0: a flag held in either hand (left first) whose base belongs to another team
	if (CTFGame == nullptr) // +0xB0
	{
		return false;
	}
	ACTFBall* Flag = nullptr;
	UGrabComponent* Left = Pawn->LeftGrabber;   // pawn +0x19E8
	UGrabComponent* Right = Pawn->RightGrabber; // +0x19F0
	if (Left->currentGrabbable != nullptr) // +0xC0
	{
		Flag = Cast<ACTFBall>(Left->currentGrabbable->GetOwner()); // 0x1437c5460
	}
	if (Flag == nullptr)
	{
		if (Right->currentGrabbable == nullptr)
		{
			return false;
		}
		Flag = Cast<ACTFBall>(Right->currentGrabbable->GetOwner());
		if (Flag == nullptr)
		{
			return false;
		}
	}
	const int8 PawnTeam = Pawn->TeamComponent->GetPawnTeamIndex(); // +0x1A28, 0x1453c74d0
	if (Flag->Base == nullptr) // +0x670
	{
		return false;
	}
	return Flag->Base->TeamIndex != (int32)PawnTeam; // +0x2CC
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

