// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145303100); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453045d0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14555c3b0): owned function CHANGED since CL 22284 (0x145495540); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14555c6b0): cited-game function CHANGED since CL 22284 (0x145495740); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1455632f0): owned function CHANGED since CL 22284 (0x1454a01f0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144c5ffa0): owned function CHANGED since CL 22284 (0x1454a0400); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454a6c10); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14556e5d0): owned function CHANGED since CL 22284 (0x1454aec50); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145573a60): owned function CHANGED since CL 22284 (0x1454b7d40); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145577750): cited-game function CHANGED since CL 22284 (0x1454b9ad0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c13c0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14557f180): cited-game function CHANGED since CL 22284 (0x1454c1d90); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c1da0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c7460); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145585300): cited-game function CHANGED since CL 22284 (0x1454c9040); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1455903a0): owned function CHANGED since CL 22284 (0x1454cc3a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454ce130); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: ctor 0x14555c3b0, BeginPlay 0x144c5ffa0, EndPlay 0x14556a7e0, Tick 0x1455903a0, the tool virtuals 229..235, the three Server
// NOTE:   RPC bodies (slots 237 / 238 / 239: SetAdjustedMaxDistance 0x14557f180, ServerDestroy = the shared AActor-destroy thunk 0x1434ff000,
// NOTE:   SetTetherAttached 0x1454c1da0[22284]), OnRep_AdjustedMaxDistance 0x145577c90, OnRep_WallHit 0x145577f30 and the helpers ApplyWallHit
// NOTE:   0x145585300, AttachTether 0x1454a6c10[22284], ReleaseTether 0x1454c13c0[22284], ApplyTetherForce 0x1454ce130[22284], SetAdjustedMaxDistance 0x1454c7460[22284],
// NOTE:   UpdateTracePreview 0x145569c60. Log category byte_1496D89F8 = LogTemp (Warning).
#include "AA2TetherTool.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"
#include "UGrabbableComponent.h"
#include "UGrabComponent.h"
#include "UA2ToolSpawnerKioskComponent.h"
#include "Components/ArrowComponent.h"
#include "Components/SphereComponent.h"
#include "PhysicsEngine/PhysicsConstraintComponent.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

static const TCHAR* TetherNetRoleName(const AActor* Actor)
{
	return Actor->GetLocalRole() == ROLE_Authority ? TEXT("Server") : TEXT("Client"); // actor +0x158 == 3
}
// 0x14555c3b0
AA2TetherTool::AA2TetherTool(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer) // 0x14555c6b0
{
	HeldTetherMaxDistance = 500.f;    // +0x308
	SpoolRate = 400.f;                // +0x30C
	DeployMethod = (ETetherDeployMethod)1; // +0x310
	FiredTetherMaxDistance = 10000.f; // +0x314
	bTetherAttached = false;          // +0x430
	AdjustedMaxDistance = 0.f;        // +0x440

	ArrowComponent = CreateDefaultSubobject<UArrowComponent>(TEXT("ArrowComponent"));
	ArrowComponent->SetupAttachment(RootComponent);
	ArrowComponent->SetHiddenInGame(false); // byte +0x191 &= ~8 (bHiddenInGame)

	TetherAttachPoint = CreateDefaultSubobject<USphereComponent>(TEXT("TetherAttachPoint"));
	TetherAttachPoint->SetCollisionProfileName(TEXT("NoCollision"), true); // vtable +0x738
	TetherAttachPoint->SetMobility(EComponentMobility::Movable);           // vtable +0x5A8 (2)
	TetherAttachPoint->SetupAttachment(SphereComponent);                   // tool base +0x2B0

	TetherTracePreviewComponent = CreateDefaultSubobject<USceneComponent>(TEXT("TetherTracePreviewComponent"));
	TetherTracePreviewComponent->SetupAttachment(RootComponent);
	TetherTracePreviewComponent->SetHiddenInGame(true);
}
// vtable slot 62, shipping 0x14556e5d0
void AA2TetherTool::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AA2TetherTool, AdjustedMaxDistance);
	DOREPLIFETIME(AA2TetherTool, WallHit);
}

