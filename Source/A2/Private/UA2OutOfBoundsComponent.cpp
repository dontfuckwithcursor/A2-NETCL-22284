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
	// Shipping dereferences VRPawn without a null check.
	if (VRPawn->IsLocallyControlled())
	{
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
	if (VRPawn->GetLocalRole() == ROLE_Authority && IsValid(TowBot))
	{
		TowBot->Destroy();
		TowBot = nullptr;
	}

	if (VRPawn != nullptr && VRPawn->IsLocallyControlled())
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

// slot 121, 0x14548aa20
// TODO(ida31419 0x14548aa20): still the CL 22284 logic. CL 31419 restructures the tick: it passes the world time (component +0xA0 world,
// +0x6C0 TimeSeconds) instead of DeltaTime to 0x145488550 and to the new trail sampler 0x145490740 (next-sample time +0x180, period +0x184),
// then tail-calls 0x14548fda0, where the recovery input must be held for SummonTowBotDuration (+0xFC; per-input start times +0xF4 / +0xF8)
// before 0x145485fe0 runs in TowBot mode. The non-reflected layout behind it is not decoded yet.
void UA2OutOfBoundsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	TickBigChin(DeltaTime);         // 0x1453F9DD0[22284]
	TickLocationHistory(DeltaTime); // 0x145488550

	if (bIsOutOfBounds && bOutOfBoundsTimerFired)
	{
		if (AVRPlayerController* PlayerController = Cast<AVRPlayerController>(VRPawn->Controller))
		{
			// controller state (+0xB08): right big booster (+0xBD8 bit 2) or left brake (+0xBC8 bit 2)
			const bool bRecoveryInputPressed = PlayerController->ControllerState.bRightBigBooster || PlayerController->ControllerState.bLeftBrake;
			if (bRecoveryInputPressed)
			{
				if (OutOfBoundsMode == EA2OutOfBoundsMode::TowBot)
				{
					HandleOutOfBoundsRecovery();
				}
				bOutOfBoundsTimerFired = false;
			}
		}
	}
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

// 0x1453f9dd0[22284]
void UA2OutOfBoundsComponent::TickBigChin(float DeltaTime)
{
	BigChinTimer += DeltaTime; // +0xE8
	if (BigChinTimer < BigChinTickPeriod) // +0xEC
	{
		return;
	}
	BigChinTimer -= BigChinTickPeriod;
	if (!IsValid(VRPawn))
	{
		return;
	}
	// floor contact (pawn +0x18A0); losing it records the time (+0xF4)
	const bool bColliding = VRPawn->bLowerBodyColliding;
	if (bColliding != bLowerBodyCollidingCached)
	{
		bLowerBodyCollidingCached = bColliding;
		if (!bColliding)
		{
			LostFloorContactTime = (float)GetWorld()->TimeSeconds;
		}
	}
	const USceneComponent* Root = VRPawn->GetRootComponent(); // +0x1A8
	const FVector RootLocation = Root != nullptr ? Root->GetComponentLocation() : FVector::ZeroVector;
	const FVector Up = Root != nullptr ? Root->GetUpVector() : FVector::UpVector;
	if (bLowerBodyCollidingCached)
	{
		// the spot 2.1 player radii above the player is remembered as safe when a sphere fits there
		const FVector Probe = RootLocation + Up * (PlayerSphereRadius * 2.1);
		FHitResult Hit;
		if (SweepIsClear(Probe, Probe + FVector(0.01, 0.01, 0.01), Hit))
		{
			LastSafeLocation = Probe; // +0x130
		}
	}
	if (ActiveZoneType == EA2PlayerZoneType::Station && !bIsOutOfBounds && !bTrackLocationHistory && !bLowerBodyCollidingCached)
	{
		// nothing below the player along gravity (or -up without gravity) within TraceDownDistance: start the history trail
		FVector Down = VRPawn->GravityComponent->GetGravityDir(); // pawn +0x930
		if (FMath::Abs(Down.X) <= 1e-4 && FMath::Abs(Down.Y) <= 1e-4 && FMath::Abs(Down.Z) <= 1e-4)
		{
			Down = -Up;
		}
		FHitResult Hit;
		if (SweepIsClear(RootLocation, RootLocation + Down * TraceDownDistance, Hit)) // +0xF8
		{
			bTrackLocationHistory = true;
		}
	}
}

// 0x145488550
void UA2OutOfBoundsComponent::TickLocationHistory(float DeltaTime)
{
	const bool bTowBotHeld = IsValid(TowBot) && TowBot->bGrabbed; // +0x1D0, tow bot +0x2C8
	if (!bTowBotHeld)
	{
		const bool bFloorLostLongAgo = LostFloorContactTime <= 0.f || (float)(GetWorld()->TimeSeconds - LostFloorContactTime) >= 1.0f;
		if (bFloorLostLongAgo && !bIsOutOfBounds)
		{
			if (!bTrackLocationHistory)
			{
				return;
			}
			// back on the floor with a trail recorded: the trail is no longer needed
			if (bLowerBodyCollidingCached && LocationHistory.Num() > 0)
			{
				bTrackLocationHistory = false;
				LocationHistory.Empty();
				RecoveryPath.Empty();
				UpdateRecoveryPath();
			}
		}
	}
	if (!bTrackLocationHistory)
	{
		return;
	}
	LocationHistoryTimer += DeltaTime; // +0x160
	if (LocationHistoryTimer < LocationHistoryTickPeriod) // +0x164
	{
		return;
	}
	LocationHistoryTimer -= LocationHistoryTickPeriod;

	const USceneComponent* Root = VRPawn->GetRootComponent();
	const FVector PlayerLocation = Root != nullptr ? Root->GetComponentLocation() : FVector::ZeroVector;
	bool bAdded = false;
	if (LocationHistory.Num() <= 0)
	{
		LastHistoryCandidate = LastSafeLocation;
		CurrentRandomDistance = InitialRandomDistance;
		LocationHistory.Add(LastSafeLocation);
		bAdded = true;
	}
	else
	{
		const FVector Last = LocationHistory.Last();
		FHitResult Hit;
		SweepIsClear(Last, PlayerLocation, Hit);
		if (Hit.bBlockingHit)
		{
			// the player lost sight of the last point: add the last visible candidate, or (when that is the last point
			// itself) try a random point around it that sees both the player and the last point
			bool bHaveCandidate = true;
			if (FVector::DistSquared(Last, LastHistoryCandidate) <= 100.0)
			{
				FVector Dir;
				double LengthSquared;
				do
				{
					Dir.X = FMath::FRand() * 2.f - 1.f;
					Dir.Y = FMath::FRand() * 2.f - 1.f;
					Dir.Z = FMath::FRand() * 2.f - 1.f;
					LengthSquared = Dir.SizeSquared();
				}
				while (LengthSquared > 1.0 || LengthSquared < 1e-4);
				const FVector Candidate = Last + Dir * (1.0 / FMath::Sqrt(LengthSquared)) * CurrentRandomDistance;
				if (!SweepIsClear(PlayerLocation, Candidate, Hit) || !SweepIsClear(Candidate, LocationHistory.Last(), Hit))
				{
					CurrentRandomDistance = FMath::Min(RandomDistanceStep + CurrentRandomDistance, MaximumRandomDistanceToTry); // +0x1C0, +0x168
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
				bAdded = true;
			}
		}
		else
		{
			LastHistoryCandidate = PlayerLocation;
			CurrentRandomDistance = InitialRandomDistance;
		}
	}
	const bool bTrimmed = TrimLocationHistoryToVisible(); // inlined in shipping (same loop as 0x1453F1770[22284])
	if (bAdded || bTrimmed)
	{
		UpdateRecoveryPath();
	}
}

// 0x1453f1770[22284]
bool UA2OutOfBoundsComponent::TrimLocationHistoryToVisible()
{
	if (LocationHistory.Num() == 0)
	{
		return false;
	}
	const USceneComponent* Root = VRPawn->GetRootComponent();
	const FVector PlayerLocation = Root != nullptr ? Root->GetComponentLocation() : FVector::ZeroVector;
	int32 Visible = INDEX_NONE;
	for (int32 Index = 0; Index < LocationHistory.Num(); ++Index)
	{
		FHitResult Hit;
		if (SweepIsClear(LocationHistory[Index], PlayerLocation, Hit))
		{
			Visible = Index;
			break;
		}
	}
	if (Visible == INDEX_NONE)
	{
		return false;
	}
	const int32 FirstRemoved = Visible + 1;
	if (FirstRemoved < 0 || FirstRemoved >= LocationHistory.Num())
	{
		return false;
	}
	LocationHistory.RemoveAt(FirstRemoved, LocationHistory.Num() - FirstRemoved);
	return true;
}

// 0x1453f5350[22284]
void UA2OutOfBoundsComponent::UpdateRecoveryPath()
{
	RecoveryPath = LocationHistory; // +0x190 <- +0x118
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
		TArray<FVector_NetQuantize> NetPath;
		NetPath.Reserve(RecoveryPath.Num());
		for (const FVector& Point : RecoveryPath)
		{
			NetPath.Add(FVector_NetQuantize(Point));
		}
		VRPawn->Server_SetOptimizedPathToFollow(NetPath); // 0x14534C720[22284]
	}
}

// 0x145485fe0 (returns the tow bot in shipping; no caller uses it)
void UA2OutOfBoundsComponent::HandleOutOfBoundsRecovery()
{
	if (GetOwner()->GetLocalRole() != ROLE_Authority)
	{
		AVRPlayerController* PlayerController = Cast<AVRPlayerController>(VRPawn->Controller); // pawn +0x2D0
		if (IsValid(PlayerController))
		{
			PlayerController->Server_OwningConnectionInteraction(this, 0); // 0x14542fb20 -> OnServerOwningConnectionInteraction
		}
		return;
	}
	if (IsValid(TowBot))
	{
		return;
	}
	TrimLocationHistoryToVisible(); // 0x1453F1770[22284]
	if (TowBotClass == nullptr) // +0x1D8
	{
		UE_LOG(LogTemp, Warning, TEXT("UA2OutOfBoundsComponent: TowBotClass is not set")); // shipping logs (category byte_149C5C200, verbosity >= 3)
		return;
	}
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = VRPawn;
	SpawnParams.Instigator = VRPawn;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	// shipping also sets bit 6 of the bitfield byte at FActorSpawnParameters +0x34 (exact flag not identified)
	// spawned DistanceToSpawnTowBotInFrontOfPlayer ahead of the head, facing the player
	const FTransform& Head = VRPawn->GetFragmentHeadTransWorld(); // 0x1454EA210[22284]
	const FVector Forward = Head.GetRotation().RotateVector(FVector::ForwardVector);
	const FVector Location = Head.GetTranslation() + Forward * DistanceToSpawnTowBotInFrontOfPlayer; // +0x1C8
	const FTransform SpawnTransform((-Forward).Rotation().Quaternion(), Location, FVector::OneVector);
	TowBot = GetWorld()->SpawnActor<AA2TowBot>(TowBotClass, SpawnTransform, SpawnParams); // +0x1D0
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
