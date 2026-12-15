// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14534c720); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453d2fe0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145465fa0): owned function CHANGED since CL 22284 (0x1453d7b50); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14546d660): owned function CHANGED since CL 22284 (0x1453de6b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145477250): owned function CHANGED since CL 22284 (0x1453e8360); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453e8b10); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453ed100); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14547df50): cited-game function CHANGED since CL 22284 (0x1453f0470); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14547fc30): cited-game function CHANGED since CL 22284 (0x1453f14f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14547fec0): cited-game function CHANGED since CL 22284 (0x1453f1510); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14547ffa0): cited-game function CHANGED since CL 22284 (0x1453f1520); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f1770); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f1960); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f5350); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145485fe0): cited-game function CHANGED since CL 22284 (0x1453f7ef0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f9dd0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14548aa20): owned function CHANGED since CL 22284 (0x1453fc390); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145488550): cited-game function CHANGED since CL 22284 (0x145402030); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145433420); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454ea210); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: all 7 UFUNCTIONs, ctor (named members), BeginPlay/EndPlay/TickComponent control flow, the out-of-bounds timer
// NOTE:   callback 0x1453F1960[22284], both IA2OwningConnectionInterface overrides (I-vtable 0x148551cb0: +0x10 = empty ret,
// NOTE:   +0x18 = 0x145480190 -> recovery when Argument == 0).
// NOTE: Done: HandleOutOfBoundsRecovery 0x145485fe0, SetOutOfBoundsMode 0x145484a40, tick helpers 0x1453F9DD0[22284] / 0x145488550,
// NOTE:   sweep 0x145476a00, history trim 0x1453F1770[22284], recovery path 0x1453F5350[22284], recovery input bits.
// NOTE: Left (NetVars layer): the registration at BeginPlay (0x1453D2FE0[22284] with globals 0x149d70ad8/
// NOTE:   0x149C54C90[22284]/0x149C54C98[22284], result stored at +0xB8..+0xD7) and its EndPlay counterpart 0x14545b3b0 (config-change subscription,
// NOTE:   same layer as UPropMovementComponent 0x145433420[22284]). Ctor floats (+0xEC 0.2, +0xF8 500, +0x164 0.1,
// NOTE:   +0x168 2000, +0x1A4 6, +0x1B8 100, +0x1C0 100, +0x1C4 500, +0x1C8 200 -- assigned below to the reflected names at those offsets).
#include "UA2OutOfBoundsComponent.h"
#include "A2NetVarUtils.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "AA2TowBot.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "UA2GravityComponent.h"
#include "CollisionQueryParams.h"
#include "A2Log.h"
#include "Math/RotationMatrix.h"

// ctor 0x145465fa0 (default ctor via FObjectInitializer::Get)
UA2OutOfBoundsComponent::UA2OutOfBoundsComponent()
{
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): bDebugAutoRecovery = false;
	BigChinTickPeriod = 0.2f;              // +0xEC = 0x3E4CCCCD
	TraceDownDistance = 500.0f;            // +0xF8 = 0x43FA0000
	LocationHistoryTickPeriod = 0.1f;      // +0x164 = 0x3DCCCCCD
	MaximumRandomDistanceToTry = 2000.0f;  // +0x168 = 0x44FA0000
	OutOfBoundsDuration = 6.0f;            // +0x1A4 = 0x40C00000
	PlayerSphereRadius = 100.0f;           // +0x1B8 = 100.0
	DistanceToSpawnTowBotInFrontOfPlayer = 200.0f; // +0x1C8 = 0x43480000
	RandomDistanceStep = 100.0f;     // +0x1C0
	InitialRandomDistance = 500.0f;  // +0x1C4
	// UActorComponent tick bits at +0x42: bit1 set (bCanEverTick), bit2 cleared (bStartWithTickEnabled).
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

