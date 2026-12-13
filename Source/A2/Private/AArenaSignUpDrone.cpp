// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145356650): cited-game function CHANGED since CL 22284 (0x145308a10); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145309960); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453cd920): cited-game function CHANGED since CL 22284 (0x145378df0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453ea4c0): owned function CHANGED since CL 22284 (0x145393bc0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14541bf70): owned function CHANGED since CL 22284 (0x1453c53c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453c62a6); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453c62d7); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1453c6bd4); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1455b0c50): cited-game function CHANGED since CL 22284 (0x1454abeb0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1455a9b00): cited-game function CHANGED since CL 22284 (0x1454e08c0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1455c1770): cited-game function CHANGED since CL 22284 (0x1454fe730); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1455c6870): cited-game function CHANGED since CL 22284 (0x145504240); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done (mc helper #10): ctor 0x1453e01f0 (ictor 0x145355db0, FObjectInitializer forwarded), BeginPlay (slot 114, 0x1453ea4c0),
// NOTE:   EndPlay (slot 115, 0x1450d22f0 = COMDAT "Super only" body shared with AA2EOSGameSession), Tick (slot 158, 0x14541bf70),
// NOTE:   CheckIfPawnGrabbingDrone 0x1453ef950, ForcePawnToGrabDrone 0x1453f9130, KillDrone 0x1453fdb60, OnTargetPawnEndPlay 0x145409120,
// NOTE:   ResetPawnAfterDroneInteraction 0x145414890, SetupPawnUponGrabbingDrone 0x145417de0, StartDroneFlyAway 0x14541b060 (thunk tail-jump).
// NOTE:   Every own function is real; nothing left. Dtor 0x145356650 is compiler-generated (IImGuiDebuggable teardown + AActor dtor).
// NOTE: Layout: AActor ends 0x298; IImGuiDebuggable vptr +0x298 (ImGui vtable 0x1485a7720: only dtor thunk + UHT _getUObject), then the
// NOTE:   interface's 0x18-byte tail +0x2A0..+0x2B7 (helper vtable 0x1480d41d8, +0x2A8 = (IImGuiDebuggable*)this, +0x2B0 = owned 0x98-byte
// NOTE:   object freed in the dtor). It is the IImGuiDebuggable I-side state (modelled in UImGuiDebuggable.h by mc helper #36, which
// NOTE:   replaced the former Pad_02A0). Offsets + sizeof 0x380 asserted below.
// NOTE: Tick inlines CheckIfPawnGrabbingDrone (3x), ForcePawnToGrabDrone and KillDrone; written as calls. BeginPlay binds the pawn's sparse
// NOTE:   OnEndPlay with AddDynamic (0x141366c00 = FSparseDelegateStorage::Add: Compact then unconditional add, no uniqueness check).
// NOTE: Findings: 0x143a14670 = FRotationMatrix::MakeFromX, 0x1410ad410 = FMatrix::Rotator, 0x1410b4700 = FMath::VInterpTo,
// NOTE:   0x14350cb10 SetActorLocation, 0x14350da40 SetActorRotation, 0x145309960[22284] = UHT caller PlayAudioForRequestingPlayerToGrab (BIE).
// NOTE:   The interp-speed clamps multiply in float (mulss 0.001f) and clamp in double against float-valued constants (minsd/maxsd), then
// NOTE:   narrow to float: written as FMath::Clamp<double>(Dist * 0.001f, Minf, Maxf).
#include "AArenaSignUpDrone.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "UA2GravityComponent.h"
#include "UGrabComponent.h"
#include "UGrabbableComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Math/RotationMatrix.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, ImGuiRegistration) == 0x2A8, "AArenaSignUpDrone IImGuiDebuggable +0x298: ImGuiRegistration +0x2A8");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, DroneTargetLocation) == 0x2C0, "AArenaSignUpDrone::DroneTargetLocation +0x2C0");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, bWaitingForPawnToGrab) == 0x2D8, "AArenaSignUpDrone::bWaitingForPawnToGrab +0x2D8");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, bForcingPawnToGrab) == 0x2D9, "AArenaSignUpDrone::bForcingPawnToGrab +0x2D9");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, bPawnHasGrabbed) == 0x2DA, "AArenaSignUpDrone::bPawnHasGrabbed +0x2DA");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, bPawnHasBeenForcedToGrab) == 0x2DB, "AArenaSignUpDrone::bPawnHasBeenForcedToGrab +0x2DB");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, bShouldAttachToFace) == 0x2DC, "AArenaSignUpDrone::bShouldAttachToFace +0x2DC");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, TimeLastAudioEventWasPlayed) == 0x2E0, "AArenaSignUpDrone::TimeLastAudioEventWasPlayed +0x2E0");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, NumOfAudioEventsPlayed) == 0x2E4, "AArenaSignUpDrone::NumOfAudioEventsPlayed +0x2E4");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, MaxNumOfAudioEventsPlayedBeforeForcingPlayerToGrab) == 0x2E8, "AArenaSignUpDrone::MaxNumOfAudioEventsPlayedBeforeForcingPlayerToGrab +0x2E8");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, RootSceneComponent) == 0x2F0, "AArenaSignUpDrone::RootSceneComponent +0x2F0");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, TargetPawn) == 0x2F8, "AArenaSignUpDrone::TargetPawn +0x2F8");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, DroneMesh) == 0x300, "AArenaSignUpDrone::DroneMesh +0x300");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, bFlyingAwayAfterBringingPawnToArena) == 0x308, "AArenaSignUpDrone::bFlyingAwayAfterBringingPawnToArena +0x308");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, FlyingAwayTargetPosition) == 0x310, "AArenaSignUpDrone::FlyingAwayTargetPosition +0x310");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, HeadAttachTargetPosition) == 0x328, "AArenaSignUpDrone::HeadAttachTargetPosition +0x328");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, TimeOfRecentRelease) == 0x340, "AArenaSignUpDrone::TimeOfRecentRelease +0x340");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, RecentReleaseVelocity) == 0x348, "AArenaSignUpDrone::RecentReleaseVelocity +0x348");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, bRecentlyReleased) == 0x360, "AArenaSignUpDrone::bRecentlyReleased +0x360");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, TargetPositionAfterRecentRelease) == 0x368, "AArenaSignUpDrone::TargetPositionAfterRecentRelease +0x368");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, DistanceBetweenDroneAndFlyAwayLocation) == 0x380, "AArenaSignUpDrone::DistanceBetweenDroneAndFlyAwayLocation +0x380");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, bIsAttachedToFace) == 0x384, "AArenaSignUpDrone::bIsAttachedToFace +0x384");
static_assert(STRUCT_OFFSET(AArenaSignUpDrone, bIsAttachingToFace) == 0x385, "AArenaSignUpDrone::bIsAttachingToFace +0x385");
static_assert(sizeof(AArenaSignUpDrone) == 0x388, "AArenaSignUpDrone size 0x388");
#endif

