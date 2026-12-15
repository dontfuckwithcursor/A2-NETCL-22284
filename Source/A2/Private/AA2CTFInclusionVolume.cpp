#include "AA2CTFInclusionVolume.h"
#include "AA2CTFManager.h"
#include "ACTFBall.h"
#include "AVRPawn.h"
#include "TimerManager.h"
#include "UA2CTFParticipantComponent.h"
#include "Components/BoxComponent.h"

// ctor 0x145429cf0
AA2CTFInclusionVolume::AA2CTFInclusionVolume()
{
	bReplicates = false;                                // +0x67 &= 0xF7
	bGenerateOverlapEventsDuringLevelStreaming = true;  // +0x66 |= 0x40
	PrimaryActorTick.bCanEverTick = false;              // +0x3A &= 0xFD
	Volume = CreateDefaultSubobject<UBoxComponent>(TEXT("Volume")); // +0x2A0 (not made the root in shipping)
	Volume->OnComponentBeginOverlap.AddDynamic(this, &AA2CTFInclusionVolume::OnEnteredVolume); // sparse +0x4F1, 0x1453e7240
	Volume->OnComponentEndOverlap.AddDynamic(this, &AA2CTFInclusionVolume::OnLeftVolume);       // sparse +0x4F2, 0x1453e72e0
}

// native thunk 0x145314cd0
void AA2CTFInclusionVolume::OnEnteredVolume(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{

	// impl 0x1454483a0
	if (ACTFBall* Ball = Cast<ACTFBall>(OtherActor))
	{
		Ball->SetInInclusionVolume(this, true); // 0x145450aa0
		if (Ball->GetLocalRole() == ROLE_Authority)
		{
			FTimerManager& TimerManager = Ball->GetWorldTimerManager(); // 0x1434fc030
			if (TimerManager.TimerExists(Ball->OutOfVolumeTimerHandle)) // 0x143fada60, ball +0x760
			{
				TimerManager.ClearTimer(Ball->OutOfVolumeTimerHandle); // 0x143fb8fa0
			}
			Ball->OutOfVolumeTimerHandle.Invalidate();
		}
		return;
	}
	if (AVRPawn* Pawn = Cast<AVRPawn>(OtherActor))
	{
		if (Pawn->IsLocallyControlled() && Game != nullptr) // +0x2A8
		{
			Game->RefreshAllFlags(); // 0x14545c710
		}
	}
}

// native thunk 0x1453150b0
void AA2CTFInclusionVolume::OnLeftVolume(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{

	// impl 0x145449040
	if (ACTFBall* Ball = Cast<ACTFBall>(OtherActor))
	{
		Ball->SetInInclusionVolume(this, false);
		if (Ball->GetLocalRole() == ROLE_Authority)
		{
			// lambda 0x14544e050 bound weakly to the flag; rate 3.0 (0x1474130d0), not looping
			Ball->GetWorldTimerManager().SetTimer(Ball->OutOfVolumeTimerHandle,
				FTimerDelegate::CreateWeakLambda(Ball, [Ball]() { Ball->OnOutOfVolumeTimerExpired(); }), 3.0f, false, -1.0f); // 0x143fb9430
		}
		return;
	}
	if (GetLocalRole() != ROLE_Authority)
	{
		return;
	}
	if (AVRPawn* Pawn = Cast<AVRPawn>(OtherActor))
	{
		// pawns leaving the volume quit the game when MatchConfig.bLeaveGameWhenExitInclusionVolume (+0x394) is set
		AA2CTFManager* CTFGame = Pawn->CTFParticipant->CTFGame; // +0x1AA0 -> +0xB0 (participant not null-checked)
		if (CTFGame != nullptr && CTFGame->MatchConfig.bLeaveGameWhenExitInclusionVolume)
		{
			Pawn->CTFParticipant->Server_LeaveCTFTeam(); // 0x145313830
		}
	}
}