// slot 114, 0x144c5ffa0: the base BeginPlay inlined (owner pawn becomes the holder), then the constraint lookup
void AA2TetherTool::BeginPlay()
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	Super::BeginPlay();
}
// slot 115, 0x14556a7e0: the holder's tether pull is cleared, then the base EndPlay (inlined in shipping)
void AA2TetherTool::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (HoldingPawn != nullptr)
	{
		HoldingPawn->ConstantAcceleration = FVector::ZeroVector; // +0x1C38
	}
	Super::EndPlay(EndPlayReason);
}
// slot 158, 0x1455903a0
void AA2TetherTool::Tick(float DeltaSeconds)
{
	AActor::Tick(DeltaSeconds); // 0x143511db0 (AActor::Tick directly)
	if (bTetherAttached)
	{
		ApplyTetherForce();
		if (HoldingPawn != nullptr && HoldingPawn->IsLocallyControlled())
		{
			if (const AVRPlayerController* Controller = Cast<AVRPlayerController>(HoldingPawn->GetController())) // pawn +0x2D0
			{
				// spool in on brake / big booster, out on either thruster (controller state +0xBC8 left / +0xBD8 right)
				const FVRControllerState& State = Controller->ControllerState;
				const bool bSpoolIn = State.bRightBigBooster || State.bLeftBrake;
				const bool bSpoolOut = State.bRightThruster || State.bLeftThruster;
				if (bSpoolIn || bSpoolOut)
				{
					const float Step = DeltaSeconds * SpoolRate; // +0x30C
					const float NewMaxDistance = bSpoolIn ? AdjustedMaxDistance - Step : AdjustedMaxDistance + Step;
					UE_LOG(LogTemp, Warning, TEXT("%s: Reducing distance to %f"), TetherNetRoleName(this), NewMaxDistance);
					SetAdjustedMaxDistance(NewMaxDistance);
				}
			}
		}
	}
	else if (HoldingPawn != nullptr && GrabbableComponent->bIsGrabbed && HoldingPawn->IsLocallyControlled()) // grabbable +0x262
	{
		// fired tethers preview their full range; held tethers preview the arrow length (arrow +0x520)
		UpdateTracePreview(DeployMethod == (ETetherDeployMethod)1 ? FiredTetherMaxDistance : ArrowComponent->ArrowLength);
	}
}
// slot 229, 0x1455632f0
void AA2TetherTool::AttachToPawn()
{
	ReleaseTether(); // 0x1454c13c0[22284]
	Super::AttachToPawn(); // base body inlined in shipping
}
// slot 230, 0x145571bc0
bool AA2TetherTool::HasActiveGrabComponent(bool bSuperRelevant) const
{
	if (bTetherAttached && bSuperRelevant)
	{
		return true;
	}
	return IsValid(ActiveGrabComponent);
}
// slot 231, 0x14534bdb0
bool AA2TetherTool::Unknown231() const
{
	return bTetherAttached;
}
// slot 232, 0x145578c60: a fired tether deploys at the previewed hit
void AA2TetherTool::OnTriggerPressed()
{
	if (HoldingPawn != nullptr && HoldingPawn->IsLocallyControlled() && !bTetherAttached && DeployMethod == (ETetherDeployMethod)1 && WallHit.bBlockingHit)
	{
		ApplyWallHit(WallHit);
	}
}
// slot 233, 0x145578ce0: releasing the trigger retracts a fired tether
void AA2TetherTool::OnTriggerReleased()
{
	if (HoldingPawn != nullptr && HoldingPawn->IsLocallyControlled() && bTetherAttached && DeployMethod == (ETetherDeployMethod)1)
	{
		ApplyWallHit(FHitResult()); // 0x143348260[22284] (empty hit -> release)
	}
}
// slot 234, 0x145573a60: the base OnGrabbed (inlined in shipping), then an attached tether is released, ticking starts for the local holder,
// and the held distance becomes the adjusted maximum
void AA2TetherTool::OnGrabbed(UGrabComponent* GrabComponent)
{
	Super::OnGrabbed(GrabComponent);
	if (HoldingPawn != nullptr && HoldingPawn->IsLocallyControlled())
	{
		if (bTetherAttached)
		{
			ApplyWallHit(FHitResult());
		}
		SetActorTickEnabled(true); // vtable +0x480
	}
	SetAdjustedMaxDistance(HeldTetherMaxDistance); // 0x1454c7460[22284] inlined (+0x308)
}
// slot 235, 0x1455776a0
void AA2TetherTool::OnReleased(UGrabComponent* GrabComponent)
{
	Super::OnReleased(GrabComponent); // 0x145577750
	if (DeployMethod == (ETetherDeployMethod)0 && HoldingPawn != nullptr && HoldingPawn->IsLocallyControlled())
	{
		// a held tether deploys where it was aimed when let go; an attached one keeps ticking off
		if (bTetherAttached)
		{
			SetActorTickEnabled(false);
			return;
		}
		if (WallHit.bBlockingHit)
		{
			ApplyWallHit(WallHit);
		}
	}
	SetActorTickEnabled(false);
}
// native thunk 0x14534d5e0, impl 0x145577c90
void AA2TetherTool::OnRep_AdjustedMaxDistance()
{
	SetAdjustedMaxDistance(AdjustedMaxDistance);
}

