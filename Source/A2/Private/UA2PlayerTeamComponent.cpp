// @wip (CL 31419, new class)
// Reconstructed from the CL 31419 binary. The team logic that CL 22284 kept on AVRPawn (ClearTeam, the ticket Client RPCs, the arena
// notifications, GetPawnCurrentTeamColor / GetPawnPreferredTeam, GetTicketManagerAndClearTeam) moved into this component; the bodies follow
// the CL 22284 AVRPawn reconstruction where the 31419 code kept its shape. New in CL 31419: the restricted-movement / ejection state
// (HandleRestrictedMovementOfPlayer, CheckForRaceCondition, TickComponent) and the Local-player-entered/exited gamemode delegates.
// NOTE: Callee map (31419): 0x1453beff0 ClearTeam, 0x1453c74d0 GetPawnTeamIndex, 0x1453cd890 SetColorAndTeamIndex, 0x1455b4e50 pawn
// NOTE:   entity-valid check, 0x1453c6af0 entity cosmetics fragment, 0x1454d4f20 UA2PlayerEntity::SetCurrentColor, 0x1455ae820
// NOTE:   AVRPawn::DisableGrabbingFor, 0x1455b84b0 MakeHandsSlipperyFor, 0x1455c6870 SetVelocity, 0x1455c6370 SetIgnoreActorWhileMoving,
// NOTE:   0x1455c6400 SetIgnoreComponentWhileMoving, 0x1455a9b00 ChangeCollisionType, 0x145562910 / 0x14557c840 Add/RemoveThrusterDisabling-
// NOTE:   Component, 0x145581120 UBasicBoostComponent::SetEnergy, 0x1447c39f0 ATicketManager::GetTicketManagers, 0x1447c5bb0 HandleClearTeam,
// NOTE:   0x14545b450 UTeamChangeComponent::UpdateClientsideComponents, 0x141e31d10 push-model MARK_PROPERTY_DIRTY (rep indices: 2 GameModeSlot,
// NOTE:   3 CurrentPawnTeamIndex, 4 SlotID, 5 PawnCurrentTicket), vtable +0x3D8 SetComponentTickEnabled.
// TODO(ida31419 0x1455c66d0): TickComponent moves the pawn with an AVRPawn helper that calls SetActorLocation (0x14350cb10) and, when
// the rollback CVar (*(pawn +0xF28)) is set, also writes the location into RollbackPlayerComponent (+0x7B0: +0x288 and its RootCollision
// +0x1000 SetWorldLocation 0x1437e1670). The rollback half is not modelled; only SetActorLocation is called here.
// TODO(ida31419 0x144758170): Client_TicketCheckSuccess calls this on GameModeSlot->LoadedGameMode (+0x440) when set: it flags every
// object of the loaded gamemode (+0x2E0 array, index +0x20C) in a replication table. Not modelled.
#include "UA2PlayerTeamComponent.h"
#include "A2Log.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "AVRPawn.h"
#include "UA2PlayerEntity.h"
#include "ATeamChangeActor.h"
#include "UTeamChangeComponent.h"
#include "AModuleSlot.h"
#include "UModuleState.h"
#include "UModuleStateLuaAPI.h"
#include "ATicketManager.h"
#include "UBasicBoostComponent.h"
#include "UA2GravityComponent.h"
#include "UBallSpawnerComponent.h"
#include "AArenaSignUpDrone.h"
#include "UA2ItemManager.h"
#include "AAItemsTypes.h"
#include "UClientProgression.h"
#include "Components/SphereComponent.h"
#include "Components/BoxComponent.h"
#include "Engine/World.h"
#include "Kismet/KismetMathLibrary.h"

namespace
{
	// "NoPreference" team colour (builder 0x14471f210 with the int32 immediates -10393217 / -16448250, logo 0, name "NoPreference", row None).
	FTeamColor A2MakeNoPreferenceTeamColor()
	{
		return AVRPawn::MakeNoPreferenceTeamColor();
	}

	// AModuleState GameRunningRef node read (same pattern as AVRPawn's ReadModuleStateGameRunning).
	bool A2ReadGameRunning(const UModuleState* State)
	{
		return State != nullptr && const_cast<UModuleState*>(State)->GetIsGameRunning();
	}

	bool A2IsValidPawn(const AVRPawn* Pawn)
	{
		return Pawn != nullptr && IsValid(Pawn);
	}

	// 0x1455b4e50: the pawn has an entity with a valid Mass handle.
	bool A2PawnHasValidEntity(const AVRPawn* Pawn)
	{
		return Pawn->entity != nullptr && Pawn->entity->HasValidMassHandle();
	}

	// Inlined TMap find over UBasicBoostComponent::ZoneBoostEconomyConfigs (pair stride 0xB8; shipping writes through without a check).
	void A2SetZoneEconomyEnabled(UBasicBoostComponent* Boost, EA2PlayerZoneType Zone, bool bEnabled)
	{
		Boost->ZoneBoostEconomyConfigs.FindChecked(Zone).bEnabled = bEnabled;
	}
}

// ctor 0x1453b7fe0
UA2PlayerTeamComponent::UA2PlayerTeamComponent()
{
	MoveSpeed = 400.0f; // +0xD8 qword 0x43C80000 (MoveSpeed 400, HoldTimeSeconds 0)
	PreviousTeamIndex = -1; // +0x128
	CurrentPawnTeamIndex = -1; // +0x190
	PawnCurrentTicket = -1; // +0x1A8
	PrimaryComponentTick.bCanEverTick = true;           // byte +0x42: & 0xF3 | 2
	PrimaryComponentTick.bStartWithTickEnabled = false;
	PrimaryComponentTick.bAllowTickOnDedicatedServer = false;
	SetIsReplicatedByDefault(true); // 0x1437183b0
}