// ctor 0x1453e01f0. Subobject names are ANSI literals (FName ctor 0x141149d20).
AArenaSignUpDrone::AArenaSignUpDrone(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer) // AActor 0x1434e0cc0
{
	MaxNumOfAudioEventsPlayedBeforeForcingPlayerToGrab = 4;
	RootSceneComponent = CreateDefaultSubobject<USceneComponent>("RootScene");
	RootSceneComponent->SetMobility(EComponentMobility::Movable); // vslot 181 (+0x5A8), edx = 2
	SetRootComponent(RootSceneComponent); // 0x143510cc0
	DroneMesh = CreateDefaultSubobject<UStaticMeshComponent>("DroneMesh");
	DroneMesh->SetMobility(EComponentMobility::Movable);
	DroneMesh->SetupAttachment(RootComponent); // 0x1437e2330, reads AActor::RootComponent (+0x1A8)
	PrimaryActorTick.bCanEverTick = true; // or byte [this+0x3A], 2
}

// vslot 114, 0x1453ea4c0
void AArenaSignUpDrone::BeginPlay()
{
	Super::BeginPlay(); // AActor 0x1434e8890
	if (AVRPawn* OwnerPawn = Cast<AVRPawn>(GetOwner()))
	{
		TargetPawn = OwnerPawn;
	}
	else
	{
		// No null check on the first player controller (shipping reads +0x2D8 = AController::Pawn directly).
		TargetPawn = Cast<AVRPawn>(GetWorld()->GetFirstPlayerController()->GetPawn());
		DroneTargetLocation = GetActorLocation() + GetActorUpVector() * 100.0;
	}
	bWaitingForPawnToGrab = true;
	TargetPawn->OnEndPlay.AddDynamic(this, &AArenaSignUpDrone::OnTargetPawnEndPlay);
}

// vslot 115, 0x1450d22f0 (tail-jumps to AActor::EndPlay 0x1434f09d0)
void AArenaSignUpDrone::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

