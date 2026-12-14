#include "ACTFBall.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "AA2CTFBase.h"
#include "AA2CTFManager.h"
#include "AA2CTFInclusionVolume.h"
#include "AVRPawn.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"
#include "UA2PhysicsSync.h"
#include "UGrabbableComponent.h"
#include "UHUDIndicatorComponent.h"
#include "UPropMovementComponent.h"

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

	RefreshFlag(false); // impl 0x1454464b0
}

// native thunk 0x145358680
void ACTFBall::OnPawnJoinedTeam(int32 PawnTeamIndex, AVRPawn* Pawn)
{

	// impl 0x145449440
	RefreshFlag(false);
	if (Pawn->IsLocallyControlled()) // vtable +0x7D8, no null check
	{
		UpdateIndicatorVisibility();
	}
}

// native thunk 0x145358750
void ACTFBall::OnPawnLeftTeam(int32 PawnTeamIndex, AVRPawn* Pawn)
{

	// impl 0x145449480
	RefreshFlag(false);
	if (Pawn->IsLocallyControlled())
	{
		UpdateIndicatorVisibility();
	}
	if (GetLocalRole() == ROLE_Authority && Pawn == PlantPawn) // +0x6D0
	{
		PlantPawn = nullptr;
		MARK_PROPERTY_DIRTY_FROM_NAME(ACTFBall, PlantPawn, this); // rep index 24
	}
}