void UA2PlayerTeamComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	// slot 62, 0x1453c7190: every property is push-model (bIsPushBased = 1).
	FDoRepLifetimeParams Params;
	Params.bIsPushBased = true;
	DOREPLIFETIME_WITH_PARAMS_FAST(UA2PlayerTeamComponent, CurrentPawnTeamIndex, Params);
	DOREPLIFETIME_WITH_PARAMS_FAST(UA2PlayerTeamComponent, GameModeSlot, Params);
	DOREPLIFETIME_WITH_PARAMS_FAST(UA2PlayerTeamComponent, PawnCurrentTicket, Params);
	DOREPLIFETIME_WITH_PARAMS_FAST(UA2PlayerTeamComponent, SlotID, Params);
}

// slot 118, 0x1453ba650
void UA2PlayerTeamComponent::BeginPlay()
{
	Super::BeginPlay(); // 0x1436f9ba0
	if (AVRPawn* OwnerPawn = Cast<AVRPawn>(GetOwner())) // +0x98 owner
	{
		Pawn = OwnerPawn;
	}
}

// slot 121, 0x1453d1310: moves a restricted player to Destination, then ejects it along EjectionDirection.
void UA2PlayerTeamComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); // 0x14371c670
	if (bMovingPlayer)
	{
		const FVector PawnLocation = Pawn->GetActorLocation();
		const double Distance = FVector::Dist(PawnLocation, Destination);
		if (Distance > 1.0 || HoldTimeSeconds > 0.0f)
		{
			const FVector NewLocation = FMath::VInterpConstantTo(Pawn->GetActorLocation(), Destination, DeltaTime, MoveSpeed); // 0x1410b4600
			Pawn->SetActorLocation(NewLocation, false, nullptr, ETeleportType::ResetPhysics); // 0x1455c66d0 (see the TODO at the top)
			Pawn->SetVelocity(FVector::ZeroVector, true); // 0x1455c6870
			Pawn->ResetImpulse();
			if (RecentTeamChanger != nullptr)
			{
				Pawn->SetIgnoreActorWhileMoving(RecentTeamChanger, true);
			}
			Pawn->SetIgnoreActorWhileMoving(RecentModuleSlot, true);
		}
		if (Distance < 1.0)
		{
			if (HoldTimeSeconds > 0.0f)
			{
				HoldTimeSeconds -= DeltaTime;
				return;
			}
			HoldTimeSeconds = 0.0f;
			if (FMath::Abs(EjectionDirection.X) > 0.0001f || FMath::Abs(EjectionDirection.Y) > 0.0001f || FMath::Abs(EjectionDirection.Z) > 0.0001f)
			{
				bMovingPlayer = false;  // one 16-bit store 0x0100 at +0xE0
				bEjectingPlayer = true;
				Pawn->SetVelocity(EjectionDirection * 750.0, true);
				Pawn->AddImpulse(EjectionDirection * 750.0, true);
				return;
			}
			if (RecentTeamChanger != nullptr)
			{
				Pawn->SetIgnoreActorWhileMoving(RecentTeamChanger, false);
			}
			Pawn->SetIgnoreActorWhileMoving(RecentModuleSlot, false);
			Pawn->BoostComponent->RemoveThrusterDisablingComponent(RecentModuleSlot->Root); // +0x1948, slot +0x390
			UA2GravityComponent* Gravity = Pawn->GravityComponent; // +0x1A20
			if (!Gravity->bGravityEnabled)
			{
				Gravity->bGravityEnabled = true;
				MARK_PROPERTY_DIRTY_FROM_NAME(UA2GravityComponent, bGravityEnabled, Gravity);
			}
			bMovingPlayer = false;
			SetComponentTickEnabled(false);
		}
		return;
	}
	if (bEjectingPlayer)
	{
		if (Pawn->GetTeamIndexInternal() > -1) // 0x1455b2300
		{
			Pawn->SetVelocity(EjectionDirection * 1250.0, true);
			return;
		}
		bEjectingPlayer = false;
		EjectionDirection = FVector::ZeroVector;
	}
	SetComponentTickEnabled(false);
}

// native thunk 0x14532dd70, impl 0x1453bec40: a team changer the pawn is moving into (or already ignores) restricts the pawn into the slot.
void UA2PlayerTeamComponent::CheckForRaceCondition(ATeamChangeActor* TeamChanger)
{
	const FVector PawnLocation = Pawn->GetActorLocation();
	const FVector ToPawn = (PawnLocation - TeamChanger->BlockerCollider->GetComponentLocation()).GetSafeNormal(); // +0x2F8
	const FVector Forward = TeamChanger->GetRootComponent() ? TeamChanger->GetActorForwardVector() : FVector::ForwardVector; // 0x1437812f0
	if (FVector::DotProduct(Forward, ToPawn) >= 0.0)
	{
		// In front of the changer: only a pawn whose root collision already ignores the changer (actor or blocker) is restricted.
		USphereComponent* RootCollision = Pawn->rootCollision;
		if (!RootCollision->GetMoveIgnoreActors().Contains(TeamChanger) && !RootCollision->GetMoveIgnoreComponents().Contains(TeamChanger->BlockerCollider))
		{
			return;
		}
	}
	RecentTeamChanger = TeamChanger;
	const FVector MeshLocation = TeamChanger->TeamSwitcherMesh->GetComponentLocation(); // +0x318
	const FVector ChangerForward = TeamChanger->GetRootComponent() ? TeamChanger->GetActorForwardVector() : FVector::ForwardVector;
	const FVector ChangerUp = TeamChanger->GetRootComponent() ? TeamChanger->GetActorUpVector() : FVector::UpVector; // 0x1437cfec0
	const FVector NewDestination = MeshLocation + ChangerForward * 250.0 + ChangerUp * 250.0;
	HandleRestrictedMovementOfPlayer(NewDestination, 800.0f, RecentModuleSlot, false, 0.25f); // 0x3E800000
	SetComponentTickEnabled(true); // vtable +0x3D8
}