// slot 118, 0x14546d660
void UA2OutOfBoundsComponent::BeginPlay()
{
	Super::BeginPlay();
	VRPawn = Cast<AVRPawn>(GetOwner());
	if (!IsValid(VRPawn))
	{
		UE_LOG(LogA2, Error, TEXT("UA2OutOfBoundsComponent::BeginPlay: VRPawn is invalid.")); // CL 31419, LOGREC 0x148665290
		return;
	}
	if (VRPawn->IsLocallyControlled()) // vtable +0x7D8
	{
		LastSafeLocation = VRPawn->GetActorLocation(); // CL 31419 +0x150 <- root location
		VRPawn->OnPlayerEnteredArenaNative.AddUObject(this, &UA2OutOfBoundsComponent::OnPlayerEnteredArena);
		VRPawn->OnPlayerLeftArenaNative.AddUObject(this, &UA2OutOfBoundsComponent::OnPlayerLeftArena);

		// Force SetOutOfBoundsMode to re-apply the configured mode.
		const EA2OutOfBoundsMode ConfiguredMode = OutOfBoundsMode;
		OutOfBoundsMode = EA2OutOfBoundsMode::Max;
		SetOutOfBoundsMode(ConfiguredMode);

		// 0x1453d2fe0[22284]: config.outOfBoundsSettings.outOfBoundsMode (FNames 0x149d70ad8 / 0x149C54C90[22284] / 0x149C54C98[22284]), number value subscription whose
		// callback (functor vtable 0x14855e0d0[22284], invoker 0x1453e8b10[22284]) applies the rounded value as the mode (0x145484a40); handle -> +0xB8.
		OutOfBoundsModeSubscription = A2SubscribeConfigValue<FNetworkedNumber, float>(this, FName(TEXT("outOfBoundsSettings")), FName(TEXT("outOfBoundsMode")),
			GNetVarTypeId_Number, [this](const float& Value)
			{
				SetOutOfBoundsMode((EA2OutOfBoundsMode)((int32)(Value + Value + 0.5f) >> 1)); // round half up
			});

		OnActiveZoneTypeChanged.Broadcast(ActiveZoneType);
	}
}

// slot 119, 0x145477250
void UA2OutOfBoundsComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (VRPawn == nullptr)
	{
		return; // CL 31419 0x14547726e: Super::EndPlay is skipped too
	}
	if (VRPawn->GetLocalRole() == ROLE_Authority && IsValid(TowBot))
	{
		TowBot->Destroy();
		TowBot = nullptr;
	}

	if (VRPawn->IsLocallyControlled())
	{
		SetOutOfBoundsMode(EA2OutOfBoundsMode::None);
		VRPawn->OnPlayerEnteredArenaNative.RemoveAll(this);
		VRPawn->OnPlayerLeftArenaNative.RemoveAll(this);
		if (EndPlayReason != EEndPlayReason::Quit)
		{
			if (OutOfBoundsModeSubscription.Registry != nullptr) // +0xB8
			{
				A2UnsubscribeNetVar(this, OutOfBoundsModeSubscription); // 0x14545b3b0 (copy)
			}
		}
	}

	Super::EndPlay(EndPlayReason);
}

// slot 121, 0x14548aa20 (CL 31419): the samplers take the world time; the recovery input check is tail-called.
void UA2OutOfBoundsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction); // 0x14371c670
	const float Now = (float)GetWorld()->TimeSeconds; // world +0x6C0
	TickBigChin(Now);         // 0x145488550
	TickLocationHistory(Now); // 0x145490740
	TickRecoveryInput();      // 0x14548fda0
}

// I-vtable +0x10 (0x140faad80: empty)
void UA2OutOfBoundsComponent::OnClientOwningConnectionInteraction(AVRPawn* InstigatorPawn, uint8 Argument)
{
}

// I-vtable +0x18 (0x145480190)
void UA2OutOfBoundsComponent::OnServerOwningConnectionInteraction(AVRPawn* InstigatorPawn, uint8 Argument)
{
	if (Argument == 0)
	{
		HandleOutOfBoundsRecovery();
	}
}

// 0x145480170 (bound by SetOutOfBounds 0x14547df50): CL 31419 dropped the 22284 bDebugAutoRecovery branch.
void UA2OutOfBoundsComponent::OnOutOfBoundsTimerExpired()
{
	bOutOfBoundsTimerFired = true; // +0xD0
	OnPlayerOutOfBounds.Broadcast(VRPawn); // +0x110, VRPawn +0xD8 (0x14348f090)
}

