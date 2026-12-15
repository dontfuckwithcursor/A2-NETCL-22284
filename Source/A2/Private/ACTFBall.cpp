#include "ACTFBall.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "AA2CTFBase.h"
#include "AA2CTFManager.h"
#include "AA2CTFInclusionVolume.h"
#include "AVRPawn.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "Components/SphereComponent.h"
#include "UBasicBoostComponent.h"
#include "UGrabComponent.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"
#include "UA2PhysicsSync.h"
#include "UGrabbableComponent.h"
#include "UHUDIndicatorComponent.h"
#include "UPropMovementComponent.h"
#include "AA2CTFBaseSocket.h"
#include "UA2CTFParticipantComponent.h"
#include "AAxMover.h"
#include "GameFramework/Pawn.h"

// ctor 0x14542d190 (Super = ADiscEntity 0x1453e0680). HomeTransform is set to identity (0x1497c7360), as its default ctor does.
ACTFBall::ACTFBall()
{
	TeamColor = FColor(0, 0, 0, 255);  // +0x678 = 0xFF000000 (0x147408cf0)
	TeamIndex = -1;                    // +0x67C
	bReplicates = true;                // +0x67 |= 8
	bAlwaysRelevant = true;            // +0x64 |= 8
	bGenerateOverlapEventsDuringLevelStreaming = true; // +0x66 |= 0x40
	bIsCTFBall = true;                 // +0x303
	bIsHeartBall = false;              // +0x5BC
	CurrentState = static_cast<ECTFTeamState>(0); // +0x660
	InvalidPlacementActorTypes.Add(AAxMover::StaticClass()); // +0x648
	InvalidPlacementActorTypes.Add(APawn::StaticClass());
	HUDIndicator = CreateDefaultSubobject<UHUDIndicatorComponent>(TEXT("Offscreen Indicator")); // +0x658
}
#include "Kismet/KismetMathLibrary.h"
#include "EngineUtils.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Components/StaticMeshComponent.h"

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

	// impl 0x14543dea0
	if (CurrentState == ECTFTeamState::InGame_Scored || CurrentState == ECTFTeamState::PostGame)
	{
		ReturnFlagHome(); // 0x14544efc0
	}
}