// native thunk 0x14532de00, impl 0x1453beff0
void UA2PlayerTeamComponent::ClearTeam()
{
	if (A2IsValidPawn(Pawn))
	{
		SetColorAndTeamIndex(A2MakeNoPreferenceTeamColor(), -1);
	}
}

// native thunk 0x14532de20 -> slot 154, 0x1453bf0c0
void UA2PlayerTeamComponent::Client_ArenaSignUpAlertReceived_Implementation(bool bDroneIncluded, const FVector& ArenaSignUpActorLocation, TSubclassOf<AArenaSignUpDrone> DroneClass)
{
	if (bArenaSignUpAlertReceived)
	{
		return;
	}
	bArenaSignUpAlertReceived = true;
	ArenaSignUpReadyAlert(); // 0x14532c6f0
	if (!bDroneIncluded)
	{
		return;
	}
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = Pawn;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	UWorld* World = GetOwner()->GetWorld();
	const FVector RootLocation = Pawn->GetActorLocation();
	const FVector GravityDir = Pawn->GravityComponent->GetGravityDir(); // +0x1A20, +0x170
	const FVector Forward = Pawn->GetRootComponent() ? Pawn->GetActorForwardVector() : FVector::ForwardVector;
	const FVector SpawnLocation = RootLocation - GravityDir * 4000.0 + Forward * 4000.0;
	AArenaSignUpDrone* Drone = World->SpawnActor<AArenaSignUpDrone>(DroneClass.Get(), SpawnLocation, FRotator::ZeroRotator, SpawnParams); // 0x143aabd40
	// shipping writes through the cast result without a null check
	Drone->bShouldAttachToFace = true;          // +0x2DC
	Drone->DroneTargetLocation = ArenaSignUpActorLocation; // +0x2C0
}

// native thunk 0x14532df90 -> slot 149, 0x1453bf390
void UA2PlayerTeamComponent::Client_HandleRestrictedMovementOfPlayer_Implementation(const FVector& NewDestination, const float NewMoveSpeed, AModuleSlot* Slot, const bool bKingsCourtKickout, const float NewHoldTimeSeconds)
{
	HandleRestrictedMovementOfPlayer(NewDestination, NewMoveSpeed, Slot, bKingsCourtKickout, NewHoldTimeSeconds);
}

// native thunk 0x14532e150 -> slot 152, 0x1453bf430
void UA2PlayerTeamComponent::Client_SendVoipAssociations_Implementation(const TArray<TScriptInterface<ITicketHolder>>& SameTeamPawns, const TArray<TScriptInterface<ITicketHolder>>& OtherTeamPawns)
{
	// TODO(ida31419 0x145409160): owner world -> 0x14543fd80 -> 0x1454411b0 (the VOIP component manager), then 0x145409160(SameTeam,
	// OtherTeam) sets the per-team voice associations. The manager chain is not identified yet.
}

// native thunk 0x14532e250 -> slot 155, 0x1453bf580
void UA2PlayerTeamComponent::Client_TeamClearSuccess_Implementation(bool bResetCurrentTicket, bool bFireSuccessEvent, bool bResetCollisionType)
{
	if (!A2IsValidPawn(Pawn))
	{
		return;
	}
	if (UBallSpawnerComponent* Spawner = Pawn->heartBallSpawner; Spawner != nullptr && IsValid(Spawner)) // +0x19F8
	{
		Spawner->ResetHeartBall_Server(); // 0x14535cab0
	}
	ClearTeam();
	if (bResetCurrentTicket)
	{
		PawnCurrentTicket = -1;
		MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerTeamComponent, PawnCurrentTicket, this);
	}
	if (GameModeSlot != nullptr && GameModeSlot->bShouldUpdateBallIndicatorsWhenPlayerJoinsTeam) // +0x2A4
	{
		Pawn->UpdateAllBallIndicatorsInGamemode(false);
	}
	if (bFireSuccessEvent)
	{
		TeamClearSuccess(); // 0x14532d940
	}
	if (bResetCollisionType)
	{
		Pawn->ChangeCollisionType(FName(TEXT("Pawn"))); // 0x1455a9b00
	}
	CurrentTicketManager = nullptr;
	Pawn->currentDiscEntity = nullptr; // +0x1940

	if (TeamChangeComponents.Num() != 0)
	{
		int32 PlayersInSlot = 0;
		for (ATeamChangeActor* TeamChanger : TeamChangeComponents)
		{
			if (TeamChanger == nullptr)
			{
				continue;
			}
			UTeamChangeComponent* TeamChange = TeamChanger->TeamChangeComp; // +0x320
			if (TeamChange != nullptr && TeamChange->IsValidLowLevel() && TeamChange->ModuleSlot == GameModeSlot) // 0x1413935b0, +0x448
			{
				TeamChanger->bInteriorCheckEnabled = false; // +0x2C7
				TeamChange->UpdateClientsideComponents(); // 0x14545b450
				TeamChanger->SetActorTickEnabled(true); // vtable +0x480
				PlayersInSlot += TeamChange->TeamSize; // +0x4DC
				Pawn->SetIgnoreActorWhileMoving(TeamChanger, false);
			}
		}
		if (PlayersInSlot == 1)
		{
			Pawn->LastPlayerLeftArena.Broadcast(GameModeSlot->SlotID); // pawn +0xF68, slot +0x3A0
		}
	}

	if (GameModeSlot != nullptr)
	{
		if (UModuleState* State = GameModeSlot->ModuleState) // +0x318
		{
			State->OnGameStarted.RemoveDynamic(Pawn.Get(), &AVRPawn::HandleGamemodeBegun);   // +0x720
			State->OnGameStopped.RemoveDynamic(Pawn.Get(), &AVRPawn::HandleGamemodeStopped); // +0x730 (0x141335b80 shrink)
			Pawn->HandleGamemodeStopped();

			UBasicBoostComponent* Boost = Pawn->BoostComponent; // +0x1948
			Boost->SetUseZoneBasedEconomy(true);
			Boost->bBoostEconomyEnabled = true; // +0xC8
			Boost->SetEnergy(0.f, false); // 0x145581120
			A2SetZoneEconomyEnabled(Boost, (EA2PlayerZoneType)2, true);
			A2SetZoneEconomyEnabled(Boost, (EA2PlayerZoneType)0, true);
			A2SetZoneEconomyEnabled(Boost, (EA2PlayerZoneType)1, true);
			Boost->RemoveThrusterDisablingComponent(GameModeSlot->Root); // +0x390
			Pawn->SetIgnoreActorWhileMoving(GameModeSlot, false);
			UA2GravityComponent* Gravity = Pawn->GravityComponent;
			if (!Gravity->bGravityEnabled)
			{
				Gravity->bGravityEnabled = true;
				MARK_PROPERTY_DIRTY_FROM_NAME(UA2GravityComponent, bGravityEnabled, Gravity);
			}
			GameModeSlot = nullptr;

			const FString DefaultZone(TEXT("Default_Zone"));
			Pawn->OnPlayerLeftArenaNative.Broadcast(DefaultZone); // pawn +0xF90 (0x140feb510)
			AVRPawn::OnAnyPlayerLeftArena.Broadcast(Pawn, DefaultZone); // static 0x1496fa788
			Server_NotifyPlayerLeftArena(FString(TEXT("Default_Zone"))); // 0x14532d560
			LocalPlayerExitedGamemode.Broadcast(); // +0xC8 (0x14322ca20)
		}
	}
}