// 0x145476a00: sphere sweep on ECC_Pawn from Start to End (identity rotation), ignoring the pawn. Radius <= 0 -> PlayerSphereRadius.
// Returns true when the sweep is NOT blocked.
bool UA2OutOfBoundsComponent::SweepIsClear(const FVector& Start, const FVector& End, FHitResult& OutHit, float Radius) const
{
	const float SphereRadius = Radius <= 0.f ? PlayerSphereRadius : Radius; // +0x1B8
	FCollisionQueryParams Params(SCENE_QUERY_STAT(A2OutOfBoundsSweep), false);
	Params.AddIgnoredActor(VRPawn); // 0x1436f73b0
	FHitResult Hit;
	GetWorld()->SweepSingleByChannel(Hit, Start, End, FQuat::Identity, ECC_Pawn, FCollisionShape::MakeSphere(SphereRadius), Params); // 0x14371ba10
	OutHit = Hit;
	return !Hit.bBlockingHit;
}

// CL 31419 0x145488550
void UA2OutOfBoundsComponent::TickBigChin(float Now)
{
	if (IsValid(TowBot) && TowBot->bGrabbed) // +0x1D0, tow bot +0x2E8
	{
		return;
	}
	if (!IsValid(VRPawn))
	{
		return;
	}
	// floor contact (pawn +0x15B8); losing it records the time (+0xEC). Shipping also copies the pawn's floor hit (+0x14C0) and drops it.
	const bool bColliding = VRPawn->bLowerBodyColliding;
	if (bColliding != bLowerBodyCollidingCached)
	{
		bLowerBodyCollidingCached = bColliding;
		if (!bColliding)
		{
			LostFloorContactTime = (float)GetWorld()->TimeSeconds;
		}
	}
	if (!bLowerBodyCollidingCached || Now < NextBigChinTime) // +0xE4
	{
		return;
	}
	NextBigChinTime = Now + BigChinTickPeriod; // +0xE0
	const USceneComponent* Root = VRPawn->GetRootComponent(); // +0x1B0
	const FVector RootLocation = Root != nullptr ? Root->GetComponentLocation() : FVector::ZeroVector;
	const FVector Up = Root != nullptr ? Root->GetUpVector() : FVector::UpVector; // 0x1437cfec0
	// the spot one player radius above the player is remembered as safe when a sphere fits there
	const FVector Probe = RootLocation + Up * PlayerSphereRadius; // +0x1B8
	FHitResult Hit;
	if (SweepIsClear(Probe, Probe - Up * 0.01, Hit, -1.f))
	{
		LastSafeLocation = Probe; // +0x150
	}
}

