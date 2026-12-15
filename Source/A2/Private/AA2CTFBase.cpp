#include "AA2CTFBase.h"
#include "Net/UnrealNetwork.h"
#include "AA2CTFManager.h"
#include "ACTFBall.h"
#include "AVRPawn.h"
#include "Components/SphereComponent.h"
#include "UA2CTFParticipantComponent.h"
#include "UA2PlayerTeamComponent.h"
#include "UBasicBoostComponent.h"

// ctor 0x145429a30
AA2CTFBase::AA2CTFBase()
{
	bReplicates = true;                 // +0x67 |= 8
	TeamColor = FColor(0, 0, 0, 255);   // +0x2C8 = 0xFF000000 (0x147408cf0)
	TeamIndex = -1;                     // +0x2CC
	TeamBoundary = CreateDefaultSubobject<USphereComponent>(TEXT("Team Boundary")); // +0x2A0
	SetRootComponent(TeamBoundary);     // 0x143510cc0
	TeamBoundary->SetGenerateOverlapEvents(true);                 // 0x143796f90
	TeamBoundary->SetMobility(EComponentMobility::Stationary);    // vtable +0x5A8, edx = 1
	TeamBoundary->OnComponentBeginOverlap.AddDynamic(this, &AA2CTFBase::OnEnteredTeamBoundary); // sparse +0x4F1, 0x1453e7240
	TeamBoundary->OnComponentEndOverlap.AddDynamic(this, &AA2CTFBase::OnLeftTeamBoundary);       // sparse +0x4F2, 0x1453e72e0
}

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