// native thunk 0x14532e370 -> slot 158, 0x1453bff00: pick the closest matching team changer and restrict the pawn into its slot.
void UA2PlayerTeamComponent::Client_TicketCheckFailure_Implementation(int8 TeamIndex, const FString& TeamChangeSlotID, AModuleSlot* Slot)
{
	if (!A2IsValidPawn(Pawn) || GetPawnTeamIndex() != -1)
	{
		return;
	}
	const FVector MyLocation = Pawn->GetActorLocation();
	ATeamChangeActor* Closest = nullptr;
	for (ATeamChangeActor* TeamChanger : TeamChangeComponents)
	{
		UTeamChangeComponent* TeamChange = TeamChanger->TeamChangeComp;
		if (TeamChange->TeamChangeSlot != Slot || TeamChange->TeamIndex != TeamIndex) // +0x4D0, +0x524
		{
			continue;
		}
		if (Closest == nullptr)
		{
			Closest = TeamChanger;
		}
		const FVector CandidateLocation = TeamChanger->GetRootComponent() ? TeamChanger->GetActorLocation() : FVector::ZeroVector;
		const FVector ClosestLocation = Closest->GetRootComponent() ? Closest->GetActorLocation() : FVector::ZeroVector;
		if (FVector::Dist(MyLocation, ClosestLocation) > FVector::Dist(MyLocation, CandidateLocation))
		{
			Closest = TeamChanger;
		}
	}
	if (Closest != nullptr)
	{
		RecentTeamChanger = Closest;
		RecentModuleSlot = Slot;
		CheckForRaceCondition(Closest);
	}
}

// native thunk 0x14532e4a0 -> slot 159, 0x1453c0140
void UA2PlayerTeamComponent::Client_TicketCheckSuccess_Implementation(int32 CurrentTicket, const FTeamColor& TeamColor, int8 TeamIndex, AModuleSlot* Slot, bool bSilent)
{
	if (!A2IsValidPawn(Pawn))
	{
		return;
	}
	if (UClientProgression* Progression = GetOwner()->GetWorld()->GetSubsystem<UClientProgression>(); Progression != nullptr && IsValid(Progression))
	{
		Progression->StopAllActiveQuests((EQuestDelegateEndReason)0);
	}
	// CL 31419: the gamemode's own team colours win when TeamIndex is in range.
	bool bColorSet = false;
	if (Slot != nullptr && Slot->ModuleState != nullptr)
	{
		const TArray<FTeamColor> TeamColors = Slot->ModuleState->LuaAPI->GetTeamColorsArray(); // +0x318 -> +0x90
		if (TeamIndex >= 0 && TeamIndex < TeamColors.Num())
		{
			SetColorAndTeamIndex(TeamColors[TeamIndex], TeamIndex); // stride 0x1C
			bColorSet = true;
		}
	}
	if (!bColorSet)
	{
		SetColorAndTeamIndex(TeamColor, TeamIndex);
	}
	PawnCurrentTicket = CurrentTicket;
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerTeamComponent, PawnCurrentTicket, this);
	GameModeSlot = Slot;
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerTeamComponent, GameModeSlot, this);
	// GameModeSlot->LoadedGameMode (+0x440) set -> 0x144758170 (see the TODO at the top).
	RecentModuleSlot = GameModeSlot;
	Pawn->ChangeCollisionType(FName(TEXT("TeamPawn")));
	if (Slot != nullptr && Slot->bShouldUpdateBallIndicatorsWhenPlayerJoinsTeam)
	{
		Pawn->UpdateAllBallIndicatorsInGamemode(true);
	}
	if (!bSilent)
	{
		TicketCheckSuccess(); // 0x14532d980
	}

	CurrentTicketManager = nullptr;
	for (ATicketManager* TicketManager : ATicketManager::GetTicketManagers(GetOwner()->GetWorld())) // 0x1447c39f0
	{
		if (TicketManager != nullptr && TicketManager->GetWorld() == GetOwner()->GetWorld() && TicketManager->ModuleSlot == Slot) // +0x340
		{
			CurrentTicketManager = TicketManager;
			break;
		}
	}

	int32 PlayersInSlot = 0;
	for (ATeamChangeActor* TeamChanger : TeamChangeComponents)
	{
		if (TeamChanger->TeamChangeComp->ModuleSlot == Slot) // +0x320 -> +0x448
		{
			Pawn->SetIgnoreComponentWhileMoving(TeamChanger->BlockerCollider, true); // 0x1455c6400, +0x2F8
			TeamChanger->bInteriorCheckEnabled = true; // +0x2C7
			TeamChanger->SetActorTickEnabled(true);
			PlayersInSlot += TeamChanger->TeamChangeComp->TeamSize;
		}
	}
	if (PlayersInSlot == 0)
	{
		Pawn->InitialPlayerEnteredArena.Broadcast(GameModeSlot->SlotID); // pawn +0xF58
	}
	if (PreviousTeamIndex == -1) // +0x128
	{
		Pawn->OnPlayerEnteredArenaNative.Broadcast(GameModeSlot->SlotID); // pawn +0xF78
		AVRPawn::OnAnyPlayerEnteredArena.Broadcast(Pawn, GameModeSlot->SlotID); // static 0x1496fa770
		Server_NotifyPlayerEnteredArena(GameModeSlot->SlotID); // 0x14532d4b0
		LocalPlayerEnteredGamemode.Broadcast(GameModeSlot); // +0xB8 (0x14348f090)
	}

	if (GameModeSlot != nullptr && GameModeSlot->ModuleState != nullptr)
	{
		UModuleState* State = GameModeSlot->ModuleState;
		State->OnGameStarted.AddUniqueDynamic(Pawn.Get(), &AVRPawn::HandleGamemodeBegun);   // 0x1450b8c60, +0x720
		State->OnGameStopped.AddUniqueDynamic(Pawn.Get(), &AVRPawn::HandleGamemodeStopped); // +0x730
		if (A2ReadGameRunning(GameModeSlot->ModuleState)) // GameRunningRef node byte +0x38 (store +0x628/+0x630, select 0x1A0 / 0x1C8)
		{
			Pawn->HandleGamemodeBegun();
		}
		UBasicBoostComponent* Boost = Pawn->BoostComponent;
		Boost->SetUseZoneBasedEconomy(false);
		A2SetZoneEconomyEnabled(Boost, (EA2PlayerZoneType)2, false);
		A2SetZoneEconomyEnabled(Boost, (EA2PlayerZoneType)0, false);
		A2SetZoneEconomyEnabled(Boost, (EA2PlayerZoneType)1, false);
		Boost->SetEnergy(0.f, false);
		// Holder (+0x640) set and the game not running: the economy stays off.
		if (GameModeSlot != nullptr && GameModeSlot->ModuleState != nullptr && GameModeSlot->ModuleState->GameRunningRef.Holder != nullptr
			&& !A2ReadGameRunning(GameModeSlot->ModuleState))
		{
			Boost->bBoostEconomyEnabled = false;
		}
	}
}