// vslot 158, 0x14541bf70
void AArenaSignUpDrone::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds); // AActor 0x143511db0
	if (TargetPawn == nullptr)
	{
		return;
	}

	if (bWaitingForPawnToGrab)
	{
		// 562500.0 = 750^2 (double compare, 0x1485575D0[22284])
		if (FVector::DistSquared(DroneTargetLocation, TargetPawn->GetActorLocation() + TargetPawn->PawnVelocity * DeltaSeconds) < 562500.0)
		{
			bFlyingAwayAfterBringingPawnToArena = true;
			bWaitingForPawnToGrab = false;
		}
		if (CheckIfPawnGrabbingDrone()) // called here (0x1453ef950)
		{
			SetupPawnUponGrabbingDrone();
			return;
		}
		const float Now = GetWorld()->TimeSeconds; // cvtpd2ps
		SetActorRotation(FRotationMatrix::MakeFromX(TargetPawn->GetActorLocation() + TargetPawn->PawnVelocity * DeltaSeconds - GetActorLocation()).Rotator());
		const FVector HoverLocation = TargetPawn->GetActorLocation() + TargetPawn->PawnVelocity * DeltaSeconds + TargetPawn->GetActorForwardVector() * 150.0;
		const float DistToHover = FVector::Dist(GetActorLocation(), HoverLocation);
		if (DistToHover > 250.f)
		{
			SetActorLocation(FMath::VInterpTo(GetActorLocation(), HoverLocation, DeltaSeconds, FMath::Clamp<double>(DistToHover * 0.001f, 0.2f, 0.5f)));
		}
		if (DistToHover < 1000.f && Now - TimeLastAudioEventWasPlayed > 5.f)
		{
			TimeLastAudioEventWasPlayed = Now;
			++NumOfAudioEventsPlayed;
			if (NumOfAudioEventsPlayed <= MaxNumOfAudioEventsPlayedBeforeForcingPlayerToGrab)
			{
				PlayAudioForRequestingPlayerToGrab(); // UHT caller 0x145309960[22284]
			}
			else
			{
				bWaitingForPawnToGrab = false;
				bForcingPawnToGrab = true;
				NumOfAudioEventsPlayed = 0;
			}
		}
	}
	else if (bForcingPawnToGrab)
	{
		if (!bPawnHasBeenForcedToGrab)
		{
			ForcePawnToGrabDrone(); // inlined in shipping (0x1453c62d7[22284]..)
		}
		else
		{
			if (CheckIfPawnGrabbingDrone()) // inlined in shipping
			{
				SetupPawnUponGrabbingDrone();
			}
			if (bShouldAttachToFace && !bIsAttachedToFace)
			{
				bIsAttachingToFace = true;
			}
			if (bIsAttachingToFace)
			{
				if (HeadAttachTargetPosition == FVector::ZeroVector)
				{
					// Same body as AVRPawn::GetCameraForward (inline thunk 0x1453a8c30): direct reads, no vrCamera null check.
					const FVector CameraForward = TargetPawn->vrController != nullptr ? TargetPawn->vrController->vrCamera->GetForwardVector() : FVector::ZeroVector;
					HeadAttachTargetPosition = TargetPawn->HeadLocation + CameraForward * 50.0;
				}
				const float DistToHead = FVector::Dist(GetActorLocation(), HeadAttachTargetPosition);
				if (DistToHead <= 50.f)
				{
					bIsAttachedToFace = true;
					bIsAttachingToFace = false;
					HeadAttachTargetPosition = FVector::ZeroVector;
				}
				else
				{
					SetActorLocation(FMath::VInterpTo(GetActorLocation(), HeadAttachTargetPosition, DeltaSeconds, 1.5f));
					SetActorRotation(FRotationMatrix::MakeFromX(TargetPawn->GetActorLocation() + TargetPawn->PawnVelocity * DeltaSeconds - GetActorLocation()).Rotator());
				}
			}
			if (bIsAttachedToFace || !bShouldAttachToFace)
			{
				const float DistToTarget = FVector::Dist(GetActorLocation(), DroneTargetLocation);
				const float DistToPawn = FVector::Dist(GetActorLocation(), TargetPawn->GetActorLocation() + TargetPawn->PawnVelocity * DeltaSeconds);
				const FVector ToPawn = (TargetPawn->GetActorLocation() + TargetPawn->PawnVelocity * DeltaSeconds - GetActorLocation()).GetSafeNormal();
				if (DistToTarget > 500.f)
				{
					SetActorLocation(FMath::VInterpTo(GetActorLocation(), DroneTargetLocation, DeltaSeconds, FMath::Clamp<double>(DistToTarget * 0.001f, 0.1f, 0.3f)));
					TargetPawn->SetActorLocation(GetActorLocation() + ToPawn * DistToPawn);
				}
				else
				{
					ResetPawnAfterDroneInteraction();
					// Shared tail with the "grabbed again" case below (0x1453c62a6[22284]): skips the fly-away update.
					bRecentlyReleased = false;
					bWaitingForPawnToGrab = true;
					TargetPositionAfterRecentRelease = FVector::ZeroVector;
					return;
				}
			}
		}
	}
	else if (bPawnHasGrabbed)
	{
		bRecentlyReleased = false;
		const bool bGrabbingDrone = CheckIfPawnGrabbingDrone(); // inlined in shipping
		const float DistToTarget = FVector::Dist(GetActorLocation(), DroneTargetLocation);
		if (bGrabbingDrone)
		{
			if (DistToTarget >= 500.f)
			{
				SetActorLocation(FMath::VInterpTo(GetActorLocation(), DroneTargetLocation, DeltaSeconds, FMath::Clamp<double>(DistToTarget * 0.001f, 0.25f, 0.5f)));
			}
		}
		else if (DistToTarget > 500.f)
		{
			TargetPawn->ChangeCollisionType(FName("Pawn")); // impl 0x1455a9b00
			bPawnHasGrabbed = false;
			bRecentlyReleased = true;
			TimeOfRecentRelease = static_cast<int32>(GetWorld()->TimeSeconds); // cvttsd2si
			RecentReleaseVelocity = TargetPawn->PawnVelocity;
			TargetPawn->GravityComponent->SetGravityEnabled(true); // impl 0x1453cd920
		}
		else
		{
			ResetPawnAfterDroneInteraction();
		}
	}
	else if (bRecentlyReleased)
	{
		const int32 SecondsSinceRelease = static_cast<int32>(GetWorld()->TimeSeconds - TimeOfRecentRelease); // cvtdq2pd, subsd, cvttsd2si
		if (SecondsSinceRelease > 5)
		{
			bRecentlyReleased = false;
			bWaitingForPawnToGrab = true;
			TargetPositionAfterRecentRelease = FVector::ZeroVector;
		}
		else
		{
			const float DistToTarget = FVector::Dist(GetActorLocation(), DroneTargetLocation);
			if (DistToTarget < 500.f)
			{
				bRecentlyReleased = false;
				bWaitingForPawnToGrab = true;
				TargetPositionAfterRecentRelease = FVector::ZeroVector;
			}
			if (CheckIfPawnGrabbingDrone()) // inlined in shipping
			{
				bRecentlyReleased = false;
				bWaitingForPawnToGrab = true;
				TargetPositionAfterRecentRelease = FVector::ZeroVector;
				return;
			}
			if (SecondsSinceRelease < 1)
			{
				if (DistToTarget > 500.f)
				{
					SetActorLocation(GetActorLocation() + RecentReleaseVelocity * DeltaSeconds * 0.8);
				}
			}
			else if (DistToTarget > 1250.f)
			{
				TargetPositionAfterRecentRelease = TargetPawn->GetActorLocation() + TargetPawn->PawnVelocity * DeltaSeconds * 118.75;
				SetActorLocation(FMath::VInterpTo(GetActorLocation(), TargetPositionAfterRecentRelease, DeltaSeconds, 1.25f));
			}
			else
			{
				bRecentlyReleased = false;
				bWaitingForPawnToGrab = true;
			}
		}
	}

	if (bFlyingAwayAfterBringingPawnToArena)
	{
		DistanceBetweenDroneAndFlyAwayLocation = FVector::Dist(GetActorLocation(), FlyingAwayTargetPosition);
		AVRPawn* OwnerPawn = Cast<AVRPawn>(GetOwner());
		if (OwnerPawn != nullptr && !OwnerPawn->bQueueTimerActive)
		{
			OwnerPawn->bQueueTimerActive = true;
			OwnerPawn->QueueTimerStartTime = GetWorld()->TimeSeconds;
			OwnerPawn->QueueTimerEndTime = OwnerPawn->QueueTimerStartTime + 20.f;
		}
		if (DistanceBetweenDroneAndFlyAwayLocation > 500.f)
		{
			SetActorLocation(FMath::VInterpTo(GetActorLocation(), FlyingAwayTargetPosition, DeltaSeconds, FMath::Clamp<double>(DistanceBetweenDroneAndFlyAwayLocation * 0.001f, 0.155f, 0.2f)));
		}
		else
		{
			KillDrone(); // inlined in shipping (0x1453c6bd4[22284]..)
		}
	}
}