// native thunk 0x145357ac0
void ACTFBall::HandleCollisionCTF(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{

	// impl 0x145441430
	if (bNonReflected_768 || CurrentState != ECTFTeamState::Unplanted) // +0x768: plant request already sent
	{
		return;
	}
	if (PlantPawn == nullptr || !PlantPawn->IsLocallyControlled()) // +0x6D0, vtable +0x7D8
	{
		return;
	}
	for (const TSubclassOf<AActor>& InvalidType : InvalidPlacementActorTypes) // +0x648
	{
		if (OtherActor->IsA(InvalidType))
		{
			return;
		}
	}
	if (CTFManager->MatchConfig.bRequireSocketToPlant) // +0x38C
	{
		TryPlantInNearbySocket(Hit.ImpactPoint); // 0x14545aa10
		return;
	}
	const ECTFFlagPlantResult Result = CanPlantAt(Hit.ImpactPoint, Hit.ImpactNormal); // 0x145439660
	if (Result != ECTFFlagPlantResult::CanPlant)
	{
		OnFlagPlantFailed.Broadcast(Result); // 0x144723390
		return;
	}
	bNonReflected_768 = true;
	PlantPawn->CTFParticipant->Server_PlantFlag(this, Hit.ImpactPoint, Hit.ImpactNormal); // 0x145313870
}

// native thunk 0x145358180
void ACTFBall::OnBallGrabbedClient(UGrabComponent* GrabComponent)
{

	// impl 0x1454460f0
	if (GrabComponent == nullptr || GrabComponent->Pawn == nullptr) // +0xC8
	{
		return;
	}
	GrabComponent->Pawn->Server_NotifyBallGrabbed(this); // caller 0x1453a5c60
	if (!GrabComponent->Pawn->IsLocallyControlled())
	{
		return;
	}
	AVRPawn* Pawn = GrabComponent->Pawn;
	bool bEnemyFlag = false;
	for (int32 i = 0; i < CTFManager->TeamRuntimes.Num(); ++i)
	{
		if (CTFManager->TeamRuntimes[i].TeamMembers.Contains(Pawn))
		{
			const int32 PawnTeam = CTFManager->TeamConfigs.GetData()[i].TeamIndex; // stride 0x30, no bounds check
			bEnemyFlag = PawnTeam != -1 && TeamIndex != PawnTeam;
			break;
		}
	}
	if (CurrentState >= ECTFTeamState::InGame_AtBase && CurrentState <= ECTFTeamState::InGame_Dropped)
	{
		if (bEnemyFlag)
		{
			Pawn->BoostComponent->SetEnergy(0.0f, false); // 0x145581120, pawn +0x1948
		}
		if (CTFManager->MatchConfig.bDisableFlagCarrierThrusters) // +0x381
		{
			FTimerManager& TimerManager = GetWorldTimerManager();
			if (TimerManager.TimerExists(ThrusterDisableTimerHandle)) // +0x6E8
			{
				TimerManager.ClearTimer(ThrusterDisableTimerHandle);
			}
			ThrusterDisableTimerHandle.Invalidate();
			Pawn->BoostComponent->AddThrusterDisablingComponent(sphereComponent); // +0x570
			bThrustersDisabledByFlag = true; // +0x6F0
		}
	}
}

// native thunk 0x145358210
void ACTFBall::OnBallReleasedClient(UGrabComponent* GrabComponent)
{

	// impl 0x145446280
	if (GrabComponent == nullptr || GrabComponent->Pawn == nullptr)
	{
		return;
	}
	bNonReflected_768 = false;
	GrabComponent->Pawn->Server_NotifyBallReleased(this); // caller 0x1453a5ca0
	if (!GrabComponent->Pawn->IsLocallyControlled() || !CTFManager->MatchConfig.bDisableFlagCarrierThrusters || !bThrustersDisabledByFlag)
	{
		return;
	}
	// FTimerDelegate::CreateUObject(this, &ACTFBall::OnThrusterDisableTimerExpired) (0x14544bdc0); rate MatchConfig.FlagThrusterDisableTime (+0x390)
	GetWorldTimerManager().SetTimer(ThrusterDisableTimerHandle, this, &ACTFBall::OnThrusterDisableTimerExpired, CTFManager->MatchConfig.FlagThrusterDisableTime, false, -1.0f);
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

	// impl 0x14544f140
	if (GetLocalRole() == ROLE_Authority && CurrentState > ECTFTeamState::InGame_AtBase)
	{
		ReturnFlagHome(); // tail jump 0x14544efc0
	}
}

// 0x14544f380
void ACTFBall::OnBallGrabbedServer(AVRPawn* Pawn)
{

	// 0x14544f380
	if (CTFManager == nullptr) // +0x668
	{
		return;
	}
	if (CTFManager->GameState == ECTFGameState::Idle)
	{
		CTFManager->StartSetup(); // 0x1454550f0
	}
	switch (CurrentState)
	{
	case ECTFTeamState::Unplanted:
		break;
	case ECTFTeamState::PreGame_Planted:
		if (PlantPawn == nullptr)
		{
			PlantPawn = Pawn;
			MARK_PROPERTY_DIRTY_FROM_NAME(ACTFBall, PlantPawn, this); // rep index 24
		}
		if (Pawn == PlantPawn && Base != nullptr)
		{
			// the planter picks the flag back up: the base goes away, and a team left without a planted flag is emptied
			DestroyBase(); // 0x14543cb30
			SetFlagState(ECTFTeamState::Unplanted);
			const int32 Team = CTFManager->TeamConfigs.IndexOfByPredicate([this](const FA2CTFTeamConfig& Config) { return Config.TeamIndex == TeamIndex; });
			if (Team != INDEX_NONE)
			{
				const bool bTeamStillPlanted = CTFManager->TeamConfigs.GetData()[Team].Flags.ContainsByPredicate(
					[](const ACTFBall* Flag) { return Flag->CurrentState == ECTFTeamState::PreGame_Planted; });
				if (!bTeamStillPlanted)
				{
					FA2CTFTeamRuntime& Runtime = CTFManager->TeamRuntimes.GetData()[Team];
					for (int32 i = Runtime.TeamMembers.Num() - 1; i >= 0; --i)
					{
						Runtime.TeamMembers[i]->CTFParticipant->Server_LeaveCTFTeam(); // +0x1AA0, 0x145313830
					}
					Runtime.TeamMembers.Reset();
				}
			}
		}
		break;
	case ECTFTeamState::InGame_AtBase:
		if (CTFManager->IsPawnOnEnemyTeamOfFlag(this, Pawn)) // 0x145443180
		{
			SetFlagState(ECTFTeamState::InGame_CarriedByEnemy);
		}
		return;
	case ECTFTeamState::InGame_CarriedByEnemy:
	case ECTFTeamState::InGame_Dropped:
		if (CTFManager->IsOnTeam(TeamIndex, Pawn))
		{
			SetFlagState(ECTFTeamState::InGame_Returned);
		}
		else if (CTFManager->IsPawnOnEnemyTeamOfFlag(this, Pawn))
		{
			SetFlagState(ECTFTeamState::InGame_CarriedByEnemy);
		}
		return;
	default:
		return;
	}
	PlantPawn = Pawn; // +0x6D0
	MARK_PROPERTY_DIRTY_FROM_NAME(ACTFBall, PlantPawn, this); // rep index 24
}

// 0x14544f5c0
void ACTFBall::OnBallReleasedServer(AVRPawn* Pawn)
{

	// 0x14544f5c0 (Pawn unused)
	if (CurrentState == ECTFTeamState::InGame_CarriedByEnemy)
	{
		SetFlagState(ECTFTeamState::InGame_Dropped);
	}
	if (CurrentState != ECTFTeamState::InGame_CarriedByEnemy && CurrentState != ECTFTeamState::InGame_Dropped)
	{
		ReleaseFlagPhysics(); // 0x1454553c0
	}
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
	DestroyBase(); // 0x14543cb30 (inlined)
	ReleaseFlagPhysics(); // 0x1454553c0
	SetActorLocation(HomeTransform.GetLocation(), false, nullptr, ETeleportType::None); // 0x14350cb10, +0x720
	SetActorRotation(HomeTransform.GetRotation(), ETeleportType::None);                // 0x14350d9f0, +0x700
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


// slot 114, 0x145435a90
void ACTFBall::BeginPlay()
{
	Super::BeginPlay(); // ADiscEntity::BeginPlay 0x1453eaa90
	if (CTFManager == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("CTF Manager is not set for CTF Ball %s"), *GetHumanReadableName()); // ACTFBall.cpp:361, vtable +0x6A8
	}
	GetWorld();
	sphereComponent->OnComponentHit.AddUniqueDynamic(this, &ACTFBall::HandleCollisionCTF); // +0x570, inline AddUnique ("OnComponentHit")
	NewGrabbableComponent->OnGrabbed.AddDynamic(this, &ACTFBall::OnBallGrabbedClient);   // +0x588 -> +0x2C8
	NewGrabbableComponent->OnReleased.AddDynamic(this, &ACTFBall::OnBallReleasedClient); // +0x2D8
	HomeTransform = GetRootComponent() != nullptr ? GetRootComponent()->GetComponentTransform() : FTransform::Identity; // +0x700 (RefFrame)
	UnFreeze(true); // 0x145420330
	ReleaseFlagPhysics(); // 0x1454553c0
}


// 0x14544bdc0
void ACTFBall::OnThrusterDisableTimerExpired()
{
	ThrusterDisableTimerHandle.Invalidate();
	if (UGameInstance* GameInstance = GetWorld()->GetGameInstance()) // 0x144027d40
	{
		if (APlayerController* PC = GameInstance->GetFirstLocalPlayerController(GetWorld())) // 0x143d15dd0
		{
			if (AVRPawn* LocalPawn = Cast<AVRPawn>(PC->GetPawn())) // +0x2E0
			{
				bThrustersDisabledByFlag = false; // +0x6F0
				LocalPawn->BoostComponent->RemoveThrusterDisablingComponent(sphereComponent); // +0x570
			}
		}
	}
}

// 0x14543cb30
void ACTFBall::DestroyBase()
{
	if (Base != nullptr) // +0x670
	{
		Base->Destroy(false); // 0x1434eda20
		Base = nullptr;
		MARK_PROPERTY_DIRTY_FROM_NAME(ACTFBall, Base, this); // rep index 23
	}
}

// 0x145453ed0
void ACTFBall::SpawnBase(const FTransform& Transform, TSubclassOf<AA2CTFBase> BaseClass, AVRPawn* Pawn)
{
	if (Base != nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("Tried to spawn flag base when it has already been created")); // ACTFBall.cpp:695
		DestroyBase();
	}
	ReleaseFlagPhysics(); // 0x1454553c0
	FActorSpawnParameters SpawnParams; // 0x144016810
	SpawnParams.bDeferConstruction = true;
	AA2CTFBase* NewBase = BaseClass != nullptr ? Cast<AA2CTFBase>(GetWorld()->SpawnActor(BaseClass, &Transform, SpawnParams)) : nullptr; // 0x143aaa9a0
	if (NewBase == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to spawn base when flag %s was planted"), *GetHumanReadableName()); // ACTFBall.cpp:722
		return;
	}
	Base = NewBase;
	MARK_PROPERTY_DIRTY_FROM_NAME(ACTFBall, Base, this); // rep index 23
	Base->Flag = this;            // +0x2A8
	Base->Manager = CTFManager;   // +0x2B0
	Base->TeamColor = TeamColor;  // +0x2C8 <- +0x678
	Base->TeamIndex = TeamIndex;  // +0x2CC <- +0x67C
	MARK_PROPERTY_DIRTY_FROM_NAME(AA2CTFBase, Flag, Base);      // rep index 10
	MARK_PROPERTY_DIRTY_FROM_NAME(AA2CTFBase, Manager, Base);   // rep index 11
	MARK_PROPERTY_DIRTY_FROM_NAME(AA2CTFBase, TeamColor, Base); // rep index 12
	MARK_PROPERTY_DIRTY_FROM_NAME(AA2CTFBase, TeamIndex, Base); // rep index 13
	Base->FinishSpawning(Transform, true); // 0x1439092f0
	SetActorLocation(Base->GetFlagHomeLocation(), false, nullptr, ETeleportType::None); // 0x145313770, 0x14350cb10
	SetActorRotation(Base->GetActorRotation(), ETeleportType::None); // 0x14350da40
	SetFlagState(ECTFTeamState::PreGame_Planted); // 0x14545a3d0 (1)
	if (UA2CTFParticipantComponent* Participant = Pawn->CTFParticipant) // +0x1AA0
	{
		Participant->Server_JoinCTFTeam(TeamIndex, CTFManager); // 0x1453137e0
	}
	if (CTFManager->GameState == ECTFGameState::Setup && CTFManager->AreAllTeamsReady())
	{
		CTFManager->StartPreGame(); // 0x145454e80
	}
}