// CL 31419 0x145490740
void UA2OutOfBoundsComponent::TickLocationHistory(float Now)
{
	const bool bTowBotHeld = IsValid(TowBot) && TowBot->bGrabbed; // +0x1D0, tow bot +0x2E8
	if (!bTowBotHeld)
	{
		const bool bFloorLostLongAgo = LostFloorContactTime <= 0.f || (float)(GetWorld()->TimeSeconds - LostFloorContactTime) >= 1.0f;
		// back on the floor with a trail recorded: the trail is no longer needed
		if (bFloorLostLongAgo && !bIsOutOfBounds && bLowerBodyCollidingCached && LocationHistory.Num() > 0)
		{
			bTrackLocationHistory = false;
			LocationHistory.Empty();
			RecoveryPath.Empty();
			if (VRPawn != nullptr)
			{
				if (TowBot != nullptr)
				{
					TowBot->SetPathToFollow(RecoveryPath); // 0x145473500
				}
				if (VRPawn->GetLocalRole() != ROLE_Authority)
				{
					VRPawn->Server_SetOptimizedPathToFollow(TArray<FVector_NetQuantize>()); // 0x1453a61b0 with the empty RecoveryPath
				}
			}
		}
	}
	if (!bTrackLocationHistory) // +0x148
	{
		return;
	}
	if (Now < NextLocationHistoryTime) // +0x180
	{
		return;
	}
	NextLocationHistoryTime = Now + LocationHistoryTickPeriod; // +0x184

	const USceneComponent* Root = VRPawn->GetRootComponent();
	const FVector PlayerLocation = Root != nullptr ? Root->GetComponentLocation() : FVector::ZeroVector;
	bool bChanged = false;
	if (LocationHistory.Num() <= 0)
	{
		LastHistoryCandidate = LastSafeLocation;
		CurrentRandomDistance = InitialRandomDistance;
		LocationHistory.Add(LastSafeLocation);
		bChanged = true;
	}
	else
	{
		FHitResult Hit;
		SweepIsClear(LocationHistory.Last(), PlayerLocation, Hit, -1.f);
		if (Hit.bBlockingHit)
		{
			// the player lost sight of the last point: add the last visible candidate, or (when that is the last point
			// itself) try a random point around it that sees both the player and the last point
			bool bHaveCandidate = true;
			const FVector Last = LocationHistory.Last();
			if (FVector::DistSquared(Last, LastHistoryCandidate) <= 100.0)
			{
				const FVector Candidate = Last + FMath::VRand() * CurrentRandomDistance; // +0x1BC
				if (!SweepIsClear(PlayerLocation, Candidate, Hit, -1.f) || !SweepIsClear(LocationHistory.Last(), Candidate, Hit, -1.f))
				{
					CurrentRandomDistance = FMath::Min(CurrentRandomDistance + RandomDistanceStep, MaximumRandomDistanceToTry); // +0x1C0, +0x188
					bHaveCandidate = false;
				}
				else
				{
					LastHistoryCandidate = Candidate;
				}
			}
			if (bHaveCandidate)
			{
				LocationHistory.Add(LastHistoryCandidate);
				bChanged = true;
			}
		}
		else
		{
			LastHistoryCandidate = PlayerLocation;
			CurrentRandomDistance = InitialRandomDistance; // +0x1C4
		}
	}
	// inlined: drop every point after the first one the player can see
	if (LocationHistory.Num() != 0)
	{
		const FVector Current = (Root != nullptr) ? VRPawn->GetRootComponent()->GetComponentLocation() : FVector::ZeroVector;
		for (int32 Index = 0; Index < LocationHistory.Num(); ++Index)
		{
			FHitResult Hit;
			if (SweepIsClear(LocationHistory[Index], Current, Hit, -1.f))
			{
				const int32 FirstRemoved = Index + 1;
				if (FirstRemoved < LocationHistory.Num())
				{
					LocationHistory.RemoveAt(FirstRemoved, LocationHistory.Num() - FirstRemoved); // shrinks (0x140ffe9b0)
					bChanged = true;
				}
				break;
			}
		}
	}
	if (bChanged)
	{
		UpdateRecoveryPath(LocationHistory); // 0x1454849d0
	}
}

// CL 31419 0x14548fda0 (no shipping name): the recovery runs once one of the two inputs has been held for SummonTowBotDuration.
void UA2OutOfBoundsComponent::TickRecoveryInput()
{
	if (!bIsOutOfBounds || !bOutOfBoundsTimerFired) // +0x1A0, +0xD0
	{
		return;
	}
	AVRPlayerController* PlayerController = Cast<AVRPlayerController>(VRPawn->Controller); // pawn +0x2D8
	if (PlayerController == nullptr)
	{
		return;
	}
	const bool bRight = PlayerController->ControllerState.bRightBigBooster; // controller +0xAE8 bit 0
	const bool bLeft = PlayerController->ControllerState.bLeftBrake;        // controller +0xAB8 bit 0
	const float Now = (float)GetWorld()->TimeSeconds;
	auto HoldReached = [this, Now](bool bHeld, float& Deadline)
	{
		if (!bHeld)
		{
			Deadline = 0.f;
			return false;
		}
		if (!(Deadline > 0.f))
		{
			Deadline = Now + SummonTowBotDuration; // +0xFC
		}
		return Now >= Deadline;
	};
	if (HoldReached(bRight, RightRecoveryHoldDeadline) || HoldReached(bLeft, LeftRecoveryHoldDeadline)) // +0xF8, then +0xF4
	{
		LeftRecoveryHoldDeadline = 0.f;
		RightRecoveryHoldDeadline = 0.f;
		if (OutOfBoundsMode == EA2OutOfBoundsMode::TowBot)
		{
			HandleOutOfBoundsRecovery(); // 0x145485fe0
		}
		bOutOfBoundsTimerFired = false;
	}
}