// native thunk 0x1453574a0 -> 0x1453ef950 (no TargetPawn null check)
bool AArenaSignUpDrone::CheckIfPawnGrabbingDrone()
{
	UGrabComponent* LeftGrabber = TargetPawn->LeftGrabber;
	UGrabComponent* RightGrabber = TargetPawn->RightGrabber;
	if (LeftGrabber != nullptr && RightGrabber != nullptr)
	{
		if (LeftGrabber->currentGrabbable != nullptr && LeftGrabber->currentGrabbable->GetAttachParent() == DroneMesh)
		{
			return true;
		}
		if (RightGrabber->currentGrabbable != nullptr && RightGrabber->currentGrabbable->GetAttachParent() == DroneMesh)
		{
			return true;
		}
	}
	return false;
}

// native thunk 0x145357510 -> 0x1453f9130
void AArenaSignUpDrone::ForcePawnToGrabDrone()
{
	UGrabComponent* LeftGrabber = TargetPawn->LeftGrabber;
	if (LeftGrabber != nullptr)
	{
		UGrabComponent* RightGrabber = TargetPawn->RightGrabber;
		if (RightGrabber != nullptr)
		{
			if (LeftGrabber->IsHolding()) // 0x1455b5fb0
			{
				LeftGrabber->ForceRelease(false, false); // impl 0x1455b0c50
			}
			if (RightGrabber->IsHolding())
			{
				RightGrabber->ForceRelease(false, false);
			}
			TargetPawn->ReleaseMagnetHands(true, true, true); // impl 0x1455c1770 (r9b = 1)
			TargetPawn->ChangeCollisionType(FName("NoCollision"));
			TargetPawn->GravityComponent->SetGravityEnabled(false);
			TargetPawn->SetVelocity(FVector::ZeroVector, false); // impl 0x1455c6870
			bPawnHasBeenForcedToGrab = true;
			bWaitingForPawnToGrab = false;
		}
	}
}

