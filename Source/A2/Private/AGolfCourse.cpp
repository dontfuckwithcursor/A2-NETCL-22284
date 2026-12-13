// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145323cd0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145431cf0): cited-game function CHANGED since CL 22284 (0x1453dbb20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454363f0): owned function CHANGED since CL 22284 (0x1453dd750); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14543ca40): cited-game function CHANGED since CL 22284 (0x1453e7990); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f0eb0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14544b8e0): cited-game function CHANGED since CL 22284 (0x1453f2910); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14544bbd0): cited-game function CHANGED since CL 22284 (0x1453f2c20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14544d170): cited-game function CHANGED since CL 22284 (0x1453f4160); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14544d1b0): cited-game function CHANGED since CL 22284 (0x1453f41d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f66a0); re-reconstruct from the 31419 binary
// NOTE: Done: ctor (0x14542d7c0), BeginPlay (0x1454363f0), all 7 UFUNCTIONs.
// NOTE: Findings: 0x14543ca40 = AGolfHole::DeactivateHole; 0x1453f0eb0[22284] = AGolfHole::OnPlayerCountChanged;
// NOTE: 0x14544d1b0 = AGolfTee::ResetBallToTee; AGolfHole::DecrementPlayerCount/IncrementPlayerCount are inlined in
// NOTE: ReceiveTeeActivated; ReceiveBallInCup (0x14544b8e0) has the same body as ActivateNextHole (0x145431cf0).
#include "AGolfCourse.h"
#include "AGolfHole.h"
#include "AGolfTee.h"
#include "AGolfCup.h"
#include "AVRPawn.h"
#include "Components/StaticMeshComponent.h"

AGolfCourse::AGolfCourse()
{
	PrimaryActorTick.bCanEverTick = false;
	CurrentHoleIndex = -1;
}
void AGolfCourse::BeginPlay()
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	Super::BeginPlay();
}
// native thunk 0x14537a050
// impl 0x145431cf0
void AGolfCourse::ActivateNextHole(int32 LastScore)
{
	if (GolfHoles.IsValidIndex(CurrentHoleIndex))
	{
		AGolfHole* Hole = GolfHoles[CurrentHoleIndex];
		Hole->CompletedScore = LastScore;
		Hole->DeactivateHole();
	}
	const int32 NextHoleIndex = CurrentHoleIndex + 1;
	if (NextHoleIndex >= 0)
	{
		if (NextHoleIndex < GolfHoles.Num())
		{
			GolfHoles[NextHoleIndex]->StartingTee->ResetBallToTee();
		}
		else if (GolfHoles.IsValidIndex(CurrentHoleIndex))
		{
			GolfHoles[CurrentHoleIndex]->DecrementPlayerCount();
			CurrentHoleIndex = -1;
			ClientMode = GOLF_Inactive;
		}
	}
}

// native thunk 0x14537b3c0
// impl 0x14544b8e0 (same body as ActivateNextHole)
void AGolfCourse::ReceiveBallInCup(AGolfCup* Cup, int32 Score)
{
	ActivateNextHole(Score);
}

// native thunk 0x14537b490
// impl 0x14544bbc0
void AGolfCourse::ReceiveHeartBallDestroyed(AVRPawn* OwningPawn)
{
	ClientMode = GOLF_Inactive;
}

// native thunk 0x14537b520
// impl 0x14544bbd0
void AGolfCourse::ReceiveTeeActivated(AGolfTee* Tee)
{
	ClientMode = GOLF_Playing;
	for (AGolfHole* Hole : GolfHoles)
	{
		if (Hole->StartingTee)
		{
			Hole->StartingTee->SetActorHiddenInGame(false);
		}
	}

	int32 NewHoleIndex = CurrentHoleIndex + 1;
	for (int32 Index = 0; Index < GolfHoles.Num(); ++Index)
	{
		if (GolfHoles[Index]->StartingTee && GolfHoles[Index]->StartingTee == Tee)
		{
			NewHoleIndex = Index;
			break;
		}
	}

	if (CurrentHoleIndex != NewHoleIndex && GolfHoles.IsValidIndex(CurrentHoleIndex))
	{
		GolfHoles[CurrentHoleIndex]->DeactivateHole();
		for (AGolfCup* Cup : GolfHoles[CurrentHoleIndex]->EndingCups)
		{
			Cup->OutlineMesh->SetHiddenInGame(true, true);
		}
		GolfHoles[CurrentHoleIndex]->DecrementPlayerCount();
	}

	if (!GolfHoles.IsValidIndex(NewHoleIndex))
	{
		CurrentHoleIndex = -1;
		return;
	}
	AGolfHole* NewHole = GolfHoles[NewHoleIndex];
	if (NewHole->StartingTee)
	{
		if (CurrentHoleIndex != NewHoleIndex)
		{
			NewHole->IncrementPlayerCount();
		}
		for (AGolfCup* Cup : NewHole->EndingCups)
		{
			Cup->OutlineMesh->SetHiddenInGame(false, true);
		}
	}
	CurrentHoleIndex = NewHoleIndex;
}

// native thunk 0x14537b5b0
// impl 0x14544d170
void AGolfCourse::ResetBallToTee(int32 HoleIndex)
{
	if (GolfHoles.IsValidIndex(HoleIndex))
	{
		GolfHoles[HoleIndex]->StartingTee->ResetBallToTee();
		GolfHoles[HoleIndex]->SetCupOutlineVisibility(true);
	}
}

// native thunk 0x14531db40
// impl 0x1453f66a0[22284]
void AGolfCourse::ShowAllCups()
{
	for (AGolfHole* Hole : GolfHoles)
	{
		for (AGolfCup* Cup : Hole->EndingCups)
		{
			Cup->NormalVisual->SetHiddenInGame(false, true);
			Cup->HiddenVisual->SetHiddenInGame(true, true);
		}
	}
}

// native thunk 0x14537bc10
// impl 0x145453020
void AGolfCourse::ShowAllTees()
{
	for (AGolfHole* Hole : GolfHoles)
	{
		if (Hole->StartingTee)
		{
			Hole->StartingTee->SetActorHiddenInGame(false);
		}
	}
}



#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
void AGolfCourse::BeginPlay()
{
	Super::BeginPlay();
	for (AGolfHole* Hole : GolfHoles)
	{
		if (!Hole->StartingTee)
		{
			continue;
		}
		TeeToHole.Add(Hole->StartingTee, Hole);
		Hole->StartingTee->OnTeeActivated.AddDynamic(this, &AGolfCourse::ReceiveTeeActivated);
		for (AGolfCup* Cup : Hole->EndingCups)
		{
			Cup->OutlineMesh->SetHiddenInGame(true, true);
		}
		for (AGolfCup* Cup : Hole->EndingCups)
		{
			Cup->OnBallInCup.AddDynamic(this, &AGolfCourse::ReceiveBallInCup);
		}
	}
}
#endif // CL 22284 reference (stubbed)