// CL 31419 0x1454849d0 (also the server side of AVRPawn::Server_SetOptimizedPathToFollow, 0x1455c42b0)
void UA2OutOfBoundsComponent::UpdateRecoveryPath(const TArray<FVector>& Path)
{
	RecoveryPath = Path; // +0x190
	if (VRPawn == nullptr)
	{
		return;
	}
	if (TowBot != nullptr)
	{
		TowBot->SetPathToFollow(RecoveryPath); // 0x145473500
	}
	if (VRPawn->GetLocalRole() != ROLE_Authority)
	{
		TArray<FVector_NetQuantize> NetPath; // shipping passes RecoveryPath itself (same element layout)
		NetPath.Reserve(RecoveryPath.Num());
		for (const FVector& Point : RecoveryPath)
		{
			NetPath.Add(FVector_NetQuantize(Point));
		}
		VRPawn->Server_SetOptimizedPathToFollow(NetPath); // 0x1453a61b0
	}
}

// 0x145485fe0 (returns the tow bot in shipping; no caller uses it)
void UA2OutOfBoundsComponent::HandleOutOfBoundsRecovery()
{
	if (GetOwner()->GetLocalRole() != ROLE_Authority)
	{
		AVRPlayerController* PlayerController = Cast<AVRPlayerController>(VRPawn->Controller); // pawn +0x2D8
		if (IsValid(PlayerController))
		{
			PlayerController->Server_OwningConnectionInteraction(this, 0); // 0x1455d5850 -> OnServerOwningConnectionInteraction
		}
		return;
	}
	if (TowBot != nullptr && IsValid(TowBot))
	{
		return;
	}
	if (TowBotClass == nullptr || !TowBotClass->IsChildOf(AA2TowBot::StaticClass())) // +0x1D8 (CL 31419: no log, no trail trim)
	{
		return;
	}
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = VRPawn;
	SpawnParams.Instigator = VRPawn;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpawnParams.ObjectFlags |= RF_Transient; // +0x34 |= 0x40
	// spawned DistanceToSpawnTowBotInFrontOfPlayer ahead of the head, facing the player with the pawn's up
	const FTransform& Head = VRPawn->GetFragmentHeadTransWorld(); // 0x1455b1790
	const FVector Forward = Head.GetRotation().RotateVector(FVector::ForwardVector);
	const USceneComponent* Root = VRPawn->GetRootComponent();
	const FVector Up = Root != nullptr ? Root->GetUpVector() : FVector::UpVector;
	const FQuat Rotation = FRotationMatrix::MakeFromXZ(Forward * -1.0, Up).ToQuat(); // 0x1430c42d0 / 0x1410b26e0
	const FVector Location = Head.GetTranslation() + Forward * DistanceToSpawnTowBotInFrontOfPlayer; // +0x1C8
	const FTransform SpawnTransform(Rotation, Location, FVector::OneVector);
	TowBot = GetWorld()->SpawnActor<AA2TowBot>(TowBotClass, SpawnTransform, SpawnParams); // 0x143aaa9a0 -> +0x1D0
}

// 0x145484a40
void UA2OutOfBoundsComponent::SetOutOfBoundsMode(EA2OutOfBoundsMode NewMode)
{
	const EA2OutOfBoundsMode OldMode = OutOfBoundsMode; // +0x1A8
	if (OldMode == NewMode)
	{
		return;
	}
	OutOfBoundsMode = NewMode;
	bool bTick = false;
	if (NewMode == EA2OutOfBoundsMode::TowBot)
	{
		VRPawn->GravityComponent->OnGravityModifiersChanged.AddDynamic(this, &UA2OutOfBoundsComponent::OnGravityModifiersChanged); // +0x930, +0xB8
		bTick = true;
	}
	else if (OldMode == EA2OutOfBoundsMode::TowBot)
	{
		VRPawn->GravityComponent->OnGravityModifiersChanged.RemoveDynamic(this, &UA2OutOfBoundsComponent::OnGravityModifiersChanged);
	}
	SetComponentTickEnabled(bTick); // vtable +0x3D8
}