// 0x1454387d0
FTransform ACTFBall::MakePlantTransform(const FVector& Location, const FVector& Normal, const FVector& Forward)
{
	const FVector Y = Normal * FVector::DotProduct(Forward, Normal) - Forward;
	const FRotator Rotation = UKismetMathLibrary::MakeRotFromZY(Normal, Y);
	return FTransform(Rotation.Quaternion(), Location, FVector::OneVector); // 0x1410b26e0
}

// 0x145439660
ECTFFlagPlantResult ACTFBall::CanPlantAt(const FVector& Location, const FVector& Normal)
{
	if (CTFManager->FlagInclusionVolume.Get() != nullptr && !bInInclusionVolume) // +0x3B0, +0x769
	{
		return ECTFFlagPlantResult::OutsideVolume;
	}
	if (CTFManager->IsTooCloseToExistingBase(this, Location)) // 0x145439440
	{
		return ECTFFlagPlantResult::TooClose;
	}
	const FVector Forward = PlantPawn->GetFragmentHeadTransWorld().GetRotation().GetAxisX(); // +0x6D0, 0x1455b1790
	const FTransform PlantTransform = MakePlantTransform(Location, Normal, Forward);
	const FVector BoxPos = PlantTransform.GetLocation() + PlantTransform.GetRotation().RotateVector(FVector(0.0, 0.0, 142.0));
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldDynamic)); // 0x1438c3a90
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic));
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Reserve(1);
	ActorsToIgnore.Add(this);
	TArray<UPrimitiveComponent*> OutComponents;
	if (!UKismetSystemLibrary::BoxOverlapComponents(this, BoxPos, FVector(100.0, 100.0, 140.0), ObjectTypes, nullptr, ActorsToIgnore, OutComponents))
	{
		return ECTFFlagPlantResult::CanPlant;
	}
	for (int32 i = OutComponents.Num() - 1; i >= 0; --i)
	{
		UPrimitiveComponent* Component = OutComponents[i];
		if (!Component->IsA<UStaticMeshComponent>() || Component->GetOwner()->IsA<AVRPawn>()) // owner +0x98
		{
			OutComponents.RemoveAt(i);
		}
	}
	return OutComponents.Num() != 0 ? ECTFFlagPlantResult::OverlappingGeo : ECTFFlagPlantResult::CanPlant;
}