// native thunk 0x14532e6a0 -> slot 156, 0x1453c0a00
void UA2PlayerTeamComponent::Client_TicketGiveFailure_Implementation()
{
	TicketGiveFailure.Broadcast(); // +0x170
}

// native thunk 0x14532e6c0 -> slot 157, 0x1453c0a10
void UA2PlayerTeamComponent::Client_TicketGiveSuccess_Implementation(int32 CurrentTicket, bool bSilent)
{
	PawnCurrentTicket = CurrentTicket;
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerTeamComponent, PawnCurrentTicket, this);
	if (!bSilent)
	{
		TicketGiveSuccess.Broadcast(); // +0x160
	}
}

// native thunk 0x14532e790 -> slot 150? (identical body to SetColorAndTeamIndex 0x1453cd890)
void UA2PlayerTeamComponent::Client_UpdateTeamColors_Implementation(const FTeamColor& TeamColor, int8 TeamIndex)
{
	SetColorAndTeamIndex(TeamColor, TeamIndex);
}

// native thunk 0x14532ea50, impl 0x1453c72b0
FTeamColor UA2PlayerTeamComponent::GetPawnCurrentTeamColor() const
{
	if (Pawn != nullptr && A2PawnHasValidEntity(Pawn))
	{
		if (const FA2PlayerCosmeticsFragment* Fragment = Pawn->GetCosmeticsFragment()) // 0x1453c6af0
		{
			return Fragment->CurrentTeamColor; // +0xD0
		}
	}
	UE_LOG(LogTemp, Warning, TEXT("Entity was null in UA2PlayerTeamComponent::GetPawnCurrentTeamColor")); // record 0x148654a90
	return A2MakeNoPreferenceTeamColor();
}

// native thunk 0x14375caa0 (shared folded getter: returns the int32 at +0x1A8)
int32 UA2PlayerTeamComponent::GetPawnCurrentTicket()
{
	return PawnCurrentTicket;
}

// native thunk 0x14532eaa0, impl 0x1453c7390
FTeamColor UA2PlayerTeamComponent::GetPawnPreferredTeam() const
{
	FName ItemId;
	if (Pawn != nullptr && Pawn->GetEquippedItemIdAtSlot(EA2ItemSlot::PreferredTeam, ItemId))
	{
		// 0x1446b3000 = UA2ItemManager::FindItemMetadata (read as team metadata without a type check, as shipping)
		if (const FA2ItemTeamMetadata* TeamMetadata = static_cast<const FA2ItemTeamMetadata*>(UA2ItemManager::FindItemMetadata(this, ItemId)))
		{
			FTeamColor Color; // builder 0x14471f210 (Primary, Secondary, logo index, team name, row id)
			Color.Primary = TeamMetadata->PrimaryColor.ToFColor(true);     // +0x58 (0x1410b2050)
			Color.Secondary = TeamMetadata->SecondaryColor.ToFColor(true); // +0x68
			Color.TeamLogoIndex = TeamMetadata->TextureArrayEntry.TextureIndex; // +0xB0
			Color.TeamName = FName(*TeamMetadata->DisplayName);         // +0x10
			Color.TeamRowId = ItemId;
			return Color;
		}
	}
	return A2MakeNoPreferenceTeamColor();
}

