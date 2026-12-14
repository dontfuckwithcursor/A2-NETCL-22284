#include "AA2CTFBase.h"
#include "Net/UnrealNetwork.h"
#include "AA2CTFManager.h"
#include "ACTFBall.h"
#include "AVRPawn.h"
#include "Components/SphereComponent.h"
#include "UA2CTFParticipantComponent.h"
#include "UA2PlayerTeamComponent.h"
#include "UBasicBoostComponent.h"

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

	// impl 0x1454480e0
	if (Flag == nullptr || Manager == nullptr) // +0x2A8, +0x2B0
	{
		UE_LOG(LogTemp, Warning, TEXT("Ignoring begin overlap call because the base actor isn't set up yet")); // A2CTFBase.cpp:112
		return;
	}
	const ECTFGameState GameState = Manager->GameState; // +0x400, read once up front
	if (ACTFBall* Ball = Cast<ACTFBall>(OtherActor); Ball != nullptr && GetLocalRole() == ROLE_Authority)
	{
		if (Ball->sphereComponent == OtherComp) // ADiscEntity +0x570
		{
			ContainedFlags.AddUnique(Ball); // +0x2B8
			if (GameState == ECTFGameState::InGame)
			{
				Manager->CheckForScore(Ball, this); // 0x14543aad0
			}
		}
		return;
	}
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (Pawn == nullptr || GameState != ECTFGameState::InGame || Pawn->rootCollision != OtherComp) // 0x1455b35e0 = pawn +0x1958
	{
		return;
	}
	UA2CTFParticipantComponent* Participant = Pawn->CTFParticipant; // +0x1AA0 (read before the local check)
	UA2PlayerTeamComponent* Team = Pawn->TeamComponent;             // +0x1A28
	if (!Pawn->IsLocallyControlled() || Manager != Participant->CTFGame) // participant +0xB0
	{
		return;
	}
	if ((int32)Team->GetPawnTeamIndex() != TeamIndex) // 0x1453c74d0 (int8, sign-extended), +0x2CC
	{
		return;
	}
	// Own base: refill boost up to MatchConfig.BoostRefillOnBaseEnterAmount (+0x37C).
	Pawn->BoostComponent->bBoostEconomyEnabled = true; // +0x1948 -> +0xC8
	const float Refill = Manager->MatchConfig.BoostRefillOnBaseEnterAmount;
	if (Pawn->BoostComponent->GetCurrentEnergy() < Refill) // 0x14556ca00
	{
		Pawn->BoostComponent->SetEnergy(Refill, false); // 0x145581120
	}
}

// native thunk 0x145314f50
void AA2CTFBase::OnLeftTeamBoundary(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{

	// impl 0x145448e40
	if (GetLocalRole() != ROLE_Authority || Flag == nullptr || Manager == nullptr)
	{
		return;
	}
	ACTFBall* Ball = Cast<ACTFBall>(OtherActor);
	if (Ball == nullptr)
	{
		return;
	}
	if (Ball->sphereComponent == OtherComp)
	{
		ContainedFlags.Remove(Ball); // inline RemoveAll (0x147269fd9 memmove), Num stored back
	}
}