// native thunk 0x14534d620 -> 0x145585300(this, &WallHit)
void AA2TetherTool::OnRep_WallHit()
{
	const FHitResult NewWallHit = WallHit;
	ApplyWallHit(NewWallHit);
}

// 0x145585300
void AA2TetherTool::ApplyWallHit(const FHitResult& Hit)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
// 0x1454a6c10[22284]
void AA2TetherTool::AttachTether()
{
	if (bTetherAttached)
	{
		return;
	}
	SphereComponent->SetSimulatePhysics(false); // vtable +0x6A0
	if (DeployMethod == (ETetherDeployMethod)1)
	{
		// fired: the attach point sticks to the hit component, facing along the impact normal
		TetherAttachPoint->AttachToComponent(WallHit.Component.Get(), FAttachmentTransformRules::KeepWorldTransform); // rules 0x14B5A3BB0[22284] {1,1,1,0}
		TetherAttachPoint->SetWorldRotation(WallHit.ImpactNormal.Rotation()); // 0x1410623a0[22284], 0x143841e70
		TetherAttachPoint->SetWorldLocation(WallHit.ImpactPoint);              // 0x143841280
	}
	else
	{
		// held: the whole tool sticks to the hit actor
		AttachToActor(WallHit.HitObjectHandle.FetchActor(), FAttachmentTransformRules::KeepWorldTransform); // 0x14393b9a0[22284], 0x1434e8360
		SetActorRotation(WallHit.ImpactNormal.Rotation());
		SetActorLocation(WallHit.ImpactPoint);
	}
	bTetherAttached = true;
	if (DeployMethod == (ETetherDeployMethod)1)
	{
		SetAdjustedMaxDistance(WallHit.Distance); // +0x340
	}
	UE_LOG(LogTemp, Warning, TEXT("%s: Deploying tether"), TetherNetRoleName(this));
	if (TetherTracePreviewComponent->bHiddenInGame) // byte +0x191 bit 3 (as in shipping: the call only runs while already hidden)
	{
		TetherTracePreviewComponent->SetHiddenInGame(true);
	}
}
// 0x1454c13c0[22284]
void AA2TetherTool::ReleaseTether()
{
	if (!bTetherAttached)
	{
		return;
	}
	if (HoldingPawn != nullptr)
	{
		HoldingPawn->ConstantAcceleration = FVector::ZeroVector; // +0x1C38
	}
	bTetherAttached = false;
	WallHit = FHitResult();
	TetherAttachPoint->AttachToComponent(SphereComponent, FAttachmentTransformRules::SnapToTargetNotIncludingScale); // rules 0x14B5A3BB4[22284] {2,2,1,0}
	UE_LOG(LogTemp, Warning, TEXT("%s: Retracting tether"), TetherNetRoleName(this));
}
// 0x1454ce130[22284]
void AA2TetherTool::ApplyTetherForce()
{
	const FVector AttachLocation = TetherAttachPoint->GetComponentLocation(); // ComponentToWorld translation +0x1F0
	const USceneComponent* PawnRoot = HoldingPawn->GetRootComponent();       // holder +0x1A8, unchecked holder
	const FVector PawnLocation = PawnRoot != nullptr ? PawnRoot->GetComponentLocation() : FVector::ZeroVector;
	const float Excess = (float)(PawnLocation - AttachLocation).Size() - AdjustedMaxDistance; // +0x440
	if (Excess <= 0.f)
	{
		return;
	}
	const FVector Pull = (AttachLocation - PawnLocation).GetSafeNormal() * (double)(Excess * 10.f);
	if (HoldingPawn != nullptr)
	{
		HoldingPawn->ConstantAcceleration = Pull;
	}
	if (AVRPawn* AnchorPawn = Cast<AVRPawn>(TetherAttachPoint->GetAttachmentRootActor())) // 0x143836ba0[22284]
	{
		AnchorPawn->ConstantAcceleration = -Pull;
	}
}
// 0x1454c7460[22284]
void AA2TetherTool::SetAdjustedMaxDistance(float NewMaxDistance)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}
// 0x145569c60
bool AA2TetherTool::UpdateTracePreview(float Distance)
{
	FHitResult Hit;
	const FVector Start = ArrowComponent->GetComponentLocation();
	const FVector End = Start + ArrowComponent->GetForwardVector() * (double)Distance; // 0x1437f1400[22284]
	FCollisionQueryParams Params; // stat id 0x149b1ace8 response defaults
	Params.AddIgnoredActor(this);
	Params.AddIgnoredActor(HoldingPawn);
	GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params); // 0x14370e4e0
	FColor ArrowColor;
	if (Hit.bBlockingHit)
	{
		WallHit = Hit;
		TetherTracePreviewComponent->SetWorldLocation(Hit.Location);
		if (TetherTracePreviewComponent->bHiddenInGame)
		{
			TetherTracePreviewComponent->SetHiddenInGame(false);
		}
		ArrowColor = FColor(255, 255, 0, 255); // 0xFFFFFF00 (BGRA bytes 00 FF FF FF)
	}
	else
	{
		WallHit = FHitResult();
		TetherTracePreviewComponent->SetWorldLocation(FVector::ZeroVector);
		if (!TetherTracePreviewComponent->bHiddenInGame)
		{
			TetherTracePreviewComponent->SetHiddenInGame(true);
		}
		ArrowColor = FColor(255, 0, 0, 255);   // 0xFFFF0000
	}
	ArrowComponent->SetArrowColor(FLinearColor(ArrowColor)); // FLinearColor(FColor) through the sRGB table, then SetArrowColor (vtable +0xA08)
	return Hit.bBlockingHit;
}
// native thunk 0x14534db20
void AA2TetherTool::Server_Destroy_Implementation()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14534db60
void AA2TetherTool::Server_SetAdjustedMaxDistance_Implementation(const float NewMaxDistance)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14534dbf0
void AA2TetherTool::Server_SetTetherAttached_Implementation(const FHitResult& HitResult)
{
	// TODO: reconstruct from IDA
}



