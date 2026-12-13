#include "ACTFBall.h"
#include "Net/UnrealNetwork.h"

void ACTFBall::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ACTFBall, CurrentState);
	DOREPLIFETIME(ACTFBall, Base);
	DOREPLIFETIME(ACTFBall, PlantPawn);
}

// native thunk 0x1453574f0
void ACTFBall::EndScoreSequence()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145357ac0
void ACTFBall::HandleCollisionCTF(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, const FVector& NormalImpulse, const FHitResult& Hit)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145358180
void ACTFBall::OnBallGrabbedClient(UGrabComponent* GrabComponent)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145358210
void ACTFBall::OnBallReleasedClient(UGrabComponent* GrabComponent)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453582a0
void ACTFBall::OnBeginMatchPreGameCountdown()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145358680
void ACTFBall::OnPawnJoinedTeam(int32 PawnTeamIndex, AVRPawn* Pawn)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145358750
void ACTFBall::OnPawnLeftTeam(int32 PawnTeamIndex, AVRPawn* Pawn)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145358820
void ACTFBall::OnRep_CurrentStateUpdated(ECTFTeamState OldState)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145358a50
void ACTFBall::ReturnFlagToBase()
{
	// TODO: reconstruct from IDA
}

