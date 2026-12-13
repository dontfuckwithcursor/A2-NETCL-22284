// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 9 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=offsets).
// NOTE: Done: OnVolumeBeginOverlap / OnVolumeEndOverlap (both UFUNCTIONs).
// NOTE: The enter/leave helpers are UA2HeartCoreComponent::EnterExclusionVolume (0x145570f60) / LeaveExclusionVolume (0x145568e90).
// NOTE: Findings: IsLocalPlayerPawn (0x145443080) is a file-static copy of the AVRPawn.cpp helper.
#include "AHeartBallExclusionVolume.h"
#include "Components/BoxComponent.h"
#include "AVRPawn.h"
#include "ADiscEntity.h"
#include "UA2HeartCoreComponent.h"
#include "UBallSpawnerComponent.h"

// shipping 0x145443080 (shared helper; same body as the AVRPawn.cpp file-static)
static bool IsLocalPlayerPawn(const APawn* Pawn)
{
	if (Pawn == nullptr)
	{
		return false;
	}
	if (Pawn->GetNetMode() == NM_Standalone)
	{
		return true;
	}
	if (Pawn->GetNetMode() == NM_Client && Pawn->GetLocalRole() == ROLE_AutonomousProxy)
	{
		return true;
	}
	return Pawn->IsLocallyControlled();
}

// native thunk 0x14537fd20
void AHeartBallExclusionVolume::OnVolumeBeginOverlap(AActor* ThisActor, AActor* OtherActor)
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (IsLocalPlayerPawn(Pawn) && Pawn->HeartCoreComponent)
	{
		Pawn->HeartCoreComponent->EnterExclusionVolume(); // 0x145570f60
		return;
	}

	if (OtherActor && OtherActor->ActorHasTag(FName(TEXT("HeartBall"))))
	{
		if (ADiscEntity* Ball = Cast<ADiscEntity>(OtherActor))
		{
			if (Ball->Spawner)
			{
				Ball->Spawner->ResetHeartBall_Server();
			}
			else
			{
				Ball->Destroy();
			}
		}
	}
}

// native thunk 0x14537fdf0
void AHeartBallExclusionVolume::OnVolumeEndOverlap(AActor* ThisActor, AActor* OtherActor)
{
	AVRPawn* Pawn = Cast<AVRPawn>(OtherActor);
	if (IsLocalPlayerPawn(Pawn) && Pawn->HeartCoreComponent)
	{
		Pawn->HeartCoreComponent->LeaveExclusionVolume(); // 0x145568e90
	}
}

// 0x14542ddc0
AHeartBallExclusionVolume::AHeartBallExclusionVolume()
{
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= ~6
	PrimaryActorTick.bStartWithTickEnabled = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	defaultVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("Default Volume")); // +0x298
	defaultVolume->SetupAttachment(RootComponent);
}

// slot 114, 0x1454365a0: Super, then the actor overlap events are bound (OnActorBeginOverlap / OnActorEndOverlap).
void AHeartBallExclusionVolume::BeginPlay()
{
	Super::BeginPlay();
	OnActorBeginOverlap.AddDynamic(this, &AHeartBallExclusionVolume::OnVolumeBeginOverlap);
	OnActorEndOverlap.AddDynamic(this, &AHeartBallExclusionVolume::OnVolumeEndOverlap);
}
