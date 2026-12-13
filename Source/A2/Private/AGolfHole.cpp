// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145379d70): owned function CHANGED since CL 22284 (0x1453262b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145327140); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145327210); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145327ac0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145327d10); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14542dad0): owned function CHANGED since CL 22284 (0x1453d6ac0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14543b240): cited-game function CHANGED since CL 22284 (0x1453e37f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14543ca40): cited-game function CHANGED since CL 22284 (0x1453e7990); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14543ca80): cited-game function CHANGED since CL 22284 (0x1453e7a10); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145441dd0): cited-game function CHANGED since CL 22284 (0x1453ed3a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f0eb0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f1490); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453f1f90); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14544d1b0): cited-game function CHANGED since CL 22284 (0x1453f41d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f4ca0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: ctor (0x14542dad0), PostInitializeComponents (slot 164, 0x1453f1f90[22284]), all 12 UFUNCTIONs.
// NOTE: DeactivateHole (0x14543ca40) and ResetBallToTee (0x14544d1b0) inline AGolfTee::DeactivateBall / AGolfTee::ResetBallToTee
// NOTE: on StartingTee; written here as calls. SetEnableCupHUDIndicator is empty in shipping.
// NOTE: Increment/DecrementPlayerCount on clients only do Cast<AVRPawn>(GEngine->GetFirstLocalPlayerController(World)->GetPawn())
// NOTE: and discard it (the shipping code tail-calls AVRPawn::StaticClass); whatever used the pawn was compiled out.
// NOTE: uncertain: the sparse-delegate binds (0x1453e7240, 0x141366c00) could be AddDynamic or AddUniqueDynamic.
#include "AGolfHole.h"
#include "AGolfCup.h"
#include "AGolfTee.h"
#include "AVRPawn.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"

// ctor 0x14542dad0
AGolfHole::AGolfHole(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;
	CompletedScore = -1;
	ParScore = 3;
	PlayerCount = 0;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	StartPlayingTrigger = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Starter Playing Trigger"));
	StartPlayingTrigger->SetupAttachment(RootComponent);
	StartPlayingTrigger->SetCollisionProfileName(FName(TEXT("OverlapOnlyPawn")), true);
}
// slot 164, 0x1453f1f90[22284]
void AGolfHole::PostInitializeComponents()
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	Super::PostInitializeComponents();
}
// native thunk 0x14537a1b0, impl 0x14543b240
void AGolfHole::CompletedHole(int32 NewScore)
{
	CompletedScore = NewScore;
	DeactivateHole();
}

// native thunk 0x14537a260, impl 0x14543ca40
void AGolfHole::DeactivateHole()
{
	StartingTee->DeactivateBall();
	for (AGolfCup* Cup : EndingCups)
	{
		Cup->OutlineMesh->SetHiddenInGame(true, true);
	}
}

// native thunk 0x14537a280, impl 0x14543ca80
void AGolfHole::DecrementPlayerCount()
{
	if (GetLocalRole() == ROLE_Authority)
	{
		if (PlayerCount > 0)
		{
			--PlayerCount;
		}
		OnPlayerCountChanged();
	}
	else if (APlayerController* PC = GEngine->GetFirstLocalPlayerController(GetWorld()))
	{
		if (PC->GetPawn())
		{
			Cast<AVRPawn>(PC->GetPawn()); // result unused in shipping
		}
	}
}

// native thunk 0x14537a4f0, impl 0x145441dd0
void AGolfHole::IncrementPlayerCount()
{
	if (GetLocalRole() == ROLE_Authority)
	{
		++PlayerCount;
		OnPlayerCountChanged();
	}
	else if (APlayerController* PC = GEngine->GetFirstLocalPlayerController(GetWorld()))
	{
		if (PC->GetPawn())
		{
			Cast<AVRPawn>(PC->GetPawn()); // result unused in shipping
		}
	}
}

// native thunk 0x14537ab00, impl 0x145449420 (inlined DecrementPlayerCount authority path)
void AGolfHole::OnPawnEndPlay(AActor* Actor, EEndPlayReason::Type EndPlayReason)
{
	if (GetLocalRole() == ROLE_Authority)
	{
		if (PlayerCount > 0)
		{
			--PlayerCount;
		}
		OnPlayerCountChanged();
	}
}

// native thunk 0x14531db40
// native thunk 0x145327140[22284], impl 0x1453f0eb0[22284]
void AGolfHole::OnPlayerCountChanged()
{
	const bool bHasPlayers = PlayerCount > 0;
	for (AGolfCup* Cup : EndingCups)
	{
		if (bHasPlayers)
		{
			Cup->NormalVisual->SetHiddenInGame(false, true);
			Cup->HiddenVisual->SetHiddenInGame(bHasPlayers, true);
		}
	}
}

// native thunk 0x14537b640 (calls 0x14544d1b0 = AGolfTee::ResetBallToTee body on StartingTee)
void AGolfHole::ResetBallToTee()
{
	StartingTee->ResetBallToTee();
}

// native thunk 0x145357e20
// native thunk 0x145327ac0[22284], impl 0x1453f4ca0[22284]
void AGolfHole::SetCupOutlineVisibility(bool Show)
{
	for (AGolfCup* Cup : EndingCups)
	{
		Cup->OutlineMesh->SetHiddenInGame(!Show, true);
	}
}

// native thunk 0x145357e20
// native thunk 0x145327d10[22284] (empty body in shipping)
void AGolfHole::SetEnableCupHUDIndicator(bool Enable)
{
}

// native thunk 0x14537bc30, impl 0x145454c10
void AGolfHole::StartListenToEndPlay(AVRPawn* Pawn)
{
	Pawn->OnEndPlay.AddDynamic(this, &AGolfHole::OnPawnEndPlay);
}

// native thunk 0x14537bcc0, impl 0x145455480
void AGolfHole::StopListenToEndPlay(AVRPawn* Pawn)
{
	Pawn->OnEndPlay.RemoveDynamic(this, &AGolfHole::OnPawnEndPlay);
}



#if 0 // CL 31419: the CL 22284 reconstruction below has no 31419 counterpart under the same name
       // (UFUNCTION/type renamed or removed). Kept as reference for the 31419 equivalent; not compiled.
// native thunk 0x145327210[22284], impl 0x1453f1490[22284]
void AGolfHole::OnStartPlayingTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (Cast<AVRPawn>(OtherActor) && StartingTee)
	{
		StartingTee->ResetBallToTee();
	}
}
#endif // CL 22284 reference


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// slot 164, 0x1453f1f90[22284]
void AGolfHole::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	if (StartPlayingTrigger)
	{
		StartPlayingTrigger->OnComponentBeginOverlap.AddDynamic(this, &AGolfHole::OnStartPlayingTriggerBeginOverlap);
	}
}
#endif // CL 22284 reference (stubbed)