// 0x14544faa0
ECTFFlagPlantResult ACTFBall::TryPlantFlag(AVRPawn* Pawn, const FVector& Location, const FVector& Normal)
{
	AA2CTFManager* Manager = CTFManager;
	const ECTFFlagPlantResult Result = CanPlantAt(Location, Normal);
	if (Result == ECTFFlagPlantResult::CanPlant)
	{
		const FVector Forward = Pawn->GetFragmentHeadTransWorld().GetRotation().GetAxisX(); // 0x1455b1790
		SpawnBase(MakePlantTransform(Location, Normal, Forward), Manager->MatchConfig.BaseActor, Pawn); // +0x368
	}
	return Result;
}

// 0x14544fc00
void ACTFBall::TryPlantFlagInSocket(AVRPawn* Pawn, const AA2CTFBaseSocket* Socket)
{
	if (!CTFManager->IsTooCloseToExistingBase(this, Socket->GetActorLocation())) // 0x145439440
	{
		SpawnBase(Socket->GetRootComponent() != nullptr ? Socket->GetRootComponent()->GetComponentTransform() : FTransform::Identity,
			CTFManager->MatchConfig.BaseActor, Pawn);
	}
}


// 0x14545aa10
void ACTFBall::TryPlantInNearbySocket(const FVector& Point)
{
	if (CTFManager->FlagInclusionVolume.Get() != nullptr && !bInInclusionVolume) // +0x3B0, +0x769
	{
		OnFlagPlantFailed.Broadcast(ECTFFlagPlantResult::OutsideVolume); // +0x6C0, 0x144723390
		return;
	}
	AA2CTFBaseSocket* BestSocket = nullptr;
	bool bTooClose = false;
	double BestDistanceSquared = DBL_MAX;
	for (TActorIterator<AA2CTFBaseSocket> It(GetWorld()); It; ++It) // EActorIteratorFlags 5
	{
		AA2CTFBaseSocket* Socket = *It;
		const FVector SocketLocation = Socket->GetActorLocation();
		const double DistanceSquared = FVector::DistSquared(Point, SocketLocation);
		if (DistanceSquared < Socket->PlantRadius * Socket->PlantRadius && DistanceSquared < BestDistanceSquared) // +0x2A0
		{
			if (CTFManager->IsTooCloseToExistingBase(this, SocketLocation)) // 0x145439440
			{
				bTooClose = true;
			}
			else
			{
				BestSocket = Socket;
				BestDistanceSquared = DistanceSquared;
			}
		}
	}
	if (BestSocket == nullptr)
	{
		OnFlagPlantFailed.Broadcast(bTooClose ? ECTFFlagPlantResult::TooClose : ECTFFlagPlantResult::TooFarFromSocket);
		return;
	}
	bNonReflected_768 = true;
	PlantPawn->CTFParticipant->Server_PlantFlagInSocket(this, BestSocket); // +0x6D0 -> +0x1AA0, 0x1453138e0
}