// native thunk 0x14532eaf0, impl 0x1453c74d0
int8 UA2PlayerTeamComponent::GetPawnTeamIndex() const
{
	GetOwner();
	if (Pawn == nullptr || !A2PawnHasValidEntity(Pawn))
	{
		return -1;
	}
	const FA2PlayerCosmeticsFragment* Fragment = Pawn->GetCosmeticsFragment();
	if (Fragment != nullptr && Fragment->TeamIndex != -1)
	{
		return Fragment->TeamIndex; // +0x08
	}
	return CurrentPawnTeamIndex != -1 ? CurrentPawnTeamIndex : -1; // +0x190
}

// native thunk 0x14532eb20 (same impl 0x1453c74d0, sign-extended)
int32 UA2PlayerTeamComponent::GetPawnTeamIndexBlueprint()
{
	return GetPawnTeamIndex();
}

// native thunk 0x14532ecd0, impl 0x1453c7960
void UA2PlayerTeamComponent::GetTicketManagerAndClearTeam(const bool bPawnBeingDestroyed, const bool bResetPawnCollision)
{
	for (ATicketManager* TicketManager : ATicketManager::GetTicketManagers(GetOwner()->GetWorld())) // 0x1447c39f0
	{
		if (TicketManager != nullptr && IsValid(TicketManager) && TicketManager->ModuleSlot == GameModeSlot) // +0x340 == +0x138
		{
			TScriptInterface<ITicketHolder> Holder(Pawn->TeamComponent); // pawn +0x1A28, interface at +0xB0
			TicketManager->HandleClearTeam(Holder, true, true, bPawnBeingDestroyed, bResetPawnCollision); // 0x1447c5bb0
		}
	}
}

// native thunk 0x14532eda0, impl 0x1453c7ce0
void UA2PlayerTeamComponent::HandleRestrictedMovementOfPlayer(const FVector& NewDestination, const float NewMoveSpeed, AModuleSlot* Slot, const bool bKingsCourtKickout, const float NewHoldTimeSeconds)
{
	if (Slot == nullptr || RecentModuleSlot == nullptr || RecentModuleSlot != Slot)
	{
		return;
	}
	Pawn->DisableGrabbingFor(5.0f);   // 0x1455ae820 (float 0x147434404)
	Pawn->MakeHandsSlipperyFor(5.0f); // 0x1455b84b0
	Pawn->BoostComponent->AddThrusterDisablingComponent(Slot->Root); // 0x145562910, slot +0x390
	UA2GravityComponent* Gravity = Pawn->GravityComponent;
	if (Gravity->bGravityEnabled)
	{
		Gravity->bGravityEnabled = false;
		MARK_PROPERTY_DIRTY_FROM_NAME(UA2GravityComponent, bGravityEnabled, Gravity);
	}
	Pawn->SetVelocity(FVector::ZeroVector, true);
	Pawn->ResetImpulse(); // 0x1455c2500
	if (RecentTeamChanger != nullptr)
	{
		Pawn->SetIgnoreActorWhileMoving(RecentTeamChanger, true);
	}
	Pawn->SetIgnoreActorWhileMoving(Slot, true);
	Destination = NewDestination;
	HoldTimeSeconds = NewHoldTimeSeconds;
	MoveSpeed = NewMoveSpeed;
	bMovingPlayer = true;
	RecentModuleSlot = Slot;
	if (bKingsCourtKickout)
	{
		const FVector SlotLocation = Slot->GetActorLocation(); // slot root +0x1B0
		const FVector SlotUp = Slot->GetRootComponent() ? Slot->GetActorUpVector() : FVector::UpVector;
		EjectionDirection = (SlotLocation + SlotUp * 4000.0 - Pawn->rootCollision->GetComponentLocation()).GetSafeNormal();
	}
	else
	{
		EjectionDirection = FVector::ZeroVector;
	}
	SetComponentTickEnabled(true);
}

// native thunk 0x14532f350, impl 0x1453caf20
void UA2PlayerTeamComponent::OnRep_GameModeSlot() const
{
	if (Pawn == nullptr || !IsValid(Pawn) || Pawn->IsLocallyControlled()) // vtable +0x7D8
	{
		return;
	}
	AVRPawn* LocalPawn = AVRPawn::GetLocalPlayer(GetOwner()->GetWorld()); // 0x1455b2170
	if (LocalPawn == nullptr || !IsValid(LocalPawn))
	{
		UE_LOG(LogA2, Warning, TEXT("%s(%s): %s"), TEXT("UA2PlayerTeamComponent::OnRep_GameModeSlot"), *FString::FromInt(70), TEXT("Invalid LocalPawn."));
		return;
	}
	// TODO(ida31419 0x1455ce4a0): AVRPawn helper on the local pawn with this pawn (walks LocalPawn +0x1C18 array, stride 0x10); not identified.
}

// native thunk 0x143d395c0 -> slot 150, 0x1453cd1f0
void UA2PlayerTeamComponent::Server_ClearPawnTeam_Implementation()
{
	UWorld* World = GetOwner() ? GetOwner()->GetWorld() : nullptr;
	if (World == nullptr || World->GetNetMode() != NM_Client)
	{
		GetTicketManagerAndClearTeam(false, true);
	}
}

// native thunk 0x14532f570 -> slot 161 (+0x508), 0x1453cd3f0
void UA2PlayerTeamComponent::Server_NotifyPlayerEnteredArena_Implementation(const FString& NewSlotID)
{
	if (A2IsValidPawn(Pawn))
	{
		Pawn->OnPlayerEnteredArenaNative.Broadcast(NewSlotID); // pawn +0xF78
		AVRPawn::OnAnyPlayerEnteredArena.Broadcast(Pawn, NewSlotID);
	}
}