// native thunk 0x145357ce0 -> 0x1453fdb60
void AArenaSignUpDrone::KillDrone()
{
	bFlyingAwayAfterBringingPawnToArena = false;
	DistanceBetweenDroneAndFlyAwayLocation = 0.f;
	TargetPawn = nullptr;
	Destroy(); // 0x1434eda20 (false, true)
	EndPlay(EEndPlayReason::Destroyed); // vslot 115 (+0x398), edx = 0
}

// native thunk 0x1453588a0 -> 0x145409120 (parameters unused)
void AArenaSignUpDrone::OnTargetPawnEndPlay(AActor* Pawn, EEndPlayReason::Type EndPlayReason)
{
	TargetPawn = nullptr;
	Destroy();
	EndPlay(EEndPlayReason::Destroyed);
}

// native thunk 0x145358a10 -> 0x145414890
void AArenaSignUpDrone::ResetPawnAfterDroneInteraction()
{
	bWaitingForPawnToGrab = false;
	bForcingPawnToGrab = false;
	bPawnHasGrabbed = false;
	bPawnHasBeenForcedToGrab = false;
	bIsAttachedToFace = false;
	bIsAttachingToFace = false;
	SetActorEnableCollision(false); // 0x14350c900
	TargetPawn->ChangeCollisionType(FName("Pawn"));
	TargetPawn->GravityComponent->SetGravityEnabled(true);
	// 15500.0 (double, 0x1485575C0[22284]); GetGravityDir impl 0x1453c6ed0
	FlyingAwayTargetPosition = GetActorLocation() - TargetPawn->GravityComponent->GetGravityDir() * 15500.0;
	bFlyingAwayAfterBringingPawnToArena = true;
}

// native thunk 0x145358a70 -> 0x145417de0
void AArenaSignUpDrone::SetupPawnUponGrabbingDrone()
{
	bWaitingForPawnToGrab = false;
	bForcingPawnToGrab = false;
	bPawnHasGrabbed = true;
	bPawnHasBeenForcedToGrab = false;
	bIsAttachedToFace = false;
	bIsAttachingToFace = false;
	bRecentlyReleased = false;
	HeadAttachTargetPosition = FVector::ZeroVector;
	TargetPawn->ChangeCollisionType(FName("NoCollision"));
	TargetPawn->GravityComponent->SetGravityEnabled(true);
	TargetPawn->SetVelocity(FVector::ZeroVector, false);
}

// native thunk 0x145358ab0 -> tail-jump 0x14541b060
void AArenaSignUpDrone::StartDroneFlyAway()
{
	bRecentlyReleased = false;
	bWaitingForPawnToGrab = true;
	TargetPositionAfterRecentRelease = FVector::ZeroVector;
}
