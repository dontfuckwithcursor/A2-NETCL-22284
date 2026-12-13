#include "AA2CTFBase.h"
#include "Net/UnrealNetwork.h"

void AA2CTFBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AA2CTFBase, Flag);
	DOREPLIFETIME(AA2CTFBase, Manager);
	DOREPLIFETIME(AA2CTFBase, TeamColor);
	DOREPLIFETIME(AA2CTFBase, TeamIndex);
}

// native thunk 0x145314a70
void AA2CTFBase::OnEnteredTeamBoundary(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145314f50
void AA2CTFBase::OnLeftTeamBoundary(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	// TODO: reconstruct from IDA
}