// native thunk 0x14532f610 -> slot 160 (+0x500), 0x1453cd450
void UA2PlayerTeamComponent::Server_NotifyPlayerLeftArena_Implementation(const FString& NewSlotID)
{
	if (A2IsValidPawn(Pawn))
	{
		Pawn->OnPlayerLeftArenaNative.Broadcast(NewSlotID); // pawn +0xF90
		AVRPawn::OnAnyPlayerLeftArena.Broadcast(Pawn, NewSlotID);
	}
}

// native thunk 0x14532f800 -> slot 153, 0x1453cd500
void UA2PlayerTeamComponent::Server_SetPawnTeamIndex_Implementation(const int8 NewTeamIndex)
{
	CurrentPawnTeamIndex = NewTeamIndex;
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerTeamComponent, CurrentPawnTeamIndex, this);
}

// native thunk 0x14532fa30, impl 0x1453cd890
void UA2PlayerTeamComponent::SetColorAndTeamIndex(const FTeamColor& NewCurrentColor, const int8 NewTeamIndex)
{
	if (!A2IsValidPawn(Pawn))
	{
		return;
	}
	CurrentPawnTeamIndex = NewTeamIndex;
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerTeamComponent, CurrentPawnTeamIndex, this);
	if (Pawn->entity != nullptr) // +0x1A30
	{
		Pawn->entity->SetCurrentColor(NewCurrentColor, NewTeamIndex); // 0x1454d4f20
	}
	Pawn->OnClientCosmeticsCustomizationUpdated.Broadcast(); // pawn +0x1AC8 (0x14322ca20)
}

// native thunk 0x14532fb80 -> slot 151 (thunk 0x1453c0a60 -> 0x1453cd890, the int32 narrowed to int8)
void UA2PlayerTeamComponent::SetColorAndTeamIndex_Blueprint(const FTeamColor& NewCurrentColor, const int32 NewTeamIndex)
{
	SetColorAndTeamIndex(NewCurrentColor, (int8)NewTeamIndex);
}

// native thunk 0x14532fcd0, impl 0x1453cdcc0
void UA2PlayerTeamComponent::SetPawnCurrentTicket(int32 CurrentTicket)
{
	PawnCurrentTicket = CurrentTicket;
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerTeamComponent, PawnCurrentTicket, this);
}

// native thunk 0x14532fd60: calls the Server_SetPawnTeamIndex UHT caller (ProcessEvent through vtable +0x268) with the int32 narrowed.
void UA2PlayerTeamComponent::SetPawnTeamIndex_Blueprint(const int32 NewTeamIndex)
{
	Server_SetPawnTeamIndex((int8)NewTeamIndex);
}

