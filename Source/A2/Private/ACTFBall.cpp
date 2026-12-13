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

// 0x14544f380
void ACTFBall::OnBallGrabbedServer(AVRPawn* Pawn)
{
	// TODO(ida31419 0x14544f380): not reconstructed yet. Switches on CurrentState (+0x660) with CTFManager (+0x668): state 0 sets
	// PlantPawn (+0x6D0, rep index 24); state 1 plants/returns via 0x14543cb30 / 0x14545a3d0; states 2-4 use AA2CTFManager::IsOnTeam
	// and 0x145443180 to pick the next state (3 or 5).
}

// 0x14544f5c0
void ACTFBall::OnBallReleasedServer(AVRPawn* Pawn)
{
	// TODO(ida31419 0x14544f5c0): not reconstructed yet.
}