// native thunk 0x1453231d0 (inline)
AA2TowBot* UA2OutOfBoundsComponent::GetTowBot() const
{
	return TowBot;
}

// native thunk 0x145323680, impl 0x14547df50
void UA2OutOfBoundsComponent::OnGravityModifiersChanged(const TArray<FA2Gravity>& GravityModifiers)
{
	if (GravityModifiers.Num() == 0)
	{
		if (!bIsOutOfBounds)
		{
			bOutOfBoundsTimerFired = false;
			bIsOutOfBounds = true;
			GetWorld()->GetTimerManager().SetTimer(OutOfBoundsTimerHandle,
				FTimerDelegate::CreateUObject(this, &UA2OutOfBoundsComponent::OnOutOfBoundsTimerExpired),
				OutOfBoundsDuration, false, -1.0f);
			bTrackLocationHistory = true;
		}
		ActiveZoneType = EA2PlayerZoneType::Space;
		OnActiveZoneTypeChanged.Broadcast(ActiveZoneType);
		return;
	}

	if (bIsOutOfBounds)
	{
		bIsOutOfBounds = false;
		bOutOfBoundsTimerFired = false;
		OnPlayerReturnedToBounds.Broadcast(VRPawn);
		GetWorld()->GetTimerManager().ClearTimer(OutOfBoundsTimerHandle);
	}
	if (ActiveZoneType == EA2PlayerZoneType::Space)
	{
		ActiveZoneType = EA2PlayerZoneType::Station;
		OnActiveZoneTypeChanged.Broadcast(ActiveZoneType);
	}
}

// native thunk 0x145323af0, impl 0x14547ebe0
void UA2OutOfBoundsComponent::OnPlayerEnteredArena(const FString& listenerOcclusionZone)
{
	ActiveZoneType = EA2PlayerZoneType::Arena;
	OnActiveZoneTypeChanged.Broadcast(ActiveZoneType);
}

// native thunk 0x145323b90, impl 0x14547ec00
void UA2OutOfBoundsComponent::OnPlayerLeftArena(const FString& listenerOcclusionZone)
{
	ActiveZoneType = EA2PlayerZoneType::Station;
	OnActiveZoneTypeChanged.Broadcast(ActiveZoneType);
}

// native thunk 0x145323c30, impl 0x14547fc30
void UA2OutOfBoundsComponent::OnTowBotDestroyed(AActor* DestroyedActor)
{
	if (bIsOutOfBounds)
	{
		bOutOfBoundsTimerFired = true;
	}
}

// native thunk 0x145323cc0, impl 0x14547fec0
void UA2OutOfBoundsComponent::OnTowBotGrabbed(AA2TowBot* GrabbedTowBot)
{
	bTrackLocationHistory = false;
}

// native thunk 0x145323d50, impl 0x14547ffa0
void UA2OutOfBoundsComponent::OnTowBotReleased(AA2TowBot* GrabbedTowBot)
{
	if (bIsOutOfBounds)
	{
		bTrackLocationHistory = true;
	}
}

// 0x1453ed100[22284] (called by AA2TowBot::BeginPlay on the owning client)
void UA2OutOfBoundsComponent::BindTowBot(AA2TowBot* NewTowBot)
{
	TowBot = NewTowBot; // +0x1D0
	NewTowBot->OnDestroyed.AddDynamic(this, &UA2OutOfBoundsComponent::OnTowBotDestroyed);
	NewTowBot->OnTowBotGrabbed.AddDynamic(this, &UA2OutOfBoundsComponent::OnTowBotGrabbed);   // +0x298
	NewTowBot->OnTowBotReleased.AddDynamic(this, &UA2OutOfBoundsComponent::OnTowBotReleased); // +0x2A8
}


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// 0x1453f1960[22284]
void UA2OutOfBoundsComponent::OnOutOfBoundsTimerExpired()
{
	bOutOfBoundsTimerFired = true;
	OnPlayerOutOfBounds.Broadcast(VRPawn);
	if (bDebugAutoRecovery)
	{
		if (OutOfBoundsMode == EA2OutOfBoundsMode::TowBot)
		{
			HandleOutOfBoundsRecovery();
		}
		bOutOfBoundsTimerFired = false;
	}
}
#endif // CL 22284 reference (stubbed)