// ITicketHolder overrides. The Client_* slots inline this component's UHT RPC callers (ProcessEvent on the I_ object adjusted by -0xB0);
// the pawn forwarders read Pawn (+0x130) unchecked, as shipping.
void UA2PlayerTeamComponent::I_Client_SendVoipAssociations(const TArray<TScriptInterface<ITicketHolder>>& SameTeamPawns, const TArray<TScriptInterface<ITicketHolder>>& OtherTeamPawns)
{
	Client_SendVoipAssociations(SameTeamPawns, OtherTeamPawns); // slot 2 0x14532c9c0
}
void UA2PlayerTeamComponent::I_Client_TicketGiveSuccess(int32 CurrentTicket, bool bSilent)
{
	Client_TicketGiveSuccess(CurrentTicket, bSilent); // slot 3 0x14532cd70
}
void UA2PlayerTeamComponent::I_Client_TicketGiveFailure()
{
	Client_TicketGiveFailure(); // slot 4 0x14532cd00
}
void UA2PlayerTeamComponent::I_Client_UpdateTeamColors(const FTeamColor& TeamColor, int8 TeamIndex)
{
	Client_UpdateTeamColors(TeamColor, TeamIndex); // slot 5 0x14532cde0
}
void UA2PlayerTeamComponent::I_Client_TicketCheckSuccess(int32 CurrentTicket, const FTeamColor& TeamColor, int8 TeamIndex, AModuleSlot* Slot, bool bSilent)
{
	Client_TicketCheckSuccess(CurrentTicket, TeamColor, TeamIndex, Slot, bSilent); // slot 6 0x14532cbf0
}
void UA2PlayerTeamComponent::I_Client_TicketCheckFailure(int8 TeamIndex, const FString& TeamChangeSlotID, AModuleSlot* Slot)
{
	Client_TicketCheckFailure(TeamIndex, TeamChangeSlotID, Slot); // slot 7 0x14532cb10
}
void UA2PlayerTeamComponent::I_Client_SetQuestCompleted(const FString& String)
{
	Pawn->Client_SetQuestCompleted(String); // slot 8 0x14532ca70 -> pawn RPC caller 0x1453a4c60
}
void UA2PlayerTeamComponent::I_Client_EmitStatEvent(const FString& String, int32 I)
{
	Pawn->Client_EmitStatEvent(String, I); // slot 9 0x14532c8f0 -> pawn RPC caller 0x1453a4880
}
void UA2PlayerTeamComponent::I_ClearTeam()
{
	ClearTeam(); // slot 10 0x14532c8c0 -> 0x1453beff0
}
int8 UA2PlayerTeamComponent::I_GetPawnTeamIndex() const
{
	return GetPawnTeamIndex(); // slot 11 0x14532d0b0 -> 0x1453c74d0
}
FTeamColor UA2PlayerTeamComponent::I_GetPawnPreferredTeam() const
{
	return GetPawnPreferredTeam(); // slot 12 0x14532d060 -> 0x1453c7390
}
int32 UA2PlayerTeamComponent::I_GetPawnCurrentTicket() const
{
	return PawnCurrentTicket; // slot 13 0x143391cc0 (+0x1A8)
}
void UA2PlayerTeamComponent::I_SetPawnCurrentTicket(int32 CurrentTicket)
{
	SetPawnCurrentTicket(CurrentTicket); // slot 14 0x14532d380 -> 0x1453cdcc0
}
void UA2PlayerTeamComponent::I_SetPawnTeamIndex(int8 TeamIndex)
{
	// slot 15 0x14532d3b0: a direct store, not the server RPC.
	CurrentPawnTeamIndex = TeamIndex; // +0x190
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerTeamComponent, CurrentPawnTeamIndex, this); // 0x141e31d10, rep index 3
}
void UA2PlayerTeamComponent::I_SetColorAndTeamIndex(const FTeamColor& TeamColor, int8 TeamIndex)
{
	SetColorAndTeamIndex(TeamColor, TeamIndex); // slot 16 0x14532d270 -> 0x1453cd890
}
void UA2PlayerTeamComponent::I_SetIgnoreComponentWhileMoving(UPrimitiveComponent* Component, bool bShouldIgnore)
{
	Pawn->SetIgnoreComponentWhileMoving(Component, bShouldIgnore); // slot 17 0x14532d350 -> 0x1455c6400
}
void UA2PlayerTeamComponent::I_SetIgnoreActorWhileMoving(AActor* Actor, bool bShouldIgnore)
{
	Pawn->SetIgnoreActorWhileMoving(Actor, bShouldIgnore); // slot 18 0x14532d320 -> 0x1455c6370
}
void UA2PlayerTeamComponent::I_AddThrusterDisablingComponent(USceneComponent* Component)
{
	Pawn->BoostComponent->AddThrusterDisablingComponent(Component); // slot 19 0x14532c850, pawn +0x1948 -> 0x145562910
}
void UA2PlayerTeamComponent::I_SetGravityEnabled(bool bEnabled)
{
	Pawn->GravityComponent->SetGravityEnabled(bEnabled); // slot 20 0x14532d2e0, pawn +0x1A20 -> 0x1453cd920
}
FString UA2PlayerTeamComponent::I_GetStoredName() const
{
	return Pawn->GetStoredName(); // slot 21 0x14532d100 -> 0x1455b3790
}
USphereComponent* UA2PlayerTeamComponent::I_GetHeadCollision() const
{
	return Pawn->rootCollision; // slot 22 0x14532cfa0, pawn +0x1958
}
FString UA2PlayerTeamComponent::I_SlotID() const
{
	return SlotID; // slot 23 0x14532d480 (+0x198)
}
void UA2PlayerTeamComponent::I_SetbArenaSignUpAlertReceived(bool bReceived)
{
	bArenaSignUpAlertReceived = bReceived; // slot 24 0x1448c0d20 (+0x148)
}
bool UA2PlayerTeamComponent::I_GetbArenaSignUpAlertReceived() const
{
	return bArenaSignUpAlertReceived; // slot 25 0x141fb8390
}
TArray<ATeamChangeActor*> UA2PlayerTeamComponent::I_GetTeamChangeComponents() const
{
	return TArray<ATeamChangeActor*>(TeamChangeComponents); // slot 26 0x14532d160 (copy of +0x180)
}
AModuleSlot* UA2PlayerTeamComponent::I_GetGameModeSlot() const
{
	return GameModeSlot; // slot 27 0x142f9a390 (+0x138)
}
void UA2PlayerTeamComponent::I_SetGameModeSlot(AModuleSlot* Slot)
{
	GameModeSlot = Slot; // slot 28 0x14532d2a0
	MARK_PROPERTY_DIRTY_FROM_NAME(UA2PlayerTeamComponent, GameModeSlot, this); // 0x141e31d10, rep index 2
}
void UA2PlayerTeamComponent::I_ChangeCollisionType(FName CollisionType)
{
	Pawn->ChangeCollisionType(CollisionType); // slot 29 0x14532c890 -> 0x1455a9b00
}
void UA2PlayerTeamComponent::I_DisableGrabbingFor(float Time)
{
	Pawn->DisableGrabbingFor(Time); // slot 30 0x14532cec0 -> 0x1455ae820
}
FVector UA2PlayerTeamComponent::I_GetGravityDirection() const
{
	return Pawn->GetGravityDirection(); // slot 31 0x14532cf40, pawn vtable +0x788
}
void UA2PlayerTeamComponent::I_SetVelocity(const FVector& Velocity, bool bIgnoreLimit)
{
	Pawn->SetVelocity(Velocity, bIgnoreLimit); // slot 32 0x14532d3f0 -> 0x1455c6870
}
void UA2PlayerTeamComponent::I_AddImpulse(const FVector& Impulse, bool bAddToPushOffMomentum)
{
	Pawn->AddImpulse(Impulse, bAddToPushOffMomentum); // slot 33 0x14532c810 -> 0x1455a4ae0
}
void UA2PlayerTeamComponent::I_Client_TeamClearSuccess(bool bResetCurrentTicket, bool bFireSuccessEvent, bool bResetCollisionType)
{
	Client_TeamClearSuccess(bResetCurrentTicket, bFireSuccessEvent, bResetCollisionType); // slot 34 0x14532caa0
}
void UA2PlayerTeamComponent::I_HandleRestrictedMovementOfPlayer(const FVector& NewDestination, const float NewMoveSpeed, AModuleSlot* Slot, const bool bKingsCourtKickout, const float NewHoldTimeSeconds)
{
	HandleRestrictedMovementOfPlayer(NewDestination, NewMoveSpeed, Slot, bKingsCourtKickout, NewHoldTimeSeconds); // slot 35 0x14532d230 -> 0x1453c7ce0
}
void UA2PlayerTeamComponent::I_Client_HandleRestrictedMovementOfPlayer(const FVector& NewDestination, const float NewMoveSpeed, AModuleSlot* Slot, const bool bKingsCourtKickout, const float NewHoldTimeSeconds)
{
	Client_HandleRestrictedMovementOfPlayer(NewDestination, NewMoveSpeed, Slot, bKingsCourtKickout, NewHoldTimeSeconds); // slot 36 0x14532c920
}