// native thunk 0x145358820
void ACTFBall::OnRep_CurrentStateUpdated(ECTFTeamState OldState)
{

	// impl 0x145449a70: the SetFlagState broadcasts for the replicated state
	OnStateChanged.Broadcast(CurrentState, OldState); // 0x145356e60
	if (OldState == ECTFTeamState::InGame_AtBase && CurrentState == ECTFTeamState::InGame_CarriedByEnemy)
	{
		OnFlagStolen.Broadcast();
	}
	else if (OldState == ECTFTeamState::InGame_CarriedByEnemy && CurrentState == ECTFTeamState::InGame_Dropped)
	{
		OnFlagDropped.Broadcast();
	}
	else if (OldState == ECTFTeamState::InGame_Dropped && CurrentState == ECTFTeamState::InGame_AtBase)
	{
		OnFlagReturnedToBase.Broadcast();
	}
	else if (CurrentState == ECTFTeamState::InGame_Scored)
	{
		OnFlagScored();
		if (GetLocalRole() == ROLE_Authority)
		{
			OnFlagScoredAuthority();
		}
		else
		{
			OnFlagScoredRemote();
		}
	}
	else if (CurrentState == ECTFTeamState::InGame_Returned)
	{
		OnFlagReturnStarted();
	}
	RefreshFlag(false);
	UpdateIndicatorVisibility();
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

// 0x14543b350 (caller AA2CTFManager::PostInitializeComponents)
void ACTFBall::InitForManager(AA2CTFManager* InManager, const FColor& InTeamColor, int32 InTeamIndex)
{
	CTFManager = InManager;  // +0x668
	TeamColor = InTeamColor; // +0x678
	TeamIndex = InTeamIndex; // +0x67C
	CTFManager->OnJoinedTeam.AddDynamic(this, &ACTFBall::OnPawnJoinedTeam); // +0x300, 0x1450b8c60
	CTFManager->OnLeftTeam.AddDynamic(this, &ACTFBall::OnPawnLeftTeam);     // +0x310
	CTFManager->OnBeginPreGameCountdown.AddUniqueDynamic(this, &ACTFBall::OnBeginMatchPreGameCountdown); // +0x2C0 (inline AddUnique)
	// FLinearColor(FColor): sRGB table 0x1495cbde0 for RGB, A / 255
	HUDIndicator->offscreenIndicatorColor = FLinearColor(InTeamColor); // 0x1454849b0, +0x120
	HUDIndicator->onscreenIndicatorColor = FLinearColor(InTeamColor);  // 0x1454849c0, +0x110
}

// 0x14545a3d0
void ACTFBall::SetFlagState(ECTFTeamState NewState)
{
	const ECTFTeamState OldState = CurrentState;
	if (NewState == OldState)
	{
		return;
	}
	CurrentState = NewState; // +0x660
	MARK_PROPERTY_DIRTY_FROM_NAME(ACTFBall, CurrentState, this); // rep index 22
	OnStateChanged.Broadcast(CurrentState, OldState); // 0x145356e60, +0x680
	if (OldState == ECTFTeamState::InGame_AtBase && CurrentState == ECTFTeamState::InGame_CarriedByEnemy)
	{
		OnFlagStolen.Broadcast(); // +0x6B0
	}
	else if (OldState == ECTFTeamState::InGame_CarriedByEnemy && CurrentState == ECTFTeamState::InGame_Dropped)
	{
		OnFlagDropped.Broadcast(); // +0x6A0
	}
	else if (OldState == ECTFTeamState::InGame_Dropped && CurrentState == ECTFTeamState::InGame_AtBase)
	{
		OnFlagReturnedToBase.Broadcast(); // +0x690
	}
	else if (CurrentState == ECTFTeamState::InGame_Scored)
	{
		OnFlagScored(); // 0x145356ec0
		if (GetLocalRole() == ROLE_Authority) // +0x160
		{
			OnFlagScoredAuthority(); // 0x145356f00
		}
		else
		{
			OnFlagScoredRemote(); // 0x145356f40
		}
	}
	else if (CurrentState == ECTFTeamState::InGame_Returned)
	{
		OnFlagReturnStarted(); // 0x145356e80
	}
	RefreshFlag(false);          // 0x14545c2f0
	UpdateIndicatorVisibility(); // 0x14545c770
}

// 0x1454553c0
void ACTFBall::ReleaseFlagPhysics()
{
	if (GetLocalRole() != ROLE_Authority)
	{
		return;
	}
	UA2PhysicsSync* Sync = physicsSync; // +0x598
	Sync->SetOwnershipData(nullptr, false, false, Sync->PhysicsSyncRepData.timestamp); // 0x145484cd0
	Sync->OnServerReclaimOwnership.Broadcast(); // +0x188, 0x14322ca20
	UnFreeze(true); // 0x145420330
	MovementComponent->Velocity = FVector::ZeroVector;        // +0x568 -> +0xC0 (0x1495cc2e0)
	MovementComponent->AngularVelocity = FVector::ZeroVector; // +0x4E8
	MovementComponent->bSimulationEnabled = false;            // +0x25C bit 2
}

// 0x14544d380 (caller AA2CTFManager::ResetToIdle)
void ACTFBall::ResetFlag()
{
	if (Base != nullptr) // +0x670
	{
		Base->Destroy(false); // 0x1434eda20
		Base = nullptr;
		MARK_PROPERTY_DIRTY_FROM_NAME(ACTFBall, Base, this); // rep index 23
	}
	ReleaseFlagPhysics(); // 0x1454553c0
	SetActorLocation(HomeLocation, false, nullptr, ETeleportType::None); // 0x14350cb10, +0x720
	SetActorRotation(HomeRotation, ETeleportType::None);                // 0x14350d9f0, +0x700
	PlantPawn = nullptr; // +0x6D0
	MARK_PROPERTY_DIRTY_FROM_NAME(ACTFBall, PlantPawn, this); // rep index 24
	if (CurrentState != ECTFTeamState::Unplanted)
	{
		SetFlagState(ECTFTeamState::Unplanted);
		MARK_PROPERTY_DIRTY_FROM_NAME(ACTFBall, CurrentState, this); // marked again after the call
	}
}

// 0x14544efc0 (callers AA2CTFManager::StartPostGame and two more)
void ACTFBall::ReturnFlagHome()
{
	if (Base == nullptr || CurrentState == ECTFTeamState::InGame_AtBase)
	{
		return;
	}
	ReleaseFlagPhysics();
	const FVector HomeLoc = Base->GetFlagHomeLocation(); // event caller 0x145313770
	const FRotator HomeRot = Base->GetActorRotation();   // inlined: RootComponent (+0x1B0) ? GetComponentRotation : ZeroRotator (0x1495cc3f8)
	SetActorLocation(HomeLoc, false, nullptr, ETeleportType::None);
	SetActorRotation(HomeRot, ETeleportType::None); // 0x14350da40
	SetFlagState(ECTFTeamState::InGame_AtBase);
}

// 0x14545c2f0
void ACTFBall::RefreshFlag(bool bForce)
{
	// GetWorld()->GetFirstPlayerController() (0x144027dc0, not null-checked) -> Pawn (+0x2E0), IsA AVRPawn
	AVRPawn* LocalPawn = Cast<AVRPawn>(GetWorld()->GetFirstPlayerController()->GetPawn());
	const int32 LocalTeam = CTFManager->GetLocalPlayerTeamIndex(); // 0x1454404e0
	const bool bLocalOnOtherTeam = LocalTeam != -1 && LocalTeam != TeamIndex;
	const bool bPlantPawnNotLocal = PlantPawn == nullptr || !PlantPawn->IsLocallyControlled(); // vtable +0x7D8
	const bool bLocalMayJoin = LocalTeam == TeamIndex || (LocalPawn != nullptr && CTFManager->CanJoinTeam(TeamIndex, LocalPawn)); // 0x1454392d0
	if (GrabInvulnTimerHandle.IsValid()) // +0x6D8
	{
		FTimerManager& TimerManager = GetWorldTimerManager(); // 0x1434fc030
		if (TimerManager.TimerExists(GrabInvulnTimerHandle)) // 0x143fada60
		{
			TimerManager.ClearTimer(GrabInvulnTimerHandle); // 0x143fb8fa0
		}
		GrabInvulnTimerHandle.Invalidate();
		bGrabInvulnActive = false; // +0x6E0
	}

	bool bDisableLocalGrab;
	switch (CurrentState)
	{
	case ECTFTeamState::Unplanted:
		bDisableLocalGrab = bLocalOnOtherTeam || !bLocalMayJoin;
		break;
	case ECTFTeamState::PreGame_Planted:
		if (CTFManager->GameState == ECTFGameState::PreGame) // manager +0x400
		{
			bDisableLocalGrab = true;
		}
		else if (PlantPawn != nullptr)
		{
			bDisableLocalGrab = bPlantPawnNotLocal;
		}
		else
		{
			bDisableLocalGrab = bLocalOnOtherTeam || !bLocalMayJoin;
		}
		break;
	case ECTFTeamState::InGame_AtBase:
		bDisableLocalGrab = !bLocalOnOtherTeam;
		break;
	case ECTFTeamState::InGame_CarriedByEnemy:
		if (LocalTeam == TeamIndex && !bForce)
		{
			bGrabInvulnActive = true;
			// lambda 0x14543f6f0: clears the flag and the handle, then RefreshFlag(true); rate = MatchConfig.FlagGrabInvulnOnPickup (+0x388)
			GetWorldTimerManager().SetTimer(GrabInvulnTimerHandle, FTimerDelegate::CreateWeakLambda(this, [this]()
			{
				bGrabInvulnActive = false;
				GrabInvulnTimerHandle.Invalidate();
				RefreshFlag(true);
			}), CTFManager->MatchConfig.FlagGrabInvulnOnPickup, false, -1.0f); // 0x143fb9430
		}
		bDisableLocalGrab = bGrabInvulnActive || LocalTeam == -1;
		break;
	case ECTFTeamState::InGame_Dropped:
		bDisableLocalGrab = bGrabInvulnActive || LocalTeam == -1;
		break;
	case ECTFTeamState::InGame_Returned:
	case ECTFTeamState::InGame_Scored:
	case ECTFTeamState::PostGame:
		bDisableLocalGrab = true;
		break;
	default:
		goto CarrierRegrab;
	}
	NewGrabbableComponent->SetLocalGrabbingDisabled(bDisableLocalGrab); // 0x1455830e0, +0x588

CarrierRegrab:
	// The carrying pawn (physics sync owner, +0x598 -> +0xD0) other than the local one gets its regrab grabbables follow the invuln flag.
	if (physicsSync != nullptr)
	{
		if (AVRPawn* Carrier = Cast<AVRPawn>(physicsSync->PhysicsSyncRepData.owningActor))
		{
			if (Carrier != AVRPawn::GetLocalInstanceWithWorld(GetWorld())) // 0x1455b2040
			{
				Carrier->SetRegrabLocalGrabbingDisabled(bGrabInvulnActive); // 0x1455ae850
			}
		}
	}
}

// 0x14545c770
void ACTFBall::UpdateIndicatorVisibility()
{
	const int32 LocalTeam = CTFManager->GetLocalPlayerTeamIndex();
	bool bShow = false;
	if (LocalTeam != -1)
	{
		if (LocalTeam == TeamIndex)
		{
			bShow = !(CurrentState >= ECTFTeamState::InGame_Returned && CurrentState <= ECTFTeamState::PostGame);
		}
		else
		{
			bShow = !(CurrentState == ECTFTeamState::PreGame_Planted || CurrentState == ECTFTeamState::InGame_AtBase)
				&& CurrentState < ECTFTeamState::InGame_Returned;
		}
	}
	if (bShow)
	{
		HUDIndicator->AddWidgetsToLocalPlayer(); // 0x14546ad40
	}
	else
	{
		HUDIndicator->RemoveWidgetsFromLocalPlayer(); // 0x145482e10
	}
}


// 0x145450aa0
void ACTFBall::SetInInclusionVolume(AA2CTFInclusionVolume* Volume, bool bInside)
{
	// TSoftObjectPtr built from Volume (null -> empty path), compared with the manager's FlagInclusionVolume (+0x3B0) by path
	if (CTFManager->FlagInclusionVolume == TSoftObjectPtr<AA2CTFInclusionVolume>(Volume))
	{
		bInInclusionVolume = bInside; // +0x769
	}
}

// 0x14544e050
void ACTFBall::OnOutOfVolumeTimerExpired()
{
	OutOfVolumeTimerHandle.Invalidate();
	if (CurrentState == ECTFTeamState::InGame_CarriedByEnemy || CurrentState == ECTFTeamState::InGame_Dropped)
	{
		SetFlagState(ECTFTeamState::InGame_Returned);
	}
	else if (CurrentState == ECTFTeamState::Unplanted)
	{
		ResetFlag(); // tail call 0x14544d380
	}
	else
	{
		UE_LOG(LogTemp, Log, TEXT("[CTF] Tried to reset flag from a timer, but it was in an invalid state (%i)"), (int32)CurrentState); // ACTFBall.cpp:566
	}
}