#if 0 // CL 31419: the CL 22284 reconstruction below has no 31419 counterpart under the same name
       // (UFUNCTION/type renamed or removed). Kept as reference for the 31419 equivalent; not compiled.
// native thunk 0x14534dbf0, slot 239 0x1454c1da0[22284] (thunk to 0x145585300)
void AA2TetherTool::ServerSetTetherAttached_Implementation(const FHitResult& HitResult)
{
	ApplyWallHit(HitResult);
}
// native thunk 0x143ad38e0 (vtable +0x770, slot 238 = the shared 0x1434ff000 body: K2_DestroyActor)
void AA2TetherTool::ServerDestroy_Implementation()
{
	Destroy();
}
// native thunk 0x1453045d0[22284], slot 237 0x14557f180
void AA2TetherTool::ServerSetAdjustedMaxDistance_Implementation(float NewMaxDistance)
{
	AdjustedMaxDistance = NewMaxDistance; // +0x440
}
#endif // CL 22284 reference


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// slot 114, 0x144c5ffa0: the base BeginPlay inlined (owner pawn becomes the holder), then the constraint lookup
void AA2TetherTool::BeginPlay()
{
	Super::BeginPlay();
	PhysicsConstraint = FindComponentByClass<UPhysicsConstraintComponent>(); // +0x438 (vtable +0x6F0, checked cast)
}
// 0x145585300
void AA2TetherTool::ApplyWallHit(const FHitResult& Hit)
{
	if (GetLocalRole() != ROLE_Authority)
	{
		ServerSetTetherAttached(Hit); // 0x145303100[22284]
	}
	WallHit = Hit; // +0x338
	if (WallHit.bBlockingHit) // +0x3E5 bit0
	{
		AttachTether();
	}
	else
	{
		ReleaseTether();
	}
}
// 0x1454c7460[22284]
void AA2TetherTool::SetAdjustedMaxDistance(float NewMaxDistance)
{
	if (HoldingPawn != nullptr && HoldingPawn->IsLocallyControlled() && GetLocalRole() != ROLE_Authority)
	{
		ServerSetAdjustedMaxDistance(NewMaxDistance); // 0x14534c3b0
	}
	AdjustedMaxDistance = NewMaxDistance;
	OnTetherMaxDistanceChanged.Broadcast(AdjustedMaxDistance); // +0x318
}
#endif // CL 22284 reference (stubbed)
